#ifndef RIDE_H
#define RIDE_H
#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../../battery.h"
#include "../potentialCrash/crash_detection.h" 
#include "../setup/state_setup.h"
#include "../../simulation/simulate_crash.h"
#include <BluetoothSerial.h>
#include <iostream>
#include <iterator>
namespace ride{
    void rideState(int lastState, bool simulate);
}
#endif