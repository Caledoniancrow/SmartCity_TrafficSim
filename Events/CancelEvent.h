#pragma once
#include "Event.h"
#include "../System/Organizer.h"
#include <iostream>

class CancelEvent : public Event {
private:
    int INT_ID;
    int Lane_ID;

public:
    CancelEvent(int time,int vehicleID,int inter,int lane): Event(time,vehicleID), INT_ID(inter),Lane_ID(lane) {}

    int getSubPriority() const override { 
        return 4; 
    }

    void Execute(Organizer* pOrg) override {
        cout<<"Time"<<Time<<": Executing Cancel Request for Vehicle"<<ID<<endl;

        Intersection* inter= pOrg->getIntersection(ID);
        if (inter) {
            cout<<"(Signal sent to Intersection to remove vehicle"<<ID<< endl;
        }
    }
};