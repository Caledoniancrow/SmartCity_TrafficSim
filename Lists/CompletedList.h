#pragma once
#include "../DS/Queue.h"
#include "../Entities/Vehicle.h"

class CompletedList {
private:
    Queue<Vehicle*> completedQ;
public:
    void addVehicle(Vehicle* v) {
        if (v) completedQ.enqueue(v);
    }
    Queue<Vehicle*>* getList() { 
        return &completedQ; 
    }
};