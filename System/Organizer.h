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
    Intersection* inter;
    ActiveList active;
    CompletedList finished;
    CancelledList cancelled;
    BlockedIntersections blockedIntersections;
    CityMap cityMap;

    // Simulation Parameters 
    int MaxWait;
    int CancelTime;

public:
    PriorityQueue<Event*> EventsList;

    Organizer(Intersection* _inter)
        : CurrentTime(0), inter(_inter), MaxWait(5), CancelTime(10) {
    }

    // Getters
    int getCurrentTime() const { return CurrentTime; }
    Intersection* getIntersection() { return inter; }
    ActiveList* getActiveList() { return &active; }
    CompletedList* getFinishedList() { return &finished; }
    CancelledList* getCancelledList() { return &cancelled; }
    BlockedIntersections* getBlockedIntersections() { return &blockedIntersections; }
    CityMap* getCityMap() { return &cityMap; }

    // Parameter Setters
    void setSimulationParams(int maxWait, int cancelTime) {
        MaxWait = maxWait;
        CancelTime = cancelTime;
    }

    void AddEvent(Event* e) {
        if (!e) return;
        int priority = 100000 - e->getTime();
        EventsList.enqueue(e, priority);
    }

    void Step() {
        // 1. Process Events
        // Loop to execute ALL events happening at or before CurrentTime
        while (true) {
            Event* e = nullptr;
            if (EventsList.IsEmpty()) break;

            Event* temp = EventsList.peek();

            // CRITICAL FIX: Ensure we only process events for NOW
            // If the event time is in the future, we stop and wait for next tick.
            if (temp->getTime() > CurrentTime) {
                break;
            }

            // Event is ready (Time <= CurrentTime)
            EventsList.dequeue(e);

            if (e) {
                // Execute and clean up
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
            }
        }

        // 4. Update Active Vehicles (Crossing -> Finished)
        active.update(&finished);

        // 5. Automatic Logic (Rubric: Auto-P, Auto-X)
        if (inter) {
            inter->CheckAutoEvents(CurrentTime, cancelled.getList());
        }

        // Advance Time at the very end of the step
        CurrentTime++;
    }

    bool isSimulationDone() {
        if (!EventsList.IsEmpty()) return false;
        if (!active.isEmpty()) return false;
        if (inter && !inter->IsEmpty()) return false;
        return true;
    }
};

#endif