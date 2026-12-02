#ifndef CRASH_H
#define CRASH_H
#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../../battery.h"
#include "../potentialCrash/crash_detection.h"
#include "../setup/state_setup.h"
#include <BluetoothSerial.h>
#include <iostream>
#include <iterator>
namespace crash{
    void crashState(int lastState);
}
#endif