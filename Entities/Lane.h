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

    bool PickNextVehicle(Vehicle*& V_ptr) {
        if (!EV_Queue.IsEmpty()) {
            EV* ev_ptr;
            EV_Queue.dequeue(ev_ptr);
            V_ptr = ev_ptr;
            TotalVehicles--;
            return true;
        }
        if (!PT_Queue.IsEmpty()) {
            PT* pt_ptr;
            PT_Queue.dequeue(pt_ptr);
            V_ptr = pt_ptr;
            TotalVehicles--;
            return true;
        }
        if (!NC_Queue.IsEmpty()) {
            NC* nc_ptr;
            NC_Queue.dequeue(nc_ptr);
            V_ptr = nc_ptr;
            TotalVehicles--;
            return true;
        }
        if (!FV_Queue.IsEmpty()) {
            FV* fv_ptr;
            FV_Queue.dequeue(fv_ptr);
            V_ptr = fv_ptr;
            TotalVehicles--;
            return true;
        }
        V_ptr = nullptr;
        return false;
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
        Queue<PT*> tempPT;
        PT* pt;
        while (PT_Queue.dequeue(pt)) {
            pt->UpdateWaitingTime();
            tempPT.enqueue(pt);
        }
        while (tempPT.dequeue(pt)) PT_Queue.enqueue(pt);

        Queue<NC*> tempNC;
        NC* nc;
        while (NC_Queue.dequeue(nc)) {
            nc->UpdateWaitingTime();
            tempNC.enqueue(nc);
        }
        while (tempNC.dequeue(nc)) NC_Queue.enqueue(nc);

        Queue<FV*> tempFV;
        FV* fv;
        while (FV_Queue.dequeue(fv)) {
            fv->UpdateWaitingTime();
            tempFV.enqueue(fv);
        }
        while (tempFV.dequeue(fv)) FV_Queue.enqueue(fv);

        // FIX: Removed unused 'EV* ev;' to fix Warning C4101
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

    ~Lane() {
        PT* pt; while (PT_Queue.dequeue(pt)) delete pt;
        NC* nc; while (NC_Queue.dequeue(nc)) delete nc;
        FV* fv; while (FV_Queue.dequeue(fv)) delete fv;
        EV* ev; while (EV_Queue.dequeue(ev)) delete ev;
    }
};