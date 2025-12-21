#pragma once
#include "Event.h"
#include "../System/Organizer.h"

class TrafficEvent: public Event {
private:
    char Type; 
    int Lane_ID;
    int Duration;

public:
    TrafficEvent(int time,char type,int id, int lane,int duration): Event(time,id),Type(type),Lane_ID(lane),Duration(duration) {}

    int getSubPriority() const override { 
        return 2;
    }

    void Execute(Organizer* pOrg) {
   
    Intersection* inter = pOrg->getIntersection(ID);
    
    if (inter) {
       
        inter->SetLaneBlockage(Lane_ID,true, Duration);
        
        cout << "[EVENT] Blocking Lane " << Lane_ID << " at Int " << ID << " for " << Duration << " ticks." << endl;
    }
}
};