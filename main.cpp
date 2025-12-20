#include <iostream>
#include <windows.h> 
#include "../SmartCity_TrafficSim/Entities/Intersection.h"
#include "../SmartCity_TrafficSim/System/Organizer.h"
#include "../SmartCity_TrafficSim/System/UI.h"

using namespace std;

int main() {
    cout << "=== Smart City Traffic Simulation ===\n";
 
    Organizer* org = new Organizer();
    UI* ui = new UI(org);

    string filename;
    while (true) {
        cout << "Enter input filename (Press Enter for default: Input.txt): ";

        getline(cin, filename);
        if (filename.empty()) {
            filename="Input.txt";
        }

        ifstream f(filename);
        if (f.good()) {
            f.close();
            break; 
        }
        else {
            cout<<"[ERROR] File"<<filename<< "'not found.Please try again."<< endl;
        }
    }

    ui->ReadInputFile(filename);

    int mode = 1;
    cout << "Select Mode (1: Interactive, 2: Step-by-Step, 3: Silent): ";
    cin >> mode;


    int maxTimesteps = 50; 

    while (maxTimesteps--) {
        if (mode != 3) {
            ui->PrintCurrentState();
        }

        org->Step();
       
        if (mode == 1) {
            cout <<"Press Enter to advance..";
            if (cin.peek() == '\n') cin.ignore();
            cin.get();
        }
        else if (mode == 2) {
            Sleep(1000); 
        }

        if (org->isSimulationDone()) {
            break;
        }
    }

    string outFilename;
    cout <<"Enter output filename (default: Output.txt):";
    cin.ignore(); 
    getline(cin, outFilename);
    if (outFilename.empty()) outFilename= "Output.txt";

    ui->OutputStatsFile(outFilename);

    delete ui;
    delete org;

    return 0;
}