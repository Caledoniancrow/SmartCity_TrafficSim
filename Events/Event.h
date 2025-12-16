#pragma once
#include <iostream>
using namespace std;

// Forward declaration needed because Event uses Organizer pointer
class Organizer;

class Event {
protected:
    int Time;
    int ID; // Vehicle ID associated with this event

public:
    Event(int time, int id) : Time(time), ID(id) {}

    virtual ~Event() {}

    int getTime() const { return Time; }
    int getID() const { return ID; }

    // Pure Virtual Function: Each event must define what it does
    virtual void Execute(Organizer* pOrg) = 0;
};