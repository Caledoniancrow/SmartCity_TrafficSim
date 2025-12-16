#pragma once
#include <iostream>
#include <string>
using namespace std;

class Vehicle {
protected:
    int ID;
    string Type;
    int AT;
    int CD;
    int WT;
    int INT;
    int LN;

public:
    Vehicle(int id, const string& type, int arrivalTime, int crossingDuration, int intersection, int lane) {
        ID = id;
        Type = type;
        AT = arrivalTime;
        CD = crossingDuration;
        INT = intersection;
        LN = lane;
        WT = 0;
    }

    virtual ~Vehicle() {}

    virtual void PrintInfo() const = 0;

    int GetID() const { return ID; }
    string getType() const { return Type; }
    int getAT() const { return AT; }
    int getXD() const { return CD; }
    int getWT() const { return WT; }

    void UpdateWaitingTime() { WT++; }

    int getINT() const { return INT; }
    int getLN() const { return LN; }
};

inline ostream& operator<<(ostream& os, const Vehicle* v) {
    if (v) {
        os << "[" << v->getType() << v->GetID() << "]"
            << "(AT:" << v->getAT() << ", WT:" << v->getWT()
            << ", XD:" << v->getXD() << ")";
    }
    else {
        os << "Null Vehicle";
    }
    return os;
}