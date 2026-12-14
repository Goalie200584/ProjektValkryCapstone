#ifndef STATE_H
#define STATE_H

#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../../battery.h"
#include "../potentialCrash/crash_detection.h" 
#include <BluetoothSerial.h>

namespace states{
    void startBluetooth(); // enables bluetooth capabilities on ESP
    void updateState(int currentState, int newState); // mark state to update on next main loop
    void commonSetupTasks(); // common tasks to run when setting up ride state
    void commonLoopTasks(); // common tasks to run on every loop in ride or potentialCrash state
    void buttonDecision(); // function decides which state to update to next loop, based on how long or how many times the button was pushed
    std::array<float, 3> calculateDown(int sampleSize); // function that calculates the unit vector of the acceleration on the bike blocks other activity for 2 x sampleSize milli-seconds
}
#endif