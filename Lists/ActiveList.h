#pragma once
#include "../DS/Queue.h"
#include "../Entities/Vehicle.h"
#include "CompletedList.h"
#include <iostream>
#include <cstdlib> 

using namespace std;

struct ActiveCar {
    Vehicle* v;
    int remainingTime;
    ActiveCar(Vehicle* _v, int _time) : v(_v), remainingTime(_time) {}
};

class ActiveList {
private:
    Queue<ActiveCar*> activeQ;

public:
    void addVehicle(Vehicle* v) {
        if (!v) return;
        ActiveCar* ac = new ActiveCar(v, v->getXD());
        activeQ.enqueue(ac);
    }

    // Logic for progress + breakdowns
    void update(CompletedList* finished, int currentTime) {
        Queue<ActiveCar*> tempQ;
        ActiveCar* ac = nullptr;

        int crossingBreakChance = 1; // 0.1% chance

        while (activeQ.dequeue(ac)) {
            if (!ac || !ac->v) { delete ac; continue; }

            // 1. Check if already broken
            if (ac->v->isBroken()) {
                ac->v->decrementBrokenTime();
                tempQ.enqueue(ac);
                continue;
            }

            // 2. Random Breakdown
            if (rand() % 1000 < crossingBreakChance) {
                int duration = (rand() % 5) + 3;
                ac->v->breakDown(duration);
                cout << "[ACCIDENT] Vehicle " << ac->v->GetID() << " broke down while crossing!" << endl;
                tempQ.enqueue(ac);
                continue;
            }

            // 3. Progress
            ac->remainingTime--;

            if (ac->remainingTime <= 0) {
                ac->v->setCT(currentTime);
                finished->addVehicle(ac->v);
                delete ac;
            }
            else {
                tempQ.enqueue(ac);
            }
        }

        while (tempQ.dequeue(ac)) {
            activeQ.enqueue(ac);
        }
    }

    bool isEmpty() {
        return activeQ.IsEmpty();
    }

    bool hasActiveFV(int laneID, int intersectionID) {
        Queue<ActiveCar*> tempQ;
        ActiveCar* ac = nullptr;
        bool found = false;

        while (activeQ.dequeue(ac)) {
            if (ac->v && ac->v->getType() == "FV" &&
                ac->v->getLN() == laneID &&
                ac->v->getINT() == intersectionID) {
                found = true;
            }
            tempQ.enqueue(ac);
        }

        while (tempQ.dequeue(ac)) {
            activeQ.enqueue(ac);
        }
        return found;
    }

    void print() {
        cout << "Vehicles Crossing: ";
        Queue<ActiveCar*> tempQ;
        ActiveCar* ac = nullptr;
        bool empty = true;

        while (activeQ.dequeue(ac)) {
            empty = false;
            if (ac->v) {
                cout << ac->v->GetID() << "(XD=" << ac->remainingTime;
                if (ac->v->isBroken()) cout << "-BRK";
                cout << ") ";
            }
            tempQ.enqueue(ac);
        }

        while (tempQ.dequeue(ac)) {
            activeQ.enqueue(ac);
        }

        if (empty) cout << "None";
        cout << endl;
    }
};