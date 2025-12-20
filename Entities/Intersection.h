#pragma once
#include "Lane.h"
#include "Vehicle.h"
#include "TrafficLight.h"
#include <iostream>

using namespace std;

class Intersection {
private:
    int ID;
    static const int MAX_LANES = 10;
    Lane* lanes[MAX_LANES];
    TrafficLight* lights[MAX_LANES];
    bool blockedLanes[MAX_LANES];

    int MaxWait;
    int CancelT;

    int SwitchingCost;
    int SwitchCooldownTimer;
    int CurrentGreenLane;

public:

    Intersection(int id, int maxWait, int cancelTime, int switchingCost = 2)
        : ID(id), MaxWait(maxWait), CancelT(cancelTime), SwitchingCost(switchingCost) {

        SwitchCooldownTimer = 0;
        CurrentGreenLane = -1;

        for (int i = 0; i < 5; ++i) {
            lanes[i] = new Lane(i + 1);
            lights[i] = new TrafficLight(5, 2, 10);
            blockedLanes[i] = false;
        }
        for (int i = 5; i < MAX_LANES; ++i) {
            lanes[i] = nullptr;
            lights[i] = nullptr;
            blockedLanes[i] = false;
        }
    }

    int getCurrentGreenLaneID() const {
        return (CurrentGreenLane == -1) ? 0 : (CurrentGreenLane + 1);
    }

    void setParams(int maxWait, int cancelTime) {
        this->MaxWait = maxWait;
        this->CancelT = cancelTime;
    }

    // MODIFIED: Update now takes a lock parameter
    void Update(bool lockedByFV = false) {
        if (SwitchCooldownTimer > 0) {
            SwitchCooldownTimer--;
            if (SwitchCooldownTimer == 0) {
                if (CurrentGreenLane != -1 && lights[CurrentGreenLane]) {
                    lights[CurrentGreenLane]->ForceGreen();
                }
            }
            return;
        }

        if (CurrentGreenLane != -1) {
            TrafficLight* curr = lights[CurrentGreenLane];
            if (curr) curr->Update();

            // If light wants to turn Red...
            if (curr && curr->isRed()) {
                if (lockedByFV) {
                    // LANE LOCKED: Extend Green Light
                    curr->ForceGreen();
                    // Optional: cout << " [INT] Light kept GREEN for FV crossing." << endl;
                }
                else {
                    // Normal Switch
                    SwitchCooldownTimer = SwitchingCost;
                    int nextLane = (CurrentGreenLane + 1) % 5;
                    CurrentGreenLane = nextLane;
                }
            }
        }
        else {
            CurrentGreenLane = 0;
            if (lights[0]) lights[0]->ForceGreen();
        }

        for (int i = 0; i < 5; ++i) {
            if (blockedLanes[i] && lights[i]) lights[i]->Reset();
        }
    }

    // UPDATED: Returns bool. True if added, False if blocked/reroute needed.
    bool AddVehicleToLane(Vehicle* v) {
        if (!v) return false;
        int laneID = v->getLN();
        int index = laneID - 1;

        if (index >= 0 && index < 5 && lanes[index]) {
            // Check Blockage
            if (blockedLanes[index]) {
                cout << "[INT] Lane " << laneID << " is blocked by accident." << endl;

                // Attempt Local Reroute first (Bonus point: Reroute Policy)
                for (int i = 0; i < 5; ++i) {
                    if (!blockedLanes[i] && lanes[i]) {
                        cout << " -> Local Reroute to Lane " << (i + 1) << endl;
                        lanes[i]->AddVehicle(v);
                        return true; // Successfully added locally
                    }
                }

                // If all lanes blocked, return false to trigger Smart Rerouting (Global)
                cout << " -> All lanes blocked! Requesting Global Reroute." << endl;
                return false;
            }

            // Normal Addition
            lanes[index]->AddVehicle(v);
            return true;
        }
        else {
            cout << "Error: Vehicle assigned to invalid Lane " << laneID << endl;
            return false;
        }
    }

    // ... (MoveVehicleFromLane, CheckAutoEvents, RemoveVehicle, etc. remain same) ...
    // Including abbreviated versions to keep file valid/compile-ready

    Vehicle* MoveVehicleFromLane(int laneID) {
        if (SwitchCooldownTimer > 0) return nullptr;
        int index = laneID - 1;
        if (index < 0 || index >= 5 || !lanes[index]) return nullptr;
        if (lights[index]->isGreen() && !blockedLanes[index]) {
            Vehicle* v = nullptr;
            if (lanes[index]->PickNextVehicle(v)) return v;
        }
        return nullptr;
    }

    void CheckAutoEvents(int CurrentTime, Queue<Vehicle*>* cancelledListRef) {
        for (int i = 0; i < 5; ++i) {
            if (lanes[i]) {
                lanes[i]->TickWaitingVehicles();
                lanes[i]->CheckPromotions(MaxWait, CurrentTime, nullptr);
                lanes[i]->CheckCancellations(CancelT, cancelledListRef);
            }
        }
    }

    bool RemoveVehicle(int vehicleID) {
        for (int i = 0; i < 5; ++i) {
            if (lanes[i] && lanes[i]->RemoveVehicle(vehicleID)) return true;
        }
        return false;
    }

    void SetLaneBlockage(int laneID, bool status) {
        int index = laneID - 1;
        if (index >= 0 && index < 5) blockedLanes[index] = status;
    }

    bool IsEmpty() const {
        for (int i = 0; i < 5; ++i) {
            if (lanes[i] && !lanes[i]->isEmpty()) return false;
        }
        return true;
    }

    void PrintStatus() const {
        cout << "--- Intersection " << ID << " Status ---" << endl;

        // Check if ALL lanes are blocked (Road Closure)
        bool allBlocked = true;
        for (int i = 0; i < 5; ++i) if (!blockedLanes[i]) allBlocked = false;

        if (allBlocked) {
            cout << "   [[[ CRITICAL: INTERSECTION FULLY BLOCKED / CLOSED ]]]" << endl;
        }

        if (SwitchCooldownTimer > 0) cout << "   [ SWITCHING PHASE - ALL RED ]" << endl;
        else cout << "   [ Active Lane: " << (CurrentGreenLane + 1) << " ]" << endl;

        for (int i = 0; i < 5; ++i) {
            if (lanes[i]) {
                lanes[i]->PrintLaneStatus();
                cout << "   Light: ";
                if (lights[i]) lights[i]->print();

                // Enhanced Block Display
                if (blockedLanes[i]) cout << " [!!! BLOCKED !!!]";

                cout << endl;
            }
        }
    }

    int getTotalEVQueueSize() const {
        int total = 0;
        for (int i = 0; i < 5; ++i) {
            if (lanes[i]) {
                total += lanes[i]->getEVCount();
            }
        }
        return total;
    }

    ~Intersection() {
        for (int i = 0; i < MAX_LANES; ++i) {
            if (lanes[i]) delete lanes[i];
            if (lights[i]) delete lights[i];
        }
    }
};