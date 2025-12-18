#include <iostream>
#include <windows.h> // For Sleep() if on Windows, or use <unistd.h> on Mac/Linux
#include "../SmartCity_TrafficSim/Entities/Intersection.h"
#include "../SmartCity_TrafficSim/System/Organizer.h"
#include "../SmartCity_TrafficSim/System/UI.h"

using namespace std;

int main() {
    cout << "=== Smart City Traffic Simulation ===\n";

    // 1. Initialize the Core System
    // Note: MaxWait and CancelTime will be overwritten by ReadInputFile
    Intersection* inter = new Intersection(1, 5, 10);
    Organizer* org = new Organizer(inter);
    UI* ui = new UI(org);

    // 2. Load Simulation Data
    string filename;
    cout << "Enter input filename (e.g. input.txt): ";
    cin >> filename;
    ui->ReadInputFile(filename);

    // 3. Select Mode
    // 1 = Interactive, 2 = Step-by-Step, 3 = Silent
    int mode = 1;
    cout << "Select Mode (1: Interactive, 2: Step-by-Step, 3: Silent): ";
    cin >> mode;

    // 4. The Simulation Loop
    // Loop until no events left AND no cars waiting/crossing
    // For Phase 2 simple test, loop fixed amount or until empty.

    int maxTimesteps = 50; // Safety limit to prevent infinite loops during testing

    while (maxTimesteps--) {
        // A. Print State (unless Silent)
        cout << "DEBUG: Top of Loop, Time=" << org->getCurrentTime() << endl;
        if (mode != 3) {
            ui->PrintCurrentState();
        }

        // B. Advance Time
        org->Step();
       
        cout << "DEBUG: Step finished. New Time: " << org->getCurrentTime() << endl;
        // C. Wait based on mode
        if (mode == 1) {
            cout << "Press Enter to next step...";
            cin.ignore();
            if (cin.peek() == '\n') cin.ignore(); // Wait for actual Enter
        }
        else if (mode == 2) {
            Sleep(1000); // 1 Second delay (Windows)
        }

        // Break condition: If Organizer lists are empty? 
        // if (org->IsSimulationDone()) break; 
    }

    // 5. Generate Output Statistics
    ui->OutputStatsFile("Output.txt");

    // 6. Cleanup
    delete ui;
    delete org;
    delete inter;

    return 0;
}