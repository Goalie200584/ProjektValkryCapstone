#ifndef MAYBE_CRASH_H
#define MAYBE_CRASH_H
#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../../battery.h"
#include "crash_detection.h"
#include "../setup/state_setup.h"
#include <BluetoothSerial.h>
#include <iostream>
#include <iterator>

namespace potentialCrash{
    void potentialCrashState(int lastState);
}
#endif