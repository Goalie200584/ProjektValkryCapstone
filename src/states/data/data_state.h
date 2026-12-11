#ifndef DATA_H
#define DATA_H
#include <Arduino.h> 
#include "../setup/state_setup.h"

namespace data{
    void dataState(int lastState); // Runs state data
    // deliberately disabled, as sd_card & app logging have not yet been configured
}
#endif