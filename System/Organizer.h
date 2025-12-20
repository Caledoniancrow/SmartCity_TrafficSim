#ifndef ORGANIZER_H_INCLUDED
#define ORGANIZER_H_INCLUDED
#pragma once

#include "../DS/PriorityQueue.h"
#include "../Entities/Intersection.h"
#include "../Entities/CityMap.h" 
#include "../Lists/ActiveList.h"
#include "../Lists/CompletedList.h"
#include "../Lists/CancelledList.h"
#include "../Lists/BlockedIntersections.h"
#include "../Events/Event.h"

class Organizer {
private:
    int CurrentTime;
    Intersection** Intersections;
    int NumIntersections;
    ActiveList active;
    CompletedList finished;
    CancelledList cancelled;
    BlockedIntersections blockedIntersections;
    CityMap cityMap;
    int MaxWait;
    int CancelTime;

public:
    void UpdateIntersectionParams(int id,int maxWait,int cancelTime) {
        int index= id - 1;

        if (index >=0 && index< NumIntersections) {
            Intersections[index]->setParams(maxWait,cancelTime);
        }
    }
    PriorityQueue<Event*> EventsList;

    Organizer() :CurrentTime(0),Intersections(nullptr),NumIntersections(0),MaxWait(5),CancelTime(10) {}

    void InitializeIntersections(int count,int maxWait,int cancelT) {
        if (Intersections) {
            for (int i = 0; i< NumIntersections; ++i) { 
                delete Intersections[i];
            }
            delete[] Intersections;
        }

        NumIntersections= count;
        MaxWait= maxWait;
        CancelTime= cancelT;
        Intersections= new Intersection * [NumIntersections];

        for (int i=0; i< NumIntersections;++i) {
            Intersections[i]= new Intersection(i + 1,MaxWait,CancelTime);
        }
    }

    int getCurrentTime() const { 
        return CurrentTime;
    }

    Intersection* getIntersection(int id) {
        if (id >= 1 && id <= NumIntersections) {
            return Intersections[id - 1];
        }
        return nullptr;
    }

    int getNumIntersections() const { 
        return NumIntersections;
    }

    ActiveList* getActiveList() { 
        return &active;
    }
    CompletedList* getFinishedList() { 
        return &finished; 
    }
    CancelledList* getCancelledList() {
        return &cancelled; 
    }
    BlockedIntersections* getBlockedIntersections() {
        return &blockedIntersections; 
    }
    CityMap* getCityMap() {
        return &cityMap;
    }

    void setSimulationParams(int maxWait,int cancelTime) {
        MaxWait= maxWait;
        CancelTime= cancelTime;
    }

    void AddEvent(Event* e) {
        if (!e) {
            return;
        }
        int priority= (100000 - e->getTime()) * 10 + e->getSubPriority();
        EventsList.enqueue(e,priority);
    }



    void SmartReroute(Vehicle* v) {
        if (!v) {
            return;
        }
        int currentID= v->getINT();

        LinkedList<int>* neighbors= cityMap.GetNeighbors(currentID);

        if (!neighbors || neighbors->IsEmpty()) {
            cout<<"[REROUTE FAIL] Vehicle"<<v->GetID()<<"stuck at Int"<<currentID<<endl;
            cancelled.addVehicle(v);
            return;
        }

        int bestNeighborID= -1;
        int minEVs= 999999; 

        int count= neighbors->GetSize();
        for (int i= 0;i <count;++i) {
            int neighborID;
            if (neighbors->get(i, neighborID)) {

                Intersection* neighborInter= getIntersection(neighborID);

                if (neighborInter) {
                    int evCount= neighborInter->getTotalEVQueueSize();

                    if (evCount < minEVs) {
                        minEVs = evCount;
                        bestNeighborID= neighborID;
                    }
                }
            }
        }

        if (bestNeighborID == -1) {
            bestNeighborID = neighbors->Peek();
        }

        cout<<"[SMART REROUTE] Vehicle"<<v->GetID()<<"(Int"<<currentID<<") rerouting to Int "<<bestNeighborID<<"(EV Load:"<<minEVs<<")"<<endl;

        finished.addVehicle(v);
    }

    void Step() {
        int safetyLoop= 1000;
        while (safetyLoop--) {
            Event* e= nullptr;
            if (EventsList.IsEmpty()) {
                break;
            }

            Event* temp= EventsList.peek();
            if (!temp || temp->getTime() > CurrentTime) {
                break;
            }

            EventsList.dequeue(e);
            if (e) {
                e->Execute(this);
                delete e;
            }
        }

        for (int i= 0;i< NumIntersections; ++i) {
            Intersection* inter= Intersections[i];

            bool fvLock= false;
            int greenLane= inter->getCurrentGreenLaneID();

            if (greenLane > 0) {
                fvLock=active.hasActiveFV(greenLane,i + 1);
            }

            inter->Update(fvLock);
        }

        for (int i= 0;i < NumIntersections; ++i) {
            Intersection* inter = Intersections[i];
            for (int l= 1;l <= 5;++l) {
                Vehicle* v= inter->MoveVehicleFromLane(l);
                if (v) {
                    active.addVehicle(v);
                }
            }
        }

        active.update(&finished,CurrentTime);

        for (int i= 0; i<NumIntersections; ++i) {
            Intersections[i]->CheckAutoEvents(CurrentTime,cancelled.getList());
        }

        CurrentTime++;
    }

    bool isSimulationDone() {
        if (!EventsList.IsEmpty()) {
            return false;
        }
        if (!active.isEmpty()) {
            return false;
        }

        for (int i= 0; i < NumIntersections; ++i) {
            if (!Intersections[i]->IsEmpty()) {
                return false;
            }
        }
        return true;
    }

    ~Organizer() {
        if (Intersections) {
            for (int i = 0; i < NumIntersections; ++i) {
                delete Intersections[i];
            }
            delete[] Intersections;
        }
    }
};

#endif