#ifndef STATE_H
#define STATE_H
#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../../battery.h"
#include "../potentialCrash/crash_detection.h" 
#include <BluetoothSerial.h>
#include <iostream>
#include <iterator>

namespace states{
    void startBluetooth();
    void updateState(int currentState, int newState);
    void commonSetupTasks();
    void commonLoopTasks();
    void buttonDecision();
    void calculateDown();
}
#endif