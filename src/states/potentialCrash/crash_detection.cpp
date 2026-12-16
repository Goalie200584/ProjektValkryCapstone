#include "crash_detection.h"

namespace crash_detection{
    bool inside_limit(int16_t value, int low_limit, int high_limit){
        if (low_limit <= value && value <= high_limit){ // computes if value is larger than low the limit, but smaller than high limit
            return true; // if so, return true;
        }
        else {
            return false; // if not, return false;
        }
    }
    bool is_still( 
        int16_t accelValue, int accelLowlimit, int accelHighLimit, 
        int16_t gyroValue, int gyroLimit
    ){  
        /*
            computes if the bike is still based on gravity calculations, if within a certain acceleration limit, its only gravity acting on the device, no bumps
        */
        bool bigAccel = !inside_limit(accelValue, accelLowlimit, accelHighLimit);
        if (!bigAccel && gyroValue <= gyroLimit){ 
            return true; // return true; still
        }
        else {
            return false; // return false; moving
        }
    }

    bool detectCrash(
        int16_t history_accel[two_second_length], int16_t history_gyro[two_second_length], uint32_t history_times[two_second_length],
        int16_t accel[five_second_length], int16_t gyro[five_second_length], uint32_t times[five_second_length], 
        int largestAccelIDX, int crashIDX, float avg_speed
    ){ 
        int16_t currentAccel; // stored in milli-g
        int16_t currentGyro; // stored in dps = degrees per second = d/s
        uint32_t currentTime; //stored in us = microseconds

        bool ifStill; // stores bike movement status
        bool isUpright; // stores bike upright status
        bool stationary = false; // stores if bike is stationary or not

        int firstStillIDX = -1; // -1 if not stationary everything else is its index
        uint32_t first_still_time = 0;
        int lastStillIDX = -1; // -1 if not stationary, 0 if stationary until the end, anything else is its index
        uint32_t last_still_time = 0;
        float longest_still_time = -1;
        float still_time_elapsed = -1;
        float total_still_time = 0;

        // float degreesRotated = 0; 
       
        float timeSinceLast;
        int lastIDX = crashIDX - 1; // last recorded sample
        
        /*
            For Design review and meeting contract purposes only, when the crashlength is calculated, device sends the info to the phone via bluetooth
            WILL NOT USE PROJEKT VALKRY APP FOR THIS; WILL USE A SEPARATE BLUETOOTH SERIAL APPLICATION NOT CREATED BY ME
        */
        if (isConnected){
            SerialBT.print("Crash was: ");
            SerialBT.print(crashLength/1000.0f);
            SerialBT.println(" milli-seconds");

            SerialBT.print("Largest Magnitude of Acceleration was: ");
            SerialBT.print(largestAccel);
            SerialBT.println(" milli-g");

            SerialBT.print("and was: ");
            SerialBT.print(largestAccel - accel_limit);
            SerialBT.println(" milli-g over the threshold");

            SerialBT.print("Speed after crash was: ");
            SerialBT.print(avg_speed * 2.23694);
            SerialBT.println(" MPH");

            
            
        }

        /*
            Impact spike must last between 10 and 50 ms (contract spec) 
            if not, decide no crash
        */
        
        if ((crashLength < 10000) || (crashLength > 50000)){ // crash length in micro-seconds
            SerialBT.println("No Crash, did not meet minimum length requirement, or was too long");
            return false;
        }

        /*
            History not currently used, but will be returning in future iterations to help 
            determine if the bike has crashed or not 
        */

        // for (int k = 1; k < two_second_length; k++){
        //     currentGyro = history_gyro[k]; // rotations
        //     currentTime = history_times[k]; // and times

        //     // if (((times[largestAccelIDX] - currentTime) / 1000000.0f) < 1){ // is history sample is within 1 second of peak acceleration
        //     //     timeSinceLast = (currentTime - history_times[k-1]) / 1000000.0f; // 
        //     //     degreesRotated = degreesRotated + (currentGyro * timeSinceLast);
        //     // }

             
        // }

        for (int i = largestAccelIDX + 1; i <= crashIDX - 1; i++){ // Parses through 5 secs after crash
            currentAccel = accel[i]; // stores current values for accelerations
            currentGyro = gyro[i]; // rotations
            currentTime = times[i]; // and times

            timeSinceLast = (currentTime - times[i-1]) / 1000000.0f; // finds time elapsed since last sample in seconds
            ifStill = is_still(currentAccel, still_low_limit, still_high_limit, gyro[i], GYRO_LIMIT); // determines if bike is still 

            /*
                Unused, for future use: see above note
            */
            // if (!ifStill){ // if bike is moving
            //     degreesRotated = degreesRotated + (currentGyro * timeSinceLast); // calculate and add degrees rotated
            // }

            
            if (!stationary && ifStill){ // catches any initial moment that appears to be still
                firstStillIDX = i; // assigns the first point at which the bike is still to an index
                first_still_time = times[i]; // the time of first stationary event
                stationary = true;
            }

            else if (stationary && !ifStill){ // catches any movement after a moment that appears to be still
                stationary = false; // sets bike to moving
                lastStillIDX = i; // marks last index the bike was still
                last_still_time = times[i]; // marks last time bike was still
                still_time_elapsed = ((last_still_time - first_still_time) / 1000000.0f); // computes how long the bike was still for 
                total_still_time += still_time_elapsed; // adds still length to the total still time
                
                // if this amount of time still was the longest in one single period, then set this as the longest still period
                if (still_time_elapsed > longest_still_time){ 
                    longest_still_time = still_time_elapsed;
                }
                still_time_elapsed = -1; // sets it for a new period of stillness
            }

        } 

        // After data has been calculated and parsed through

        compareVectors = states::calculateDown(accelVectorSampleSize); // Gets normalized vector of "down" direction
        isUpright = config::compareDirections();

        if (isConnected){
            SerialBT.print("And ended: ");
            if (isUpright){
                SerialBT.println("upright");
            }
            else{
                SerialBT.println("flipped over");
            }
        }
    
        if (stationary){ // after loop if bike is still stationary, make the last time the end still time 
            lastStillIDX = lastIDX; // sets the index of the last still period to the last index visited
            last_still_time = times[lastIDX]; // sets time to time of last index
            still_time_elapsed = ((last_still_time - first_still_time) / 1000000.0f); // how much time elapsed in the single continuous still period 
            total_still_time += still_time_elapsed; // adds still time to running total

            if (still_time_elapsed > longest_still_time){ // updates the longest continuous period of stillness 
                longest_still_time = still_time_elapsed;
            }
            still_time_elapsed = -1; // resets still_time_elapsed to default
        }
        
        /*
            if bike is upright, or speed forward 2 mph or more, decides no crash
            else if the bike was not still for 1 second continuously and was not still for a total of 2 secs or more decides no crash
            everything else is a crash
        */
        if (isUpright || avg_speed >= (SPEED_THRESHOLD * 1397.0f/3125)){ // Converts from MPH for SPEED_THRESHOLD to m/s
            if (isConnected){ 
                SerialBT.println("No Crash, either ended upright or the speed was above 2 mph");
            }
            return false;
        }
        else if (longest_still_time < single_stationary_time_limit && total_still_time < total_stationary_time_limit){
            if (isConnected){
                SerialBT.println("No Crash, was not still for long enough after the impact");
            }
            return false; 
        }
        else{
            if (isConnected){
                SerialBT.println("Crash occurred");
            }
            return true;
        }

    }


}
