#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "../System/Organizer.h" 

using namespace std;

class UI {
private:
    Organizer* pOrg; 
public:
    UI(Organizer* org) :pOrg(org) {}

    void ReadInputFile(string filename);
    void PrintCurrentState();
    void OutputStatsFile(string filename);
    int SelectMode();
};