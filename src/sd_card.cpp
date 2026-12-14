#include "sd_card.h"


bool reading = false;
bool writing = false;
int dataIDX = 0;
String filename = "data";
String new_filename;

namespace sd_card{ 
    int file_number = 0; // default num for first file

    void readingsSwitch(){
        return;
    }

    void writeToSD(int count){
        return;
    }

    int identify_files(){
        return 0;
    }

    void crash_data_to_SD(
        int16_t history_accel[two_second_length], int16_t history_gyro[two_second_length], uint32_t hisory_times[two_second_length],
        int16_t accel[five_second_length], int16_t gyro[five_second_length], uint32_t times[five_second_length]
    ){
        return;
    }
   

}