#pragma once
#include "Vehicle.h"
#include "EV.h"
#include "PT.h"
#include "NC.h"
#include "FV.h"
#include "../DS/Queue.h" 
#include "../DS/PriorityQueue.h" 

using namespace std;

class Lane {
private:
    int LaneID;
    int TotalVehicles;

    PriorityQueue<EV*> EV_Queue;
    Queue<PT*> PT_Queue;
    Queue<NC*> NC_Queue;
    Queue<FV*> FV_Queue;

    Queue<NC*> Cancelled_NC_Queue;

public:
    Lane(int id) : LaneID(id), TotalVehicles(0) {}

    // ... (AddVehicle, PickNextVehicle, PrintLaneStatus remain the same) ...
    // Note: ensure AddVehicle logic is present! I am abbreviating to focus on fixes.

    // Simplified AddVehicle for context:
    void AddVehicle(Vehicle* V_ptr) {
        if (!V_ptr) return;
        string type = V_ptr->getType();
        if (type == "EV") {
            EV* ev_ptr = dynamic_cast<EV*>(V_ptr);
            if (ev_ptr) {
                int score = ev_ptr->CalculatePriorityScore();
                EV_Queue.enqueue(ev_ptr, score);
                TotalVehicles++;
            }
        }
        else if (type == "PT") {
            PT_Queue.enqueue(dynamic_cast<PT*>(V_ptr));
            TotalVehicles++;
        }
        else if (type == "NC") {
            NC_Queue.enqueue(dynamic_cast<NC*>(V_ptr));
            TotalVehicles++;
        }
        else if (type == "FV") {
            FV_Queue.enqueue(dynamic_cast<FV*>(V_ptr));
            TotalVehicles++;
        }
    }

    // --- NEW HELPER: Calculate Score with Penalty ---
    int getPriorityScore(Vehicle* v) {
        if (!v) return 0;
        int score = 0;
        string type = v->getType(); // Ensure your Vehicle class has getType() returning string

        // 1. Base Score
        if (type == "EV") score = 40;
        else if (type == "PT") score = 30;
        else if (type == "FV") score = 20;
        else score = 10;

        // 2. BONUS LOGIC: Priority Downgrade
        // If vehicle has been blocked/skipped 2 or more times, penalize it.
        if (v->getBlockCount() >= 2) {
            score -= 15;
        }
        return score;
    }

    // --- UPDATED FUNCTION: Pick Winner from 4 Queues ---
    bool PickNextVehicle(Vehicle*& V_ptr) {
        // 1. Peek at the front of all queues to see who is waiting
        // We do NOT dequeue yet.
        EV* ev = nullptr; 
        if (!EV_Queue.IsEmpty()) ev = EV_Queue.peek();

        PT* pt = nullptr; 
        if (!PT_Queue.IsEmpty()) PT_Queue.peek(pt);

        FV* fv = nullptr; 
        if (!FV_Queue.IsEmpty()) FV_Queue.peek(fv);

        NC* nc = nullptr; 
        if (!NC_Queue.IsEmpty()) NC_Queue.peek(nc);

        // 2. Compare them to find the Winner
        Vehicle* winner = nullptr;
        int maxScore = -999;
        
        // Check EV
        if (ev) {
            int s = getPriorityScore(ev);
            if (s > maxScore) { maxScore = s; winner = ev; }
        }
        // Check PT
        if (pt) {
            int s = getPriorityScore(pt);
            if (s > maxScore) { maxScore = s; winner = pt; }
        }
        // Check FV
        if (fv) {
            int s = getPriorityScore(fv);
            if (s > maxScore) { maxScore = s; winner = fv; }
        }
        // Check NC
        if (nc) {
            int s = getPriorityScore(nc);
            if (s > maxScore) { maxScore = s; winner = nc; }
        }

        // If no one is waiting, return false
        if (!winner) return false;

        // 3. Check if the Winner is Broken
        // If the car at the front (the winner) is broken, the whole lane is blocked.
        if (winner->isBroken()) {
            return false; 
        }

        // 4. Winner Exits: Dequeue and Reset Count
        if (winner == ev) { EV* t; EV_Queue.dequeue(t); }
        else if (winner == pt) { PT* t; PT_Queue.dequeue(t); }
        else if (winner == fv) { FV* t; FV_Queue.dequeue(t); }
        else if (winner == nc) { NC* t; NC_Queue.dequeue(t); }
        
        winner->resetBlockCount(); // Reset history because it successfully moved
        V_ptr = winner;
        TotalVehicles--;

        // 5. Losers Wait: Increment Block Count
        // Everyone else who was at the front but didn't win gets a "block" mark.
        if (ev && ev != winner) ev->incrementBlockCount();
        if (pt && pt != winner) pt->incrementBlockCount();
        if (fv && fv != winner) fv->incrementBlockCount();
        if (nc && nc != winner) nc->incrementBlockCount();

        return true;
    }

