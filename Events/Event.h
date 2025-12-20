#pragma once
#include <iostream>
using namespace std;

class Organizer;

class Event {
protected:
    int Time;
    int ID;
public:
    Event(int time,int id):Time(time),ID(id) {}

    virtual ~Event() {}

    int getTime() const {
        return Time;
    }
    int getID() const { 
        return ID;
    }

    virtual void Execute(Organizer* pOrg)= 0;

    virtual int getSubPriority() const { 
        return 0;
    }
};