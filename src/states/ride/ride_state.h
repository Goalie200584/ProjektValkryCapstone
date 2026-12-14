#ifndef RIDE_H
#define RIDE_H
#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../../battery.h"
#include "../potentialCrash/crash_detection.h" 
#include "../setup/state_setup.h"
#include <BluetoothSerial.h>
namespace ride{
    /*
        State that the board is in during a ride
        detects acceleration above threshold and sends the device off to potentialCrashState()
    */
    void rideState(int lastState); // state the device is in, while the user is actively on a trail hence, "ride" state
}
#endif