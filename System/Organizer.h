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
        // Optionally pass to intersection if it stores its own copy
    }

    void AddEvent(Event* e) {
        if (!e) return;
        int priority = 100000 - e->getTime();
        EventsList.enqueue(e, priority);
    }

    void Step() {
        // 1. Process Events
        while (true) {
            Event* e = nullptr;
            if (EventsList.IsEmpty()) break;

            Event* temp = EventsList.peek();
            if (temp->getTime() > CurrentTime) {
                break;
            }

            EventsList.dequeue(e);

            if (e) {
                e->Execute(this);
                delete e;
            }
        }

        // 2. Update Intersection
        if (inter) inter->Update();

        // 3. Move Vehicles
        for (int i = 1; i <= 5; ++i) {
            Vehicle* v = inter->MoveVehicleFromLane(i);
            if (v) {
                active.addVehicle(v);
            }
        }

        // 4. Update Active
        active.update(&finished);

        // 5. Automatic Logic (Rubric: Auto-P, Auto-X)
        // Pass the CancelledList so lanes can move cars there directly
        if (inter) {
            inter->CheckAutoEvents(CurrentTime, cancelled.getList());
        }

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