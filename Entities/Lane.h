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
    Lane(int id) : LaneID(id),TotalVehicles(0) {}

    void AddVehicle(Vehicle* V_ptr) {
        if (!V_ptr) return;
        string type= V_ptr->getType();
        if (type=="EV") {
            EV* ev_ptr= dynamic_cast<EV*>(V_ptr);
            if (ev_ptr) {
                int score = ev_ptr->CalculatePriorityScore();
                EV_Queue.enqueue(ev_ptr,score);
                TotalVehicles++;
            }
        }
        else if (type=="PT") {
            PT_Queue.enqueue(dynamic_cast<PT*>(V_ptr));
            TotalVehicles++;
        }
        else if (type=="NC") {
            NC_Queue.enqueue(dynamic_cast<NC*>(V_ptr));
            TotalVehicles++;
        }
        else if (type=="FV") {
            FV_Queue.enqueue(dynamic_cast<FV*>(V_ptr));
            TotalVehicles++;
        }
    }

    int getPriorityScore(Vehicle* v) {
        if (!v) {
            return 0;
        }
        int score= 0;
        string type= v->getType(); 

        if (type=="EV") {
            score= 40;
        }
        else if (type=="PT") {
            score=30;
        }
        else if (type=="FV") {
            score= 20;
        }
        else
            score=10;

        if (v->getBlockCount() >=2) {
            score -=15;
        }
        return score;
    }

    bool PickNextVehicle(Vehicle*& V_ptr) {
        EV* ev= nullptr; 
        if (!EV_Queue.IsEmpty()) ev =EV_Queue.peek();

        PT* pt=nullptr; 
        if (!PT_Queue.IsEmpty()) {
            PT_Queue.peek(pt);
        }

        FV* fv= nullptr; 
        if (!FV_Queue.IsEmpty()) {
            FV_Queue.peek(fv);
        }

        NC* nc=nullptr; 
        if (!NC_Queue.IsEmpty()) {
            NC_Queue.peek(nc);
        }

        Vehicle* winner= nullptr;
        int maxScore= -999;
        
        if (ev) {
            int s= getPriorityScore(ev);
            if (s > maxScore){
                maxScore= s; winner =ev;
            }
        }
        if (pt) {
            int s= getPriorityScore(pt);
            if (s > maxScore){
                maxScore= s;winner= pt;
            }
        }
        if (fv) {
            int s= getPriorityScore(fv);
            if (s > maxScore) {
                maxScore= s; winner= fv; 
            }
        }

        if (nc) {
            int s= getPriorityScore(nc);
            if (s > maxScore) {
                maxScore= s; winner =nc;
            }
        }

        if (!winner) {
            return false;
        }

        if (winner->isBroken()) {
            return false; 
        }

        if (winner== ev) {
            EV* t; EV_Queue.dequeue(t);
        }
        else if (winner==pt) {
            PT* t; PT_Queue.dequeue(t);
        }
        else if (winner==fv) {
            FV* t; FV_Queue.dequeue(t); 
        }
        else if (winner==nc) {
            NC* t; NC_Queue.dequeue(t);
        }
        
        winner->resetBlockCount(); 
        V_ptr= winner;
        TotalVehicles--;

        if (ev && ev != winner) {
            ev->incrementBlockCount();
        }
        if (pt && pt != winner) {
            pt->incrementBlockCount();
        }
        if (fv && fv != winner) {
            fv->incrementBlockCount();
        }
        if (nc && nc != winner) {
            nc->incrementBlockCount();
        }

        return true;
    }

    void PrintLaneStatus() const {
        cout<<"Lane"<<LaneID<<"Status:"<<endl;
        cout<<"EV Queue:";EV_Queue.print();
        cout<<"PT Queue:";PT_Queue.print();
        cout<<"NC Queue:";NC_Queue.print();
        cout<<"FV Queue:";FV_Queue.print();
        cout<<"Total Vehicles:"<<TotalVehicles<<endl;
    }

    PriorityQueue<EV*>* getEVQueue() {
        return &EV_Queue; 
    }
    Queue<PT*>* getPTQueue() { 
        return &PT_Queue; 
    }
    Queue<NC*>* getNCQueue() {
        return &NC_Queue; 
    }
    Queue<FV*>* getFVQueue() {
        return &FV_Queue; 
    }

    bool isEmpty() const {
        return EV_Queue.IsEmpty() && PT_Queue.IsEmpty() && NC_Queue.IsEmpty() && FV_Queue.IsEmpty();
    }

    void CheckPromotions(int MaxWait, int CurrentTime, PriorityQueue<EV*>* evQueue) {
        Queue<PT*> tempQ;
        PT* pt= nullptr;
        while (PT_Queue.dequeue(pt)) {
            if (pt->getWT() >MaxWait) {
                EV* newEV= new EV(pt->GetID(),pt->getAT(),pt->getXD(),pt->getINT(),pt->getLN(),0);
                int score= newEV->CalculatePriorityScore();
                EV_Queue.enqueue(newEV,score);
                delete pt;
                cout<<"Time"<<CurrentTime<<":PT"<<newEV->GetID()<<"promoted"<<endl;
            }
            else {
                tempQ.enqueue(pt);
            }
        }
        while (tempQ.dequeue(pt)) {
            PT_Queue.enqueue(pt);
        }
    }

    void CheckCancellations(int CancelTime,Queue<Vehicle*>* cancelledList) {
        Queue<NC*> tempQ;
        NC* nc=nullptr;

        while (NC_Queue.dequeue(nc)) {
            if (nc->getWT() > CancelTime) {
                if (cancelledList) cancelledList->enqueue(nc); 
                cout<<"Time:Vehicle"<<nc->GetID()<<"cancelled"<<endl;
            }
            else {
                tempQ.enqueue(nc);
            }
        }

        while (tempQ.dequeue(nc)) {
            NC_Queue.enqueue(nc);
        }
    }

    void TickWaitingVehicles() {
        int breakChance = 2;
        Queue<EV*> tempEV;
        EV* ev;
        while (EV_Queue.dequeue(ev)) {
            if (ev->isBroken()) {
                ev->decrementBrokenTime();
            }
            else {
                ev->UpdateWaitingTime();
                if (rand() % 1000 < breakChance) {
                    int duration= (rand() % 10)+5;
                    ev->breakDown(duration);
                    cout<<"[FAILURE] EV"<<ev->GetID()<<"BROKE DOWN in Lane"<<LaneID<<"!"<<endl;
                }
            }
            tempEV.enqueue(ev);
        }
        while (tempEV.dequeue(ev)) {
            EV_Queue.enqueue(ev,(100000 - ev->getAT()));
        }

        Queue<PT*> tempPT;
        PT* pt;
        while (PT_Queue.dequeue(pt)) {
            if (pt->isBroken()) {
                pt->decrementBrokenTime();
            }
            else {
                pt->UpdateWaitingTime();
                if (rand() %1000 < breakChance) {
                    int duration= (rand() % 10)+ 5;
                    pt->breakDown(duration);
                    cout<<"[FAILURE] PT"<<pt->GetID()<<"BROKE DOWN in Lane"<<LaneID<<"!"<<endl;
                }
            }
            tempPT.enqueue(pt);
        }
        while (tempPT.dequeue(pt)) {
            PT_Queue.enqueue(pt);
    }

        Queue<NC*> tempNC;
        NC* nc;
        while (NC_Queue.dequeue(nc)) {
            if (nc->isBroken()) {
                nc->decrementBrokenTime();
            }
            else {
                nc->UpdateWaitingTime();
                if (rand() % 1000 < breakChance) {
                    int duration=(rand() % 10) +5;
                    nc->breakDown(duration);
                    cout<<"[FAILURE] NC"<<nc->GetID()<<"BROKE DOWN in Lane"<<LaneID<<"!"<<endl;
                }
            }
            tempNC.enqueue(nc);
        }
        while (tempNC.dequeue(nc)) {
            NC_Queue.enqueue(nc);
        }

        
        Queue<FV*> tempFV;
        FV* fv;
        while (FV_Queue.dequeue(fv)) {
            if (fv->isBroken()) {
                fv->decrementBrokenTime();
            }
            else {
                fv->UpdateWaitingTime();
                if (rand()% 1000 < breakChance) {
                    int duration= (rand() %10) +5;
                    fv->breakDown(duration);
                    cout<<"[FAILURE] FV"<<fv->GetID()<<"BROKE DOWN in Lane"<<LaneID<<"!"<<endl;
                }
            }
            tempFV.enqueue(fv);
        }
        while (tempFV.dequeue(fv)) {
            FV_Queue.enqueue(fv);
        }
    }


    bool RemoveVehicle(int vehicleID) {
        Queue<NC*> tempQueue;
        bool found= false;
        NC* v= nullptr;

        while (NC_Queue.dequeue(v)) {
            if (v->GetID()==vehicleID) {
                found= true;
                if (v) {
                    Cancelled_NC_Queue.enqueue(v);
                }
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
        return EV_Queue.getSize();
    }
    ~Lane() {
        PT* pt;
        while (PT_Queue.dequeue(pt)) {
            delete pt;
        }
        NC* nc;
        while (NC_Queue.dequeue(nc)) {
            delete nc;
        }
        FV* fv;
        while (FV_Queue.dequeue(fv)) {
            delete fv;
        }
        EV* ev;
        while (EV_Queue.dequeue(ev)) {
            delete ev;
        }
    }
};