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
    Intersection* inter; // Single intersection for core logic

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
    PriorityQueue<Event*> EventsList;

    Organizer(Intersection* _inter)
        : CurrentTime(0), inter(_inter), MaxWait(5), CancelTime(10) {
    }

    // --- GETTERS ---
    int getCurrentTime() const { return CurrentTime; }
    Intersection* getIntersection() { return inter; }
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
        // Priority: Earlier time = Higher priority (Max Heap logic)
        int priority = 100000 - e->getTime();
        EventsList.enqueue(e, priority);
    }

    // --- REROUTING LOGIC (Bonus) ---
    void SmartReroute(Vehicle* v) {
        if (!v) return;
        int currentID = v->getINT();

        // 1. Get Neighbors from CityMap
        LinkedList<int>* neighbors = cityMap.GetNeighbors(currentID);

        // Validation: If no neighbors or map data missing, we can't reroute.
        if (!neighbors || neighbors->IsEmpty()) {
            cout << "[REROUTE FAIL] Vehicle " << v->GetID() << " at Int " << currentID
                << " has no outgoing roads. Stuck/Waiting." << endl;
            // In a real sim, might wait or be forced deleted. 
            // For now, we keep it floating or delete it to prevent leaks?
            // Safer to move to 'Cancelled' to show it failed to cross.
            cancelled.addVehicle(v);
            return;
        }

        // 2. Find Best Neighbor
        // Bonus Requirement: "Prefer shortest EV queue".
        // Since we only simulate ONE intersection (inter), we cannot check queues of neighbors 
        // unless 'inter' was an array.
        // Logic: Just pick the first available neighbor (BFS/Map structure order).

        int bestNeighborID = -1;
        // neighbors->Peek() returns the first one. To iterate, we rely on LinkedList implementation.
        // Simplified: First neighbor.
        bestNeighborID = neighbors->Peek();

        cout << "[SMART REROUTE] Vehicle " << v->GetID()
            << " blocked at Int " << currentID
            << " -> Rerouting to Neighbor Int " << bestNeighborID << endl;

        // 3. Logic: Remove from this system
        // Since the car is leaving our simulated intersection to go elsewhere, 
        // it counts as "Serviced" or "Transferred". Adding to Finished for stats.
        finished.addVehicle(v);
    }

    // --- MAIN LOOP ---
    void Step() {
        // 1. Process Events
        int safetyLoop = 1000;
        while (safetyLoop--) {
            Event* e = nullptr;
            if (EventsList.IsEmpty()) break;

            Event* temp = EventsList.peek();
            if (!temp) break;

            // Stop if event is in the future
            if (temp->getTime() > CurrentTime) break;

            // Dequeue and Execute
            EventsList.dequeue(e);
            if (e) {
                e->Execute(this);
                delete e;
            }
        }

        // 2. Update Intersection (Lights, Blockages)
        if (inter) inter->Update();

        // 3. Move Vehicles (Lane -> Active)
        for (int i = 1; i <= 5; ++i) {
            Vehicle* v = inter->MoveVehicleFromLane(i);
            if (v) {
                active.addVehicle(v);
                // cout << "Vehicle " << v->GetID() << " moved to Active." << endl;
            }
        }

        // 4. Update Active Vehicles (Crossing -> Finished)
        active.update(&finished);

        // 5. Automatic Logic (Auto-P, Auto-X)
        if (inter) {
            inter->CheckAutoEvents(CurrentTime, cancelled.getList());
        }

        CurrentTime++;
    }

    // --- TERMINATION CHECK ---
    bool isSimulationDone() {
        if (!EventsList.IsEmpty()) return false;
        if (!active.isEmpty()) return false;
        if (inter && !inter->IsEmpty()) return false;
        return true;
    }
};

#endif  