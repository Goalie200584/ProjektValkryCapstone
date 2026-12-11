#ifndef SD_CARD_H
#define SD_CARD_H
#include <Arduino.h>
#include "config.h"
#include <SD.h>

//sd card does not get mounted, therefore this file does not run in current state

extern bool reading; // bool to control whether or not we read data from IMU or not - set by bluetooth - if true, log data to SD card 
extern bool writing; // bool to control whether or not we write data to sd card - set by bluetooth - if true it stops current data session and flushes arrays to sd card
extern int dataIDX; // number of samples currently in buffer waiting to be written 
extern String filename; // base filename for system in this case every file starts with "data"
extern String new_filename; // stores the full filename - example "/data2.txt"

namespace sd_card{
    void readingsSwitch(); // sets reading and writing from bluetooth command
    void writeToSD(int count); // writes count number of samples to the SD card 
    int identify_files(); // Identifies which files are already in the sd card, and points to the next number needed in the format filename+filenumber+.txt
    void crash_data_to_SD( // Writes crash data to SD card from memory if a crash occurs - this would run while in potentialCrash state, for data collection purposes - currently disabled
        int16_t history_accel[two_second_length], int16_t history_gyro[two_second_length], uint32_t history_times[two_second_length],
        int16_t accel[five_second_length], int16_t gyro[five_second_length], uint32_t times[five_second_length]
    );
}

#endif