#pragma once
#include "Vehicle.h"

using namespace std;

class EV : public Vehicle {
private:
    int pr;

public:
    EV(int id, int arrivalTime, int crossingDuration, int intersection, int lane, int priority)
        : Vehicle(id, "EV", arrivalTime, crossingDuration, intersection, lane), pr(priority) {
    }

    void PrintInfo() const override {
        cout << "EV - ID: " << ID << ", AT: " << AT << ", CD: " << CD << ", PR: " << pr << endl;
    }

    int CalculatePriorityScore() const {
        return (pr * 2) + WT;
    }

    int getPR() const {
        return pr;
    }
};