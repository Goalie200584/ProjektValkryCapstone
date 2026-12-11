#ifndef BATTERY_H
#define BATTERY_H
#include "config.h"
#include <Arduino.h>

namespace battery{
    void check_battery(); // Checks battery voltage level in mV - sets int battery_level to 0-3: 3 is high battery; 0 is critically low and sets CRITICAL_SHUTDOWN = 1
    void set_light(int level); // sets battery indicator lights - 3 shows green, 2 shows orange, 1 shows red, 0, turns all lights off
}
#endif
