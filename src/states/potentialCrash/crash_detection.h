#ifndef CRASH_DETECTION_H
#define CRASH_DETECTION_H
#include <Arduino.h>
#include "../../config.h"
#include "../setup/state_setup.h"

namespace crash_detection {


    bool inside_limit(int16_t value, int low_limit, int high_limit); // Determines if a given value int16_t is within a given int range
    /*
        this function is called to analyze data from a potentialCrash and determine whether or not a crash occurred
        returns -> bool: true if crash occurred, false if crash did not occur

        Impact spike must last between 10 and 50 ms (contract spec) 
        if not, decide no crash
        if bike is upright, or speed forward 2 mph or more, decides no crash
        else if the bike was not still for 1 second continuously and was not still for a total of 2 secs or more decides no crash
        everything else is a crash

    */
    bool detectCrash(
        int16_t history_accel[two_second_length], int16_t history_gyro[two_second_length], uint32_t history_times[two_second_length],
        int16_t accel[five_second_length], int16_t gyro[five_second_length], uint32_t times[five_second_length], 
        int largestAccelIDX, int crashIDX, float avg_speed
    );
}

#endif