#pragma once
#include "../DS/Queue.h"
#include "../Entities/Vehicle.h"

class CancelledList {
private:
    Queue<Vehicle*> cancelledQ;
public:
    void addVehicle(Vehicle* v) {
        if (v) {
            cancelledQ.enqueue(v);
        }
    }

    Queue<Vehicle*>* getList() {
        return &cancelledQ;
    }
};