    void PrintLaneStatus() const {
        cout << "Lane " << LaneID << " Status:" << endl;
        cout << "  EV Queue: "; EV_Queue.print();
        cout << "  PT Queue: "; PT_Queue.print();
        cout << "  NC Queue: "; NC_Queue.print();
        cout << "  FV Queue: "; FV_Queue.print();
        cout << "  Total Vehicles: " << TotalVehicles << endl;
    }

    PriorityQueue<EV*>* getEVQueue() { return &EV_Queue; }
    Queue<PT*>* getPTQueue() { return &PT_Queue; }
    Queue<NC*>* getNCQueue() { return &NC_Queue; }
    Queue<FV*>* getFVQueue() { return &FV_Queue; }

    bool isEmpty() const {
        return EV_Queue.IsEmpty() && PT_Queue.IsEmpty() && NC_Queue.IsEmpty() && FV_Queue.IsEmpty();
    }

    void CheckPromotions(int MaxWait, int CurrentTime, PriorityQueue<EV*>* evQueue) {
        Queue<PT*> tempQ;
        PT* pt = nullptr;
        while (PT_Queue.dequeue(pt)) {
            if (pt->getWT() > MaxWait) {
                // FIX: Removed "E" argument. EV constructor takes 6 arguments.
                // EV(id, arrivalTime, crossingDuration, intersection, lane, priority)
                EV* newEV = new EV(pt->GetID(), pt->getAT(), pt->getXD(), pt->getINT(), pt->getLN(), 0);
                int score = newEV->CalculatePriorityScore();
                EV_Queue.enqueue(newEV, score);
                delete pt;
                cout << "Time " << CurrentTime << ": PT " << newEV->GetID() << " promoted." << endl;
            }
            else {
                tempQ.enqueue(pt);
            }
        }
        while (tempQ.dequeue(pt)) PT_Queue.enqueue(pt);
    }

    // FIX: Changed signature to accept Queue<Vehicle*>*
    // This fixes Error C2664 / E0167
    void CheckCancellations(int CancelTime, Queue<Vehicle*>* cancelledList) {
        Queue<NC*> tempQ;
        NC* nc = nullptr;

        while (NC_Queue.dequeue(nc)) {
            if (nc->getWT() > CancelTime) {
                if (cancelledList) cancelledList->enqueue(nc); // Implicit cast NC* -> Vehicle*
                cout << "Time: Vehicle " << nc->GetID() << " cancelled." << endl;
            }
            else {
                tempQ.enqueue(nc);
            }
        }

        while (tempQ.dequeue(nc)) NC_Queue.enqueue(nc);
    }

    void TickWaitingVehicles() {
        // --- PROBABILITY CONFIG ---
        int breakChance = 2; // 0.2% chance (2 in 1000)

        // ==========================================
        // 1. HANDLE EV QUEUE
        // ==========================================
        Queue<EV*> tempEV;
        EV* ev;
        while (EV_Queue.dequeue(ev)) {
            if (ev->isBroken()) {
                ev->decrementBrokenTime();
            }
            else {
                ev->UpdateWaitingTime();
                // Random Breakdown Check
                if (rand() % 1000 < breakChance) {
                    int duration = (rand() % 10) + 5;
                    ev->breakDown(duration);
                    cout << "   [FAILURE] EV " << ev->GetID() << " BROKE DOWN in Lane " << LaneID << "!" << endl;
                }
            }
            tempEV.enqueue(ev);
        }
        while (tempEV.dequeue(ev)) {
            EV_Queue.enqueue(ev, (100000 - ev->getAT()));
        }

        // ==========================================
        // 2. HANDLE PT QUEUE
        // ==========================================
        Queue<PT*> tempPT;
        PT* pt;
        while (PT_Queue.dequeue(pt)) {
            if (pt->isBroken()) {
                pt->decrementBrokenTime();
            }
            else {
                pt->UpdateWaitingTime();
                if (rand() % 1000 < breakChance) {
                    int duration = (rand() % 10) + 5;
                    pt->breakDown(duration);
                    cout << "   [FAILURE] PT " << pt->GetID() << " BROKE DOWN in Lane " << LaneID << "!" << endl;
                }
            }
            tempPT.enqueue(pt);
        }
        while (tempPT.dequeue(pt)) PT_Queue.enqueue(pt);

        // ==========================================
        // 3. HANDLE NC QUEUE
        // ==========================================
        Queue<NC*> tempNC;
        NC* nc;
        while (NC_Queue.dequeue(nc)) {
            if (nc->isBroken()) {
                nc->decrementBrokenTime();
            }
            else {
                nc->UpdateWaitingTime();
                if (rand() % 1000 < breakChance) {
                    int duration = (rand() % 10) + 5;
                    nc->breakDown(duration);
                    cout << "   [FAILURE] NC " << nc->GetID() << " BROKE DOWN in Lane " << LaneID << "!" << endl;
                }
            }
            tempNC.enqueue(nc);
        }
        while (tempNC.dequeue(nc)) NC_Queue.enqueue(nc);

        // ==========================================
        // 4. HANDLE FV QUEUE
        // ==========================================
        Queue<FV*> tempFV;
        FV* fv;
        while (FV_Queue.dequeue(fv)) {
            if (fv->isBroken()) {
                fv->decrementBrokenTime();
            }
            else {
                fv->UpdateWaitingTime();
                if (rand() % 1000 < breakChance) {
                    int duration = (rand() % 10) + 5;
                    fv->breakDown(duration);
                    cout << "   [FAILURE] FV " << fv->GetID() << " BROKE DOWN in Lane " << LaneID << "!" << endl;
                }
            }
            tempFV.enqueue(fv);
        }
        while (tempFV.dequeue(fv)) FV_Queue.enqueue(fv);
    }


    bool RemoveVehicle(int vehicleID) {
        Queue<NC*> tempQueue;
        bool found = false;
        NC* v = nullptr;

        while (NC_Queue.dequeue(v)) {
            if (v->GetID() == vehicleID) {
                found = true;
                if (v) Cancelled_NC_Queue.enqueue(v);
            }
            else {
                tempQueue.enqueue(v);
            }
        }

        while (tempQueue.dequeue(v)) {
            NC_Queue.enqueue(v);
        }

        return found;
    }

    int getEVCount() const {
        // Assuming EV_Queue is your PriorityQueue/Queue for EVs
        return EV_Queue.getSize();
    }
    ~Lane() {
        PT* pt; while (PT_Queue.dequeue(pt)) delete pt;
        NC* nc; while (NC_Queue.dequeue(nc)) delete nc;
        FV* fv; while (FV_Queue.dequeue(fv)) delete fv;
        EV* ev; while (EV_Queue.dequeue(ev)) delete ev;
    }
};