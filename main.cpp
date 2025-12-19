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
 
    Organizer* org = new Organizer();
    UI* ui = new UI(org);

    // 2. Load Simulation Data
    string filename;
    while (true) {
        cout << "Enter input filename (Press Enter for default: Input.txt): ";

        // Use getline to allow empty input (Enter key)
        // If the program skips this input, uncomment the line below:
        // if (cin.peek() == '\n') cin.ignore(); 
        getline(cin, filename);

        // Handle Default
        if (filename.empty()) {
            filename = "Input.txt";
        }

        // Check if file exists
        ifstream f(filename);
        if (f.good()) {
            f.close();
            break; // Found it! Break the loop
        }
        else {
            cout << "[ERROR] File '" << filename << "' not found. Please try again." << endl;
        }
    }

    // Pass the VALID filename to the UI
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
            cout << "Press Enter to advance...";
            // This trick handles the buffer issues often found in C++ loops
            if (cin.peek() == '\n') cin.ignore();
            cin.get();
        }
        else if (mode == 2) {
            Sleep(1000); // 1 Second delay (Windows)
        }

        // Break condition: If Organizer lists are empty? 
         if (org->isSimulationDone())    break; 
    }

    // 5. Generate Output Statistics
    string outFilename;
    cout << "Enter output filename (default: Output.txt): ";
    cin.ignore(); // clear buffer
    getline(cin, outFilename);
    if (outFilename.empty()) outFilename = "Output.txt";

    ui->OutputStatsFile(outFilename);

    // 6. Cleanup
    delete ui;
    delete org;

    return 0;
}