#line 1 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/battery.h"
#ifndef BATTERY_H
#define BATTERY_H
#include "config.h"
#include <Arduino.h>

namespace battery{
    void check_battery();
    void set_light(int level);
}
#endif
