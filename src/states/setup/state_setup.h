#ifndef STATE_H
#define STATE_H
#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../../battery.h"
#include "../../crash.h"
#include <BluetoothSerial.h>
#include <iostream>
#include <iterator>

namespace states{
    void startBluetooth();
    void commonSetupTasks();
    void commonLoopTasks();
}
#endif