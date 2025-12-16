#pragma once
#include "Vehicle.h"
using namespace std;

class NC : public Vehicle {
public:
    NC(int id, int arrivalTime, int crossingDuration, int intersection, int lane)
        : Vehicle(id, "NC", arrivalTime, crossingDuration, intersection, lane) {
    }

    void PrintInfo() const override {
        cout << "NC Vehicle - ID: " << ID << ", AT:" << AT << ", CD:" << CD << endl;
    }

    bool CheckForCancellation(int CancelT) const {
        return WT > CancelT;
    }
};