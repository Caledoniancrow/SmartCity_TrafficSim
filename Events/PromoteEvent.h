#pragma once
#include "Event.h"
#include "../System/Organizer.h"

class PromoteEvent : public Event {
public:
    PromoteEvent(int time, int vehicleID) : Event(time, vehicleID) {}
    
    int getSubPriority() const override { return 3; }

    void Execute(Organizer* pOrg) override {
        cout << "Executing Promotion for Vehicle " << ID << endl;
        // Logic: pOrg->getIntersection()->PromoteVehicle(ID);
    }
};