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

    // SWITCHING COST LOGIC
    int SwitchingCost;      // Configurable delay (e.g., 2 ticks)
    int SwitchCooldownTimer; // Counts down during switching
    int CurrentGreenLane;   // Track which lane is green (-1 if none/all red)

public:
    Intersection(int id, int maxWait, int cancelTime, int switchingCost = 2)
        : ID(id), MaxWait(maxWait), CancelT(cancelTime), SwitchingCost(switchingCost) {

        SwitchCooldownTimer = 0;
        CurrentGreenLane = -1; // Start with no green lane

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

    // --- TIMESTEP UPDATE ---
    void Update() {
        // 1. Handle Switching Cost (Cooldown)
        if (SwitchCooldownTimer > 0) {
            SwitchCooldownTimer--;
            // Ensure ALL lights are RED during cooldown
            for (int i = 0; i < 5; ++i) if (lights[i]) lights[i]->Reset();
            return; // No other updates allowed during cooldown
        }

        // 2. Update Lights Logic
        // Simple Round-Robin for Phase 2:
        // If current green light finishes, switch to next.

        if (CurrentGreenLane != -1) {
            TrafficLight* curr = lights[CurrentGreenLane];
            curr->Update();

            if (curr->isRed()) {
                // Light just turned Red (finished cycle)
                // Trigger Switching Cost
                SwitchCooldownTimer = SwitchingCost;

                // Find next lane
                int nextLane = (CurrentGreenLane + 1) % 5; // Simple loop
                // Skip blocked lanes? Logic can be smarter here.

                CurrentGreenLane = nextLane;
                // Don't turn green yet! Wait for cooldown to finish next ticks.
            }
        }
        else {
            // First start
            CurrentGreenLane = 0;
            lights[0]->ForceGreen();
        }

        // 3. Handle Blockages (Reset specific blocked lanes)
        for (int i = 0; i < 5; ++i) {
            if (blockedLanes[i] && lights[i]) lights[i]->Reset();
        }
    }

    // --- ADDITION ---
    void AddVehicleToLane(Vehicle* v) {
        if (!v) return;
        int index = v->getLN() - 1;
        if (index >= 0 && index < 5 && lanes[index]) {
            lanes[index]->AddVehicle(v);
        }
    }

    // --- REMOVAL (Green Light) ---
    Vehicle* MoveVehicleFromLane(int laneID) {
        // Only allow movement if NOT in switching cooldown
        if (SwitchCooldownTimer > 0) return nullptr;

        int index = laneID - 1;
        if (index < 0 || index >= 5 || !lanes[index]) return nullptr;

        if (lights[index]->isGreen() && !blockedLanes[index]) {
            Vehicle* v = nullptr;
            if (lanes[index]->PickNextVehicle(v)) return v;
        }
        return nullptr;
    }

    // --- AUTOMATIC LOGIC (Fixed Signature) ---
    void CheckAutoEvents(int CurrentTime, Queue<Vehicle*>* cancelledListRef) {
        for (int i = 0; i < 5; ++i) {
            if (lanes[i]) {
                lanes[i]->TickWaitingVehicles();
                lanes[i]->CheckPromotions(MaxWait, CurrentTime, nullptr);
                lanes[i]->CheckCancellations(CancelT, cancelledListRef);
            }
        }
    }

    // --- UTILS ---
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

        if (SwitchCooldownTimer > 0) cout << "   [ SWITCHING PHASE - ALL RED ]" << endl;
        else cout << "   [ Active Lane: " << (CurrentGreenLane + 1) << " ]" << endl;

        for (int i = 0; i < 5; ++i) {
            if (lanes[i]) {
                lanes[i]->PrintLaneStatus();
                cout << "   Light: ";
                if (lights[i]) lights[i]->print();
                if (blockedLanes[i]) cout << " [BLOCKED]";
                cout << endl;
            }
        }
    }

    ~Intersection() {
        for (int i = 0; i < MAX_LANES; ++i) {
            if (lanes[i]) delete lanes[i];
            if (lights[i]) delete lights[i];
        }
    }
};