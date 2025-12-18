#pragma once
#include "Event.h"
#include "../System/Organizer.h"
#include "../Entities/Vehicle.h"
#include "../Entities/EV.h"
#include "../Entities/PT.h"
#include "../Entities/NC.h"
#include "../Entities/FV.h"
#include <string> 

using namespace std;

class ArrivalEvent : public Event {
private:
    string Type;
    int XD;
    int INT_ID;
    int Lane_ID;
    int Prio;
    bool Cargo;

public:
    ArrivalEvent(int time, string type, int id, int xd, int inter, int lane, int p = 0, bool c = false)
        : Event(time, id), Type(type), XD(xd), INT_ID(inter), Lane_ID(lane), Prio(p), Cargo(c) {
    }

    void Execute(Organizer* pOrg) override {
        Vehicle* v = nullptr;
        // Logic changed to if-else for string comparison
        if (Type == "E") {
            v = new EV(ID, Time, XD, INT_ID, Lane_ID, Prio);
        }
        else if (Type == "P") {
            v = new PT(ID, Time, XD, INT_ID, Lane_ID);
        }
        else if (Type == "N") {
            v = new NC(ID, Time, XD, INT_ID, Lane_ID);
        }
        else if (Type == "F") {
            v = new FV(ID, Time, XD, INT_ID, Lane_ID, Cargo);
        }

        if (v && pOrg->getIntersection()) {
            // UPDATED: Check return value. If false, trigger Smart Rerouting.
            if (!pOrg->getIntersection()->AddVehicleToLane(v)) {
                // Lane/Intersection blocked, send to Smart Reroute logic in Organizer
                pOrg->SmartReroute(v);
            }
        }
    }
};