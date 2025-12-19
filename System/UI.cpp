#include "UI.h"
#include <fstream>
#include <iostream>
#include <string> 

// Adjust paths based on your folder structure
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

    int numIntersections;
    if (!(inputFile >> numIntersections)) {
        cout << "[ERROR] Failed to read number of intersections." << endl;
        return;
    }

    if (numIntersections <= 0) {
        cout << "[WARNING] Invalid intersection count (" << numIntersections << "). Assuming 1." << endl;
        numIntersections = 1;
    }

    // 2. Read Rerouting Map (Adjacency List)
    // Checks if next input is map data (Road count) or params.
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

    int maxWait, cancelTime;
    if (!(inputFile >> maxWait >> cancelTime)) {
        cout << "[ERROR] Failed to read MaxWait/CancelTime." << endl;
        return;
    }

    if (maxWait <= 0) {
        cout << "[WARNING] Invalid MaxWait (" << maxWait << "). Setting to default 5." << endl;
        maxWait = 5;
    }
    if (cancelTime <= 0) {
        cout << "[WARNING] Invalid CancelTime (" << cancelTime << "). Setting to default 10." << endl;
        cancelTime = 10;
    }

    pOrg->InitializeIntersections(numIntersections, maxWait, cancelTime);

    int numEvents;
    inputFile >> numEvents;
    cout << "[INFO] Loading " << numEvents << " events..." << endl;

    char type; // Event identifier (A, X, P, B)
    for (int i = 0; i < numEvents; ++i) {
        inputFile >> type;

        if (type == 'A') {
            string vType;
            int time, id, xd, inter, lane, prio = 0;
            bool cargo = false;

            // Read the core data
            inputFile >> vType >> time >> id >> xd >> inter >> lane;

            // Check specific types for extra parameters
            if (vType == "E") {
                inputFile >> prio;
            }
            // If your file format has cargo for F, uncomment below:
            // if (vType == "F") inputFile >> cargo; 

            // --- [PART 2] INPUT VALIDATION START ---

            bool valid = true;

            // 1. Check Negative Time
            if (time < 0) {
                cout << "[ERROR] Negative time (" << time << ") for Vehicle " << id << ". Skipping." << endl;
                valid = false;
            }

            // 2. Check Invalid Lane (Must be 1-5)
            if (lane < 1 || lane > 5) {
                cout << "[ERROR] Invalid Lane ID (" << lane << ") for Vehicle " << id << ". Skipping." << endl;
                valid = false;
            }

            // If invalid, skip adding this event
            if (!valid) continue;

            // --- [PART 2] INPUT VALIDATION END ---

            // If valid, create the event
            pOrg->AddEvent(new ArrivalEvent(time, vType, id, xd, inter, lane, prio, cargo));
        }
        else if (type == 'X') {
            int time, id;
            inputFile >> time >> id;
            // Use 0,0 placeholders for Intersection/Lane 
            pOrg->AddEvent(new CancelEvent(time, id, 0, 0));
        }
        else if (type == 'P') {
            int time, id;
            inputFile >> time >> id;
            pOrg->AddEvent(new PromoteEvent(time, id));
        }
        else if (type == 'B') {
            int time, id, lane, duration;
            inputFile >> time >> id >> lane >> duration;
            pOrg->AddEvent(new TrafficEvent(time, 'B', id, lane, duration));
        }
    }

    inputFile.close();
    cout << "[SUCCESS] Simulation Data Loaded." << endl;
}

void UI::PrintCurrentState() {
    cout << "===== TIMESTEP " << pOrg->getCurrentTime() << " =====" << endl;

    // 1. Show Global Blocks (Supports Smart Rerouting Visibility)
    if (pOrg->getBlockedIntersections())
        pOrg->getBlockedIntersections()->print();

    // 2. Show Intersection Status
    int count = pOrg->getNumIntersections();
    for (int i = 1; i <= count; ++i) {
        Intersection* inter = pOrg->getIntersection(i);
        if (inter) inter->PrintStatus();
    }

    // 3. Show Active Crossing
    if (pOrg->getActiveList())
        pOrg->getActiveList()->print();

    cout << "=======================================" << endl;
}

void UI::OutputStatsFile(string filename) {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "Error creating output file: " << filename << endl;
        return;
    }

    // --- SECTION 1: Vehicle List (Required by Rubric) ---
    outFile << "CT\tID\tAT\tWT\tXD\tTYPE\tINT\tLN" << endl;

    Queue<Vehicle*>* finishedQ = pOrg->getFinishedList()->getList();
    Queue<Vehicle*>* cancelledQ = pOrg->getCancelledList()->getList();

    int totalFinished = 0, totalCancelled = 0 ,     totalBroken = 0;;
    long long sumWait = 0;

    // Per-Type Counters
    int cnt[4] = { 0 }; // 0:EV, 1:PT, 2:NC, 3:FV
    long long wait[4] = { 0 };

    // BONUS STAT: Track Max Wait Time
    int maxWT = -1;
    int maxWT_ID = -1;

    Vehicle* v = nullptr;

    // Process Finished Vehicles
    while (finishedQ->dequeue(v)) {
        if (!v) continue;

        // Print Line: CT ID AT WT XD TYPE INT LN
        outFile << v->getCT() << "\t"
            << v->GetID() << "\t"
            << v->getAT() << "\t"
            << v->getWT() << "\t"
            << v->getXD() << "\t"
            << v->getType() << "\t"
            << v->getINT() << "\t"
            << v->getLN() << "\tBROKEN" << endl;;

        totalFinished++;
        sumWait += v->getWT();

        // Logic for Bonus Stat (Most Delayed)
        if (v->getWT() > maxWT) {
            maxWT = v->getWT();
            maxWT_ID = v->GetID();
        }

        // Logic for Averages
        string t = v->getType();
        if (t == "EV") { cnt[0]++; wait[0] += v->getWT(); }
        else if (t == "PT") { cnt[1]++; wait[1] += v->getWT(); }
        else if (t == "NC") { cnt[2]++; wait[2] += v->getWT(); }
        else if (t == "FV") { cnt[3]++; wait[3] += v->getWT(); }

        delete v; // Cleanup
    }

    // Process Cancelled Vehicles
    while (cancelledQ->dequeue(v)) {
        outFile << "--\t"
            << v->GetID() << "\t"
            << v->getAT() << "\t"
            << v->getWT() << "\t"
            << v->getXD() << "\t"
            << v->getType() << "\t"
            << v->getINT() << "\t"
            << v->getLN() << "\tCANCELED" << endl;

        // NEW: Check if this cancelled car had the max wait!
        if (v->getWT() > maxWT) {
            maxWT = v->getWT();
            maxWT_ID = v->GetID();
        }
		totalBroken++;
        totalCancelled++;
        delete v;
    }

    // --- SECTION 2: Statistics Summary ---
    double avgWait = (totalFinished > 0) ? (double)sumWait / totalFinished : 0.0;

    outFile << "\nSimulation Statistics Report" << endl;
    outFile << "----------------------------" << endl;
    outFile << "Total Finished: " << totalFinished << endl;
    outFile << "Total Cancelled: " << totalCancelled << endl;
    outFile << "Total Broken: " << totalBroken << endl;
    outFile << "Avg Wait Time: " << avgWait << endl;

    // Print Bonus Stat
    if (maxWT_ID != -1) {
        outFile << "Most Delayed Vehicle: ID " << maxWT_ID << " (Wait Time: " << maxWT << ")" << endl;
    }
    else {
        outFile << "Most Delayed Vehicle: None" << endl;
    }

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
    cout << "Select Simulation Mode:" << endl;
    cout << "[1] Interactive" << endl;
    cout << "[2] Step-by-Step" << endl;
    cout << "[3] Silent" << endl;
    cout << "Choice: ";
    cin >> mode;
    if (mode < 1 || mode > 3) mode = 1;
    return mode;
}