#ifndef CRASH_H
#define CRASH_H
#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../setup/state_setup.h"
#include <BluetoothSerial.h>
namespace crash{
    void crashState(int lastState); // crash alert state; sends notification to app that a crash has occured, allows the user for a 2 second window
                                    // to cancel the crash notification to phone
}
#endif