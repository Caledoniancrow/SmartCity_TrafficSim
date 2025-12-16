#pragma once
#include "Vehicle.h"
using namespace std;

class FV : public Vehicle {
private:
    bool CargoFlag;

public:
    FV(int id, int arrivalTime, int crossingDuration, int intersection, int lane, bool cargo)
        : Vehicle(id, "FV", arrivalTime, crossingDuration, intersection, lane), CargoFlag(cargo) {
    }

    void PrintInfo() const override {
        cout << "FV - ID: " << ID << ", AT: " << AT << ", CD:" << CD
            << ", Cargo: " << (CargoFlag ? "High" : "Normal") << endl;
    }

    bool HasHighPriorityCargo() const {
        return CargoFlag;
    }
};