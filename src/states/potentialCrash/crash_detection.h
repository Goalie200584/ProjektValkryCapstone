#ifndef CRASH_DETECTION_H
#define CRASH_DETECTION_H
#include <Arduino.h>
#include "../../config.h"
#include "../setup/state_setup.h"

namespace crash_detection {


    bool inside_limit(int16_t value, int low_limit, int high_limit); // Determines if a given value int16_t is within a given int range
    /*
        this function is called to analyze data from a potentialCrash and determine whether or not a crash occured
        returns -> bool: true if crash occurred, false if crash did not occur
    */
    bool detectCrash(
        int16_t history_accel[two_second_length], int16_t history_gyro[two_second_length], uint32_t hisory_times[two_second_length],
        int16_t accel[five_second_length], int16_t gyro[five_second_length], uint32_t times[five_second_length], 
        int largestAccelIDX, int crashIDX, float avg_speed
    );
}

#endif