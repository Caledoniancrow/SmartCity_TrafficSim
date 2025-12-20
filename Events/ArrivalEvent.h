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
    int getSubPriority() const override { return 1; }

    void Execute(Organizer* pOrg) override {
        Vehicle* v = nullptr;
        // Logic changed to if-else for string comparison
        if (Type == "EV") {
            v = new EV(ID, Time, XD, INT_ID, Lane_ID, Prio);
        }
        else if (Type == "PT") {
            v = new PT(ID, Time, XD, INT_ID, Lane_ID);
        }
        else if (Type == "NC") {
            v = new NC(ID, Time, XD, INT_ID, Lane_ID);
        }
        else if (Type == "FV") {
            v = new FV(ID, Time, XD, INT_ID, Lane_ID, Cargo);
        }

        if (v) {
            // REPLACE: Intersection* inter = pOrg->getIntersection();
            // WITH THIS:
            Intersection* inter = pOrg->getIntersection(INT_ID);

            if (inter) {
                if (!inter->AddVehicleToLane(v)) {
                    pOrg->SmartReroute(v);
                }
            }
            else {
                cout << "[ERROR] Invalid Intersection " << INT_ID << endl;
                delete v;
            }
        }
    }
};