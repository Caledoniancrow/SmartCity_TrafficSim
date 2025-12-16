#pragma once
#include "../DS/Queue.h"
#include "../Entities/Vehicle.h"
#include "CompletedList.h"
#include <iostream>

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

    void update(CompletedList* finished) {
        Queue<ActiveCar*> tempQ;
        ActiveCar* ac = nullptr;

        while (activeQ.dequeue(ac)) {
            ac->remainingTime--;
            if (ac->remainingTime <= 0) {
                // Before finishing, calculate total statistics if needed
                // e.g., ac->v->setFinishTime(CurrentTime);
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

    // REQUIREMENT: Print "Vehicles Crossing: ID (XD remaining = X)"
    void print() {
        cout << "Vehicles Crossing: ";

        // We need to peek/iterate without destroying.
        // Since Queue usually destroys on dequeue, we dequeue/print/enqueue.

        Queue<ActiveCar*> tempQ;
        ActiveCar* ac = nullptr;
        bool empty = true;

        while (activeQ.dequeue(ac)) {
            empty = false;
            cout << ac->v->GetID() << " (XD rem=" << ac->remainingTime << ") ";
            tempQ.enqueue(ac);
        }

        // Restore
        while (tempQ.dequeue(ac)) {
            activeQ.enqueue(ac);
        }

        if (empty) cout << "None";
        cout << endl;
    }
};