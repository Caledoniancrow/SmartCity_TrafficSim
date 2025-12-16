#pragma once
#include "Event.h"
#include "../System/Organizer.h" // Needs full access to Organizer to add cars
#include "../Entities/Vehicle.h"
#include "../Entities/EV.h"
#include "../Entities/PT.h"
#include "../Entities/NC.h"
#include "../Entities/FV.h"

class ArrivalEvent : public Event {
private:
    char Type;
    int XD;
    int INT_ID;
    int Lane_ID;
    int Prio;     // For EV
    bool Cargo;   // For FV

public:
    ArrivalEvent(int time, char type, int id, int xd, int inter, int lane, int p = 0, bool c = false)
        : Event(time, id), Type(type), XD(xd), INT_ID(inter), Lane_ID(lane), Prio(p), Cargo(c) {
    }

    void Execute(Organizer* pOrg) override {
        Vehicle* v = nullptr;
        // Factory Logic moved here
        switch (Type) {
        case 'E': v = new EV(ID, Time, XD, INT_ID, Lane_ID, Prio); break;
        case 'P': v = new PT(ID, Time, XD, INT_ID, Lane_ID); break;
        case 'N': v = new NC(ID, Time, XD, INT_ID, Lane_ID); break;
        case 'F': v = new FV(ID, Time, XD, INT_ID, Lane_ID, Cargo); break;
        }

        if (v) {
            // Call Organizer's helper to add to the correct Intersection/Lane
            // Assuming pOrg has a getter for Intersection
            pOrg->getIntersection()->AddVehicleToLane(v);
        }
    }
};