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

    // 2. Read Rerouting Map (Adjacency List) - Logic for Smart Rerouting Setup
    // Assuming format: Number of Roads, then "From To" pairs.
    // If input file doesn't have this count, logic might need adjustment.

    // Attempt to read Map Data or Parameters.
    // Let's assume the next two valid integers are MaxWait and CancelTime if map is missing/empty.
    // However, to support Smart Rerouting, we SHOULD parse the map if provided.
    // Assuming standard Phase 2 format where map data might exist:

    int maxWait, cancelTime;

    // Check if next input is map data (Road count) or params.
    // For robust reading, we assume strict order: NumIntersections -> Map -> Params -> Events.
    // If your input.txt skips Map, this logic needs to be commented out.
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

    pOrg->setSimulationParams(maxWait, cancelTime);

    int numEvents;
    inputFile >> numEvents;
    cout << "[INFO] Loading " << numEvents << " events..." << endl;

    char type; // Event identifier (A, X, P, B) is always a single char in file
    for (int i = 0; i < numEvents; ++i) {
        inputFile >> type;

        if (type == 'A') {
            // CRITICAL: Read Vehicle Type as STRING to match Vehicle.h constructor
            string vType;
            int time, id, xd, inter, lane, prio = 0;
            bool cargo = false;

            inputFile >> vType >> time >> id >> xd >> inter >> lane;

            // Check specific types for extra parameters
            if (vType == "E") {
                inputFile >> prio;
            }
            // if (vType == "F") inputFile >> cargo; // Uncomment if input has cargo flag

            // Create ArrivalEvent
            pOrg->AddEvent(new ArrivalEvent(time, vType, id, xd, inter, lane, prio, cargo));
        }
        else if (type == 'X') {
            int time, id;
            inputFile >> time >> id;
            // Use 0,0 placeholders for Intersection/Lane as typical cancel inputs only give Time/ID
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
    if (pOrg->getIntersection())
        pOrg->getIntersection()->PrintStatus();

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

    outFile << "Simulation Statistics Report" << endl;
    outFile << "----------------------------" << endl;

    Queue<Vehicle*>* finishedQ = pOrg->getFinishedList()->getList();
    Queue<Vehicle*>* cancelledQ = pOrg->getCancelledList()->getList();

    int totalFinished = 0, totalCancelled = 0;
    long long sumWait = 0;

    // Per-Type Counters
    int cnt[4] = { 0 }; // 0:EV, 1:PT, 2:NC, 3:FV
    long long wait[4] = { 0 };

    Vehicle* v = nullptr;
    while (finishedQ->dequeue(v)) {
        if (!v) continue;

        totalFinished++;
        sumWait += v->getWT();

        // Note: Rerouted vehicles appear here as finished.
        // If Vehicle had a 'wasRerouted' flag, we could count it separately.

        string t = v->getType();
        if (t == "EV") { cnt[0]++; wait[0] += v->getWT(); }
        else if (t == "PT") { cnt[1]++; wait[1] += v->getWT(); }
        else if (t == "NC") { cnt[2]++; wait[2] += v->getWT(); }
        else if (t == "FV") { cnt[3]++; wait[3] += v->getWT(); }

        delete v; // Clean up memory
    }

    while (cancelledQ->dequeue(v)) {
        totalCancelled++;
        delete v;
    }

    double avgWait = (totalFinished > 0) ? (double)sumWait / totalFinished : 0.0;

    outFile << "Total Finished Vehicles: " << totalFinished << endl;
    outFile << "Total Cancelled Vehicles: " << totalCancelled << endl;
    outFile << "Average Wait Time: " << avgWait << " ticks" << endl;
    outFile << endl;

    outFile << "Details by Vehicle Type (Finished):" << endl;
    outFile << "  EV: Count=" << cnt[0] << ", Avg Wait=" << (cnt[0] ? (double)wait[0] / cnt[0] : 0) << endl;
    outFile << "  PT: Count=" << cnt[1] << ", Avg Wait=" << (cnt[1] ? (double)wait[1] / cnt[1] : 0) << endl;
    outFile << "  NC: Count=" << cnt[2] << ", Avg Wait=" << (cnt[2] ? (double)wait[2] / cnt[2] : 0) << endl;
    outFile << "  FV: Count=" << cnt[3] << ", Avg Wait=" << (cnt[3] ? (double)wait[3] / cnt[3] : 0) << endl;

    outFile << "\nEnd of Report." << endl;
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