#include "UI.h"
#include <fstream>
#include <iostream>
#include <string> 

#include "../Events/ArrivalEvent.h"
#include "../Events/CancelEvent.h"
#include "../Events/PromoteEvent.h"
#include "../Events/TrafficEvent.h"

using namespace std;
void UI::ReadInputFile(string filename) {
    ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        cout << "[ERROR] Cannot open input file: " << filename << endl;
        return;
    }

    // 1. Read Number of Intersections
    int numIntersections;
    if (!(inputFile >> numIntersections)) return;

    if (numIntersections <= 0) numIntersections = 1;

    pOrg->InitializeIntersections(numIntersections, 5, 10);


    for (int i = 0; i < numIntersections; ++i) {
        int id, maxW, cancelT;
        if (inputFile >> id >> maxW >> cancelT) {

            pOrg->UpdateIntersectionParams(id, maxW, cancelT);
        }
    }

    int numRoads;
    if (inputFile >> numRoads) {
        for (int i = 0; i < numRoads; ++i) {
            int from, to;
            inputFile >> from >> to;
            if (pOrg->getCityMap()) {
                pOrg->getCityMap()->AddRoad(from, to);
            }
        }
    }

    int numEvents;
    inputFile >> numEvents;
    cout <<"[INFO] Loading"<<numEvents<<"events..."<<endl;

    char type; 
    for (int i= 0;i < numEvents;++i) {
        inputFile>>type;

        if (type=='A') {
            string vType;
            int time,id,xd,inter,lane,prio= 0;
            bool cargo= false;

            inputFile >> vType >> time >> id >> inter >> lane >> xd;

            if (vType=="E") {
                inputFile>>prio;
            }


            bool valid= true;

            if (time < 0) {
                cout<<"[ERROR] Negative time("<<time<<") for Vehicle"<<id<<"Skipping"<<endl;
                valid= false;
            }

            if (lane < 1 || lane > 5) {
                cout<<"[ERROR] Invalid Lane ID ("<<lane<<")for Vehicle"<<id<<".Skipping."<<endl;
                valid= false;
            }

            if (!valid) {
                continue;
            }


            pOrg->AddEvent(new ArrivalEvent(time,vType,id,xd,inter,lane,prio,cargo));
        }
        else if (type== 'X') {
            int time,id;
            inputFile>>time>>id;
            pOrg->AddEvent(new CancelEvent(time,id,0,0));
        }
        else if (type== 'P') {
            int time,id;
            inputFile >>time>>id;
            pOrg->AddEvent(new PromoteEvent(time,id));
        }
        else if (type == 'B') {
            int time, id,lane, duration;
            inputFile>> time >>id >>lane >> duration;
            pOrg->AddEvent(new TrafficEvent(time, 'B',id, lane,duration));
        }
    }

    inputFile.close();
    cout<<"[SUCCESS] Simulation Data Loaded."<<endl;
}

void UI::PrintCurrentState() {
    cout<<"===== TIMESTEP"<<pOrg->getCurrentTime()<<"====="<<endl;

    if (pOrg->getBlockedIntersections()) {
        pOrg->getBlockedIntersections()->print();
    }

    int count = pOrg->getNumIntersections();
    for (int i = 1;i <= count;++i) {
        Intersection* inter= pOrg->getIntersection(i);
        if (inter) {
            inter->PrintStatus();
        }
    }

    if (pOrg->getActiveList())
        pOrg->getActiveList()->print();

    cout<<"====================================="<<endl;
}

void UI::OutputStatsFile(string filename) {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "Error creating output file: " << filename << endl;
        return;
    }


    outFile << "CT\tID\tAT\tWT\tXD\tTYPE\tINT\tLN" << endl;

    Queue<Vehicle*>* finishedQ = pOrg->getFinishedList()->getList();
    Queue<Vehicle*>* cancelledQ = pOrg->getCancelledList()->getList();

    int totalFinished = 0, totalCancelled = 0, totalBroken = 0;
    long long sumWait = 0;
    int cnt[4] = { 0 }; 
    long long wait[4] = { 0 };
    int maxWT = -1, maxWT_ID = -1;

    Vehicle* v = nullptr;

  
    while (finishedQ->dequeue(v)) {
        if (!v) continue;

        outFile << v->getCT() << "\t"
            << v->GetID() << "\t"
            << v->getAT() << "\t"
            << v->getWT() << "\t"
            << v->getXD() << "\t"
            << v->getType() << "\t"
            << v->getINT() << "\t"
            << v->getLN();


        outFile << endl;

        totalFinished++;
        sumWait += v->getWT();

        if (v->getWT() > maxWT) {
            maxWT = v->getWT();
            maxWT_ID = v->GetID();
        }

        string t = v->getType();
        if (t == "EV") { cnt[0]++; wait[0] += v->getWT(); }
        else if (t == "PT") { cnt[1]++; wait[1] += v->getWT(); }
        else if (t == "NC") { cnt[2]++; wait[2] += v->getWT(); }
        else if (t == "FV") { cnt[3]++; wait[3] += v->getWT(); }

        delete v;
    }

    while (cancelledQ->dequeue(v)) {
        outFile << "--\t"
            << v->GetID() << "\t"
            << v->getAT() << "\t"
            << v->getWT() << "\t"
            << v->getXD() << "\t"
            << v->getType() << "\t"
            << v->getINT() << "\t"
            << v->getLN() << "\tCANCELED" << endl;

        if (v->getWT() > maxWT) {
            maxWT = v->getWT();
            maxWT_ID = v->GetID();
        }

        totalCancelled++;
        delete v;
    }

    double avgWait = (totalFinished > 0) ? (double)sumWait / totalFinished : 0.0;

    outFile << "\nSimulation Statistics Report" << endl;
    outFile << "----------------------------" << endl;
    outFile << "Total Finished: " << totalFinished << endl;
    outFile << "Total Cancelled: " << totalCancelled << endl;
    outFile << "Total Broken: " << totalBroken << endl;
    outFile << "Avg Wait Time: " << avgWait << endl;

    if (maxWT_ID != -1) outFile << "Most Delayed Vehicle: ID " << maxWT_ID << " (Wait Time: " << maxWT << ")" << endl;
    else outFile << "Most Delayed Vehicle: None" << endl;

    outFile << "\nDetails (Finished):" << endl;
    outFile << "  EV: Count=" << cnt[0] << ", Avg Wait=" << (cnt[0] ? (double)wait[0] / cnt[0] : 0) << endl;
    outFile << "  PT: Count=" << cnt[1] << ", Avg Wait=" << (cnt[1] ? (double)wait[1] / cnt[1] : 0) << endl;
    outFile << "  NC: Count=" << cnt[2] << ", Avg Wait=" << (cnt[2] ? (double)wait[2] / cnt[2] : 0) << endl;
    outFile << "  FV: Count=" << cnt[3] << ", Avg Wait=" << (cnt[3] ? (double)wait[3] / cnt[3] : 0) << endl;

    outFile.close();
    cout << "Statistics saved to " << filename << endl;
}

int UI::SelectMode() {
    int mode;
    cout <<"Select Simulation Mode:"<<endl;
    cout <<"[1] Interactive"<<endl;
    cout <<"[2] Step-by-Step"<< endl;
    cout << "[3] Silent" <<endl;
    cout <<"Choice:";
    cin >> mode;
    if (mode < 1 || mode > 3) mode= 1;
    return mode;
}