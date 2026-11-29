#line 1 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/state_setup.h"
#ifndef STATE_H
#define STATE_H
#include <Arduino.h>
#include "config.h"
#include <BluetoothSerial.h>

namespace states{
    void sleepState();
    void dataState(bool changeState);
    void rideState(bool changeState);
    void potentialCrashState(bool changeState);
}
#endif