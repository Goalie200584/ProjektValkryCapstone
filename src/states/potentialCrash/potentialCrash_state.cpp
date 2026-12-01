#include "potentialCrash_state.h"
static uint32_t ledTime;

namespace potentialCrash{
    void potentialCrashState(int lastState){
        if (lastState != 3){
            Serial.println("Entered Into potentialCrash State");
            config::updateState(state, state);
            digitalWrite(rideLED, !digitalRead(rideLED));
            ledTime = millis();
        }

        if (ledTime != 0 && millis() - ledTime >= 500){
            digitalWrite(rideLED, !digitalRead(rideLED));
            ledTime = 0;
        }

        states::commonLoopTasks();
        if (current_accelerometer > accel_limit && canCrash){
            Serial.println(current_accelerometer);
            Serial.println("We have exceeded the accel limit my friend");
            if (largestAccel < current_accelerometer){
                largestAccel = current_accelerometer;
                largestAccelTime = avg_time;
                largestAccel_idx = crashIDX;
            }
        }
        else if (current_accelerometer < accel_limit && canCrash){
            canCrash = false;
        }

        if (avg_time - (largestAccelTime) < 5000000){
            if (!(crashIDX > five_second_length - 1)){
                crash_accelerometer[crashIDX] = config::standardize_xyz(accelerometer); // Standardizes acceleration to one vector
                crash_gyroscope[crashIDX] = config::standardize_xyz(gyroscope)/1000; // Standardizes gyro to one vector
                crash_times[crashIDX] = avg_time;
                crashIDX++;
            }
        }    
        /*DECISION PART OF THE CRASH TEST
            This if statement is after the 5 seconds of a potential crash
            this is where we analyze data from it, and determine if it is a crash or not 
        */


        /*
            - Needs to identify which axis is down BEFORE the crash happens so that we can distinguish between somehow who simply 
            stopped on a trail, vs someone who crashed then the bike stopped 
            - Needs to measure the amount of acceleration AFTER the potentialCrash happens; if there is one or two large but less 
            than the original value spikes then it s most likely a crash
            - Needs to combine the detection from the one or two accelerations with gyro data, if a crash, the gyro will often be 
            large and quick twists from the bike 
        */

        else if (avg_time - (largestAccelTime) >= 5000000){ //If 5 second window after crash is over
            // config::crash_data_to_SD(history_accelerometer, history_gyroscope, history_times, crash_accelerometer, crash_gyroscope, crash_times); // Writes 5 secs after crash and 2 secs before to SD card
            Serial.println("Determining if Crash Occured");
            crash = crash_detection::detectCrash(
                history_accelerometer, history_gyroscope, history_times, 
                crash_accelerometer, crash_gyroscope, crash_times, 
                largestAccel_idx, crashIDX
            );
            if (crash == 1){
                Serial.println("Crash Occured!");
                SerialBT.println("CRASH");
                tone(buzzerPin, 4000);
                delay(1000);
                noTone(buzzerPin);
                // Send notification
            }
            else if (crash == 0){
                Serial.println("Crash Did not Occur");
            }
            
            largestAccel = 0;
            largestAccelTime = 0;
            largestAccel_idx = 0;
            crashIDX = 0;
            canCrash = true;
            config::updateState(3, 2);
        }
        
    } 
}