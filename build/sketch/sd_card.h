#line 1 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/sd_card.h"
#ifndef SD_CARD_H
#define SD_CARD_H
#include <Arduino.h>

namespace SD{
    void identify_files();
    void crash_data_to_SD( // Writes crash data to SD card from memory 
        int16_t history_accel[two_second_length], int16_t history_gyro[two_second_length], uint32_t hisory_times[two_second_length],
        int16_t accel[five_second_length], int16_t gyro[five_second_length], uint32_t times[five_second_length]
    );
}

#endif