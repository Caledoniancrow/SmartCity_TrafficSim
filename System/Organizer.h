#ifndef ORGANIZER_H_INCLUDED
#define ORGANIZER_H_INCLUDED

#pragma once

#include "../DS/PriorityQueue.h"
#include "../Entities/Intersection.h"
#include "../Entities/CityMap.h" 
#include "../Lists/ActiveList.h"
#include "../Lists/CompletedList.h"
#include "../Lists/CancelledList.h"
#include "../Lists/BlockedIntersections.h"
#include "../Events/Event.h"

class Organizer {
private:
    int CurrentTime;

    // CHANGED: Array of Intersections for Multiple Intersection Support
    Intersection** Intersections;
    int NumIntersections;

    // List Managers
    ActiveList active;
    CompletedList finished;
    CancelledList cancelled;
    BlockedIntersections blockedIntersections;

    // The Graph
    CityMap cityMap;

    // Simulation Parameters 
    int MaxWait;
    int CancelTime;

public:

    void UpdateIntersectionParams(int id, int maxWait, int cancelTime) {
        // Convert ID to index (Assuming ID 1 is at index 0)
        int index = id - 1;

        if (index >= 0 && index < NumIntersections) {
            // You need to ensure your Intersection class has this setter!
            Intersections[index]->setParams(maxWait, cancelTime);
        }
    }
    // Event Queue (public so UI/Events can access it)
    PriorityQueue<Event*> EventsList;

    Organizer() : CurrentTime(0), Intersections(nullptr), NumIntersections(0), MaxWait(5), CancelTime(10) {
    }

    // --- INITIALIZATION ---
    // Creates the array of intersections based on input file count
    void InitializeIntersections(int count, int maxWait, int cancelT) {
        if (Intersections) {
            for (int i = 0; i < NumIntersections; ++i) delete Intersections[i];
            delete[] Intersections;
        }

        NumIntersections = count;
        MaxWait = maxWait;
        CancelTime = cancelT;
        Intersections = new Intersection * [NumIntersections];

        // Create Intersection objects (IDs 1 to N)
        for (int i = 0; i < NumIntersections; ++i) {
            Intersections[i] = new Intersection(i + 1, MaxWait, CancelTime);
        }
    }

    // --- GETTERS ---
    int getCurrentTime() const { return CurrentTime; }

    // UPDATED: Get specific intersection by ID (1-based index)
    Intersection* getIntersection(int id) {
        if (id >= 1 && id <= NumIntersections) {
            return Intersections[id - 1];
        }
        return nullptr;
    }

    int getNumIntersections() const { return NumIntersections; }

    ActiveList* getActiveList() { return &active; }
    CompletedList* getFinishedList() { return &finished; }
    CancelledList* getCancelledList() { return &cancelled; }
    BlockedIntersections* getBlockedIntersections() { return &blockedIntersections; }
    CityMap* getCityMap() { return &cityMap; }

    // --- CONFIGURATION ---
    void setSimulationParams(int maxWait, int cancelTime) {
        MaxWait = maxWait;
        CancelTime = cancelTime;
    }

    // --- EVENT MANAGEMENT ---
    void AddEvent(Event* e) {
        if (!e) return;
        // Priority Formula: (Time * 10) + SubPriority
        // Ensures correct order: Cancel(4) -> Promote(3) -> Block(2) -> Arrival(1)
        int priority = (100000 - e->getTime()) * 10 + e->getSubPriority();
        EventsList.enqueue(e, priority);
    }



    // --- REROUTING LOGIC ---
    void SmartReroute(Vehicle* v) {
        if (!v) return;
        int currentID = v->getINT();

        LinkedList<int>* neighbors = cityMap.GetNeighbors(currentID);

        // 1. Validation
        if (!neighbors || neighbors->IsEmpty()) {
            cout << "[REROUTE FAIL] Vehicle " << v->GetID() << " stuck at Int " << currentID << endl;
            cancelled.addVehicle(v);
            return;
        }

        // 2. Find Best Neighbor (Shortest EV Queue)
        int bestNeighborID = -1;
        int minEVs = 999999; // Start with a high number

        int count = neighbors->GetSize();
        for (int i = 0; i < count; ++i) {
            int neighborID;
            if (neighbors->get(i, neighborID)) {

                // Get the actual Intersection Object
                Intersection* neighborInter = getIntersection(neighborID);

                if (neighborInter) {
                    int evCount = neighborInter->getTotalEVQueueSize();

                    // Logic: Pick min EVs. If tie, keep previous (or pick first).
                    if (evCount < minEVs) {
                        minEVs = evCount;
                        bestNeighborID = neighborID;
                    }
                }
            }
        }

        // Fallback: If for some reason loop failed, pick first
        if (bestNeighborID == -1) bestNeighborID = neighbors->Peek();

        cout << "[SMART REROUTE] Vehicle " << v->GetID()
            << " (Int " << currentID << ") rerouting to Int " << bestNeighborID
            << " (EV Load: " << minEVs << ")" << endl;

        // 3. Complete the Transfer
        // In a complex sim, we would create a new ArrivalEvent at 'bestNeighborID'.
        // For Phase 2 Scope, we usually mark them as serviced/transferred.
        finished.addVehicle(v);
    }

    // --- MAIN LOOP ---
    void Step() {
        // 1. Process Events
        int safetyLoop = 1000;
        while (safetyLoop--) {
            Event* e = nullptr;
            if (EventsList.IsEmpty()) break;

            // Peek to check time
            Event* temp = EventsList.peek();
            if (!temp || temp->getTime() > CurrentTime) break;

            // Dequeue and Execute
            EventsList.dequeue(e);
            if (e) {
                e->Execute(this);
                delete e;
            }
        }

        // 2. Update ALL Intersections (Lights, Blockages, Lane Locking)
        for (int i = 0; i < NumIntersections; ++i) {
            Intersection* inter = Intersections[i];

            // Lane Locking Check: Check if FV from THIS Intersection is crossing
            bool fvLock = false;
            int greenLane = inter->getCurrentGreenLaneID();

            if (greenLane > 0) {
                // ERROR FIX: Passing 2 arguments (LaneID, IntersectionID)
                fvLock = active.hasActiveFV(greenLane, i + 1);
            }

            // Pass lock status to Intersection Update
            inter->Update(fvLock);
        }

        // 3. Move Vehicles (Lane -> Active)
        for (int i = 0; i < NumIntersections; ++i) {
            Intersection* inter = Intersections[i];
            for (int l = 1; l <= 5; ++l) {
                Vehicle* v = inter->MoveVehicleFromLane(l);
                if (v) {
                    active.addVehicle(v);
                }
            }
        }

        // 4. Update Active Vehicles (Crossing -> Finished)
        // ERROR FIX: Passing 2 arguments (FinishedList, CurrentTime)
        active.update(&finished, CurrentTime);

        // 5. Automatic Logic (Auto-P, Auto-X)
        for (int i = 0; i < NumIntersections; ++i) {
            Intersections[i]->CheckAutoEvents(CurrentTime, cancelled.getList());
        }

        CurrentTime++;
    }

    // --- TERMINATION CHECK ---
    bool isSimulationDone() {
        if (!EventsList.IsEmpty()) return false;
        if (!active.isEmpty()) return false;

        // Check ALL intersections are empty
        for (int i = 0; i < NumIntersections; ++i) {
            if (!Intersections[i]->IsEmpty()) return false;
        }
        return true;
    }

    ~Organizer() {
        if (Intersections) {
            for (int i = 0; i < NumIntersections; ++i) delete Intersections[i];
            delete[] Intersections;
        }
    }
};

#endif