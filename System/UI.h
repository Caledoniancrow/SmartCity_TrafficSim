#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "../System/Organizer.h" // Needs to talk to Organizer

using namespace std;

class UI {
private:
    Organizer* pOrg; // Pointer to the brain

public:
    UI(Organizer* org) : pOrg(org) {}

    // Phase 1: Input Loading
    void ReadInputFile(string filename);

    // Phase 2: Display Logic
    void PrintCurrentState();

    // Phase 3: Output File
    void OutputStatsFile(string filename);

    // Helper to ask user for mode
    int SelectMode();
};