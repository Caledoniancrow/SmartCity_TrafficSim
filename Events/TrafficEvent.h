#pragma once
#include "Event.h"
#include "../System/Organizer.h"

class TrafficEvent : public Event {
private:
    char Type; // 'B' for Blockage/Accident
    int Lane_ID;
    int Duration;

public:
    TrafficEvent(int time, char type, int id, int lane, int duration)
        : Event(time, id), Type(type), Lane_ID(lane), Duration(duration) {
    }

    int getSubPriority() const override { return 2; }

    void Execute(Organizer* pOrg) override {
        cout << "Executing Traffic Event (Blockage) on Lane " << Lane_ID << " for " << Duration << " ticks." << endl;
        // Logic: pOrg->getIntersection()->BlockLane(Lane_ID);
    }
};