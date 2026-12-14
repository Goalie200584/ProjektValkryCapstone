#ifndef SLEEPS_H
#define SLEEPS_H
#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../../battery.h"
#include "../potentialCrash/crash_detection.h" 
#include "../setup/state_setup.h"
#include <BluetoothSerial.h>

namespace sleeps{
    void sleepState(); // state that puts esp into deepsleep, also the default state
}
#endif