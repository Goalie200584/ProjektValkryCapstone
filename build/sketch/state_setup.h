#line 1 "/home/linuxhacker/Desktop/ProjektValkryCapstone/arduinoIDECapstone/state_setup.h"
#ifndef STATE_H
#define STATE_H
#include <Arduino.h>
#include "config.h"
#include "sd_card.h"
#include "battery.h"
#include "crash.h"
#include <BluetoothSerial.h>
#include <iostream>
#include <iterator>

namespace states{
    void startBluetooth();
    void sleepState();
    void dataState(int lastState);
    void rideState(int lastState);
    void potentialCrashState(int lastState);
}
#endif