#pragma once
#include "Vehicle.h"
using namespace std;

class PT : public Vehicle {
public:
    PT(int id, int arrivalTime, int crossingDuration, int intersection, int lane)
        : Vehicle(id, "PT", arrivalTime, crossingDuration, intersection, lane) {
    }

    void PrintInfo() const override {
        cout << "PT Vehicle - ID: " << ID << ", AT: " << AT << " , CD:" << CD << endl;
    }

    bool CheckForPromotion(int MaximumWaitingtime) const {
        return WT >= MaximumWaitingtime;
    }
};