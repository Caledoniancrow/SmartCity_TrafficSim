#pragma once
#include "Lane.h"
#include "Vehicle.h"
#include "TrafficLight.h"
#include <iostream>

using namespace std;
class Intersection {
private:
    int ID;
    static const int MAX_LANES=10;
    Lane* lanes[MAX_LANES];
    TrafficLight* lights[MAX_LANES];
    bool blockedLanes[MAX_LANES];
    int blockedTimer[MAX_LANES];
    int MaxWait;
    int CancelT;
    int SwitchingCost;
    int SwitchCooldownTimer;
    int CurrentGreenLane;
public:
    Intersection(int id,int maxWait,int cancelTime,int switchingCost=2)
        :ID(id),MaxWait(maxWait),CancelT(cancelTime),SwitchingCost(switchingCost) {

        SwitchCooldownTimer=0;
        CurrentGreenLane= -1;

        for (int i= 0;i<5;++i) {
            lanes[i]= new Lane(i+1);
            lights[i]=new TrafficLight(5,2,10);
            blockedLanes[i]= false;
            blockedTimer[i] = 0;
        }
        for (int i= 5;i<MAX_LANES;++i) {
            lanes[i]=nullptr;
            lights[i]= nullptr;
            blockedLanes[i]= false;
            blockedTimer[i] = 0;
        }
    }

    void setParams(int maxWait, int cancelTime) {
        this->MaxWait = maxWait;
        this->CancelT = cancelTime;
    }

    int getCurrentGreenLaneID() const {
        return (CurrentGreenLane== -1)? 0 :(CurrentGreenLane +1);
    }

    
    void Update(bool lockedByFV = false) {
        if (SwitchCooldownTimer > 0) {
            SwitchCooldownTimer--;
            if (SwitchCooldownTimer ==0) {
                if (CurrentGreenLane != -1 &&lights[CurrentGreenLane]) {
                    lights[CurrentGreenLane]->ForceGreen();
                }
            }
            return;
        }

        if (CurrentGreenLane != -1) {
            TrafficLight* curr= lights[CurrentGreenLane];
            if (curr) curr->Update();
            if (curr && curr->isRed()) {
                if (lockedByFV) {
                    curr->ForceGreen();
                }
                else {
                    SwitchCooldownTimer= SwitchingCost;
                    int nextLane =(CurrentGreenLane + 1) %5;
                    CurrentGreenLane= nextLane;
                }
            }
        }
        else {
            CurrentGreenLane = 0;
            if (lights[0]) lights[0]->ForceGreen();
        }

        for (int i=0; i< 5;++i) {
            if (blockedLanes[i] && lights[i]) lights[i]->Reset();
        }
    }

    bool AddVehicleToLane(Vehicle* v) {
        if (!v) {
            return false;
        }

        int laneID = v->getLN();
        int index = laneID - 1;

        
        if (index >= 0 && index < 5 && lanes[index]) {

            
            if (blockedLanes[index]) {
               
                cout << "[INT] Lane " << laneID << " is BLOCKED. Rejecting vehicle for Global Reroute." << endl;
                return false;
            }
            

            lanes[index]->AddVehicle(v);
            return true;
        }
        else {
            cout << "[ERROR] Vehicle assigned to invalid Lane " << laneID << endl;
            return false;
        }
    }

    Vehicle* MoveVehicleFromLane(int laneID) {
        if (SwitchCooldownTimer > 0) {
            return nullptr;
        }
        int index= laneID - 1;
        if (index < 0 || index >= 5 || !lanes[index]) {
            return nullptr;
        }
        if (lights[index]->isGreen() && !blockedLanes[index]) {
            Vehicle* v=nullptr;
            if (lanes[index]->PickNextVehicle(v)) {
                return v;
            }
        }
        return nullptr;
    }

    void CheckAutoEvents(int CurrentTime, Queue<Vehicle*>* cancelledListRef) {
        for (int i = 0; i < 5; ++i) {

            if (blockedLanes[i] && blockedTimer[i] > 0) {
                blockedTimer[i]--; 

                
                if (blockedTimer[i] <= 0) {
                    blockedLanes[i] = false;
                    blockedTimer[i] = 0;
                    
                }
            }
            
            if (lanes[i]) {
                lanes[i]->TickWaitingVehicles();
                lanes[i]->CheckPromotions(MaxWait, CurrentTime, nullptr);
                lanes[i]->CheckCancellations(CancelT, cancelledListRef);
            }
        }
    }

    bool RemoveVehicle(int vehicleID) {
        for (int i= 0;i< 5;++i) {
            if (lanes[i] && lanes[i]->RemoveVehicle(vehicleID)) {
                return true;
            }
        }
        return false;
    }

    void SetLaneBlockage(int laneID, bool status, int duration) {
        int index = laneID - 1;
        if (index >= 0 && index < 5) {
            blockedLanes[index] = status;

            if (status) {
                
                blockedTimer[index] = duration;
            }
            else {
               
                blockedTimer[index] = 0;
            }
        }
    }

    bool IsEmpty() const {
        for (int i= 0; i<5; ++i) {
            if (lanes[i] && !lanes[i]->isEmpty()) {
                return false;
            }
        }
        return true;
    }

    void PrintStatus() const {
        cout<<"--- Intersection"<<ID<<"Status ---"<<endl;

        bool allBlocked= true;
        for (int i= 0;i<5;++i) if (!blockedLanes[i]) allBlocked= false;

        if (allBlocked) {
            cout<<"[CRITICAL: INTERSECTION FULLY BLOCKED / CLOSED ]]"<<endl;
        }

        if (SwitchCooldownTimer > 0) {
            cout << "[SWITCHING PHASE-ALL RED]" << endl;
        }
        else 
            cout<<"[Active Lane:"<<(CurrentGreenLane + 1)<<"]"<<endl;

        for (int i =0; i <5;++i) {
            if (lanes[i]) {
                lanes[i]->PrintLaneStatus();
                cout<<"Light:";
                if (lights[i]) lights[i]->print();

                if (blockedLanes[i]) cout<<"[!BLOCKED!]";

                cout<<endl;
            }
        }
    }

    int getTotalEVQueueSize() const {
        int total= 0;
        for (int i=0;i <5;++i) {
            if (lanes[i]) {
                total += lanes[i]->getEVCount();
            }
        }
        return total;
    }
    ~Intersection() {
        for (int i= 0;i<MAX_LANES; ++i) {
            if (lanes[i]) delete lanes[i];
            if (lights[i]) delete lights[i];
        }
    }
};