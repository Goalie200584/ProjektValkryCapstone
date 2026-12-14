#ifndef MAYBE_CRASH_H
#define MAYBE_CRASH_H
#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../../battery.h"
#include "crash_detection.h"
#include "../setup/state_setup.h"
#include <BluetoothSerial.h>

namespace potentialCrash{
    /*
        State after ride, where previous acceleration level was above the threshold limit
        Collects 5 secs of acceleration and gyro data after the accel threshold
        Then send this data to detectCrash() function to decide if a crash occurred or not
    */
    void potentialCrashState(int lastState); 
}
#endif