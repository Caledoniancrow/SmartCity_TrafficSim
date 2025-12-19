#pragma once
#include <iostream>
using namespace std;

enum LightState { RED, GREEN, YELLOW };

class TrafficLight {
private:
    LightState State;
    int Timer;       // Current countdown
    int GreenTime;   // Configurable
    int YellowTime;  // Fixed usually (e.g., 2s)
    int RedTime;     // Configurable

public:
    TrafficLight(int gTime, int yTime, int rTime)
        : GreenTime(gTime), YellowTime(yTime), RedTime(rTime) {
        State = RED;       // Start Red
        Timer = RedTime;
    }

    // Called every timestep by Intersection
    void Update() {
        Timer--;
        if (Timer <= 0) {
            SwitchState();
        }
    }

    void Reset() {
        State = RED;
        Timer = RedTime;
    }

    void SwitchState() {
        switch (State) {
        case RED:
            State = GREEN;
            Timer = GreenTime;
            break;
        case GREEN:
            State = YELLOW;
            Timer = YellowTime;
            break;
        case YELLOW:
            State = RED;
            Timer = RedTime;
            break;
        }
    }

    // Force Green (e.g., for Emergency Vehicles)
    void ForceGreen() {
        State = GREEN;
        Timer = GreenTime;
    }

    // Getters
    bool isGreen() const { return State == GREEN; }
    bool isYellow() const { return State == YELLOW; }
    bool isRed() const { return State == RED; }
    int getTimer() const { return Timer; }

    // Debug Print
    void print() const {
        if (State == GREEN) cout << "[GREEN]";
        else if (State == YELLOW) cout << "[YELLOW]";
        else cout << "[RED]";
    }
};