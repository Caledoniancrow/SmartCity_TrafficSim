#pragma once
#include <iostream>
using namespace std;

enum LightState {RED,GREEN,YELLOW};

class TrafficLight {
private:
    LightState State;
    int Timer;       
    int GreenTime;   
    int YellowTime;  
    int RedTime;     

public:
    TrafficLight(int gTime,int yTime,int rTime):GreenTime(gTime),YellowTime(yTime),RedTime(rTime) {
        State= RED;       
        Timer= RedTime;
    }

    void Update() {
        Timer--;
        if (Timer <= 0) {
            SwitchState();
        }
    }

    void Reset() {
        State=RED;
        Timer= RedTime;
    }

    void SwitchState() {
        switch (State) {
        case RED:
            State= GREEN;
            Timer=GreenTime;
            break;
        case GREEN:
            State=YELLOW;
            Timer=YellowTime;
            break;
        case YELLOW:
            State=RED;
            Timer= RedTime;
            break;
        }
    }

    void ForceGreen() {
        State= GREEN;
        Timer= GreenTime;
    }

    bool isGreen() const { 
        return State== GREEN; 
    }
    bool isYellow() const {
        return State ==YELLOW; 
    }
    bool isRed() const {
        return State==RED; 
    }
    int getTimer() const {
        return Timer; 
    }

    void print() const {
        if (State == GREEN) {
            cout<<"[GREEN]";
        }
        else if (State== YELLOW) {
            cout<<"[YELLOW]";
        }
        else {
            cout << "[RED]";
        }
    }
};