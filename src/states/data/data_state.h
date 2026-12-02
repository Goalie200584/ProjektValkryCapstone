#ifndef DATA_H
#define DATA_H
#include <Arduino.h>
#include "../../config.h"
#include "../../sd_card.h"
#include "../../battery.h"
#include "../potentialCrash/crash_detection.h" 
#include "../setup/state_setup.h"
#include <BluetoothSerial.h>
#include <iostream>
#include <iterator>
namespace data{
    void dataState(int lastState);
}
#endif