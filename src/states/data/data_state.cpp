#include "data_state.h"
namespace data{
    void dataState(int lastState){ // runs on a loop if state = 1
        if (lastState != 1){ // if state changed
            while(digitalRead(cancelPin) == 0){
                delay(10);
            }
            Serial.println("Entered Into Data State");
            states::updateState(state, state);
            if (!SD.begin(CS_PIN)) {
                Serial.println("Card mount failed"); 
                isSDCard = false;
                states::updateState(1, 0);
                return;
            }
            else{
                Serial.println("SD Card Mounted");
                isSDCard = true;
                config::initializeSD(isSDCard);
            }
            if (lastState == 0){
                states::startBluetooth();
                states::commonSetupTasks();  
            }
        }
        
        if (digitalRead(cancelPin) == 0){
            states::updateState(1, 0);
            return;
        }

        sd_card::readingsSwitch();
        states::commonLoopTasks();

        if (reading){
            crash_accelerometer[dataIDX] = current_accelerometer;
            crash_gyroscope[dataIDX] = current_gyroscope;
            crash_times[dataIDX] = avg_time;
            dataIDX++;

            if (dataIDX >= five_second_length){ // buffer full, flush it
                sd_card::writeToSD(dataIDX);
                dataIDX = 0;
                SerialBT.println("Writing to SD Card");
            }
        }
        else if (writing){ // "stop" was received, flush whatever is left
            sd_card::writeToSD(dataIDX);
            dataIDX = 0;
            writing = false;
            SerialBT.println("Writing to SD Card Finished");
        }

        idx++;

        if (idx >= 50){
            idx = 0;
        }
        
    }
}