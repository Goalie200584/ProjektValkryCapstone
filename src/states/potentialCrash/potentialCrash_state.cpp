#include "potentialCrash_state.h"
static uint32_t ledTime;

uint32_t lastSpeedTime; // Last time the speed of bike was checked, via app 
uint32_t enterTime; // time that potentialCrashState was entered (ms)

namespace potentialCrash{ 
    void potentialCrashState(int lastState){
        if (lastState != 3){ // if entered into potentialCrash from a different state 
            states::updateState(state, state); // update prevState
            digitalWrite(rideLED, !digitalRead(rideLED)); // toggle ride LED off
            ledTime = millis(); // time LED was toggled 
            /*
                Zero is used as default for lastSpeedTime and not millis()
                This is so that the time of millis() - lastSpeedTime is always above 500
                so the first speed request is sent out exactly when millis() - enterTime is larger than 3 seconds with no extra wait time for computation
            */
            lastSpeedTime = 0;
            enterTime = millis(); // sets the time the bike enters potentialCrashState
            avg_speed_after_crash = 0; // default avg_speed for after 
            speed_samples = 0; // default value
        }

        
        if (ledTime != 0 && millis() - ledTime >= 500){ // if half a second has passed, and has not already toggled back on
            digitalWrite(rideLED, !digitalRead(rideLED)); // toggle ride LED from off to on
            ledTime = 0; // default value for ledTime, tells LED not to toggle again
        }

        states::commonLoopTasks(); // performs common loop tasks

        if (millis() - lastSpeedTime > 500 && millis() - enterTime > 3000){ // Only samples twice a second and in the last 2 secs of potential crash window
            config::getSpeed(); // requests speed from app
            lastSpeedTime = millis(); // updates last time speed was checked 
        }

        if (current_accelerometer > accel_limit && canCrash){ // if current acceleration value is greater than the threshold, and canCrash is true
            if (firstAccelTime == 0){ // if no previous accelerations have been above limit
                firstAccelTime = avg_time; // set the time that the acceleration value has been above threshold
            }
            if (largestAccel < current_accelerometer){ // if current acceleration value is larger than the previously stated largest value
                largestAccel = current_accelerometer; // updates largest acceleration value
                largestAccelTime = avg_time; // updates time of largest accel value
                largestAccel_idx = crashIDX; // updates index of largest accel value
            }
        }
        /* 
            Gets the index at which it flips from above to below the threshold
            determined by canCrash and checking is the value is under the limit 
        */
        else if (current_accelerometer < accel_limit && canCrash){
            canCrash = false; // Flips canCrash to false
            lastAccelTime = avg_time; // updates the time it switched from above to under 
            crashLength = lastAccelTime - firstAccelTime; // records the length at how long the acceleration spike was
            
        }

        if (avg_time - (largestAccelTime) < 5000000){ // if still within 5 second window since the largest accel value of the crash occurred
            if (!(crashIDX > five_second_length - 1)){ // makes sure that crashIDX has not exceeded the size of the 5 second crash window arrays
                crash_accelerometer[crashIDX] = config::standardize_xyz(accelerometer); // Standardizes acceleration to magnitude
                crash_gyroscope[crashIDX] = config::standardize_xyz(gyroscope)/1000; // Standardizes gyro to magnitude
                crash_times[crashIDX] = avg_time; // updates crash_times at current index
                crashIDX++; // update index for next loop 
            }
        }    
        /*DECISION PART OF THE CRASH TEST
            This if statement is after the 5 seconds of a potential crash
            this is where we analyze data from it, and determine if it is a crash or not 
        */

        else if (avg_time - (largestAccelTime) >= 5000000){ //If 5 second window after crash is over
            /*
                SD CARD NOT WRITTEN TO WILL BE IMPLEMENTED LATER DOWN THE LINE AFTER DESIGN REVIEW
            */
            // config::crash_data_to_SD(history_accelerometer, history_gyroscope, history_times, crash_accelerometer, crash_gyroscope, crash_times); // Writes 5 secs after crash and 2 secs before to SD card
            /*
                gathers average speed of last two secs of 5 second crash window
                2 seconds at the end, because the bike may be moving within the first 3 secs as a crash can still have the rider moving and 
                in rare cases may fling the rider forward right after crash, giving ample time for that to decay and die off
            */
            config::processSpeed();
            hasCrashed = crash_detection::detectCrash( // calls detectCrash to determine if crash occurred
                history_accelerometer, history_gyroscope, history_times, 
                crash_accelerometer, crash_gyroscope, crash_times, 
                largestAccel_idx, crashIDX, avg_speed_after_crash
            );
            if (hasCrashed == 1){ // if crash occurred
                states::updateState(3, 4); // triggers an update to crashState() on next loop
            }
            else if (hasCrashed == 0){ // if no crash
                states::updateState(3, 2); // triggers an update rideState() on next loop
            }
            /*
                resets all variables to default for next time an acceleration value is above the threshold
            */
            largestAccel = 0; 
            largestAccelTime = 0;
            largestAccel_idx = 0;
            firstAccelTime = 0;
            lastAccelTime = 0;
            crashIDX = 0;
            canCrash = true;
            crashLength = 0;
            avg_speed_after_crash = 0;
            speed_samples = 0;
        }
    } 
}