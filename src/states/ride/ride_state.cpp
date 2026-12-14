#include "ride_state.h"
namespace ride{
    void rideState(int lastState){ // runs on a loop if state = 2
        if (lastState != 2){ // if prevState is not rideState (Coming from sleep or potential crash)

            states::updateState(state, state); // updates prevState variable

            if (lastState == 0){ // if coming from sleep state
                states::startBluetooth(); // brings up bluetooth on ESP
                states::commonSetupTasks(); // calls setup functions
                downVectors = states::calculateDown(accelVectorSampleSize); // gets gravity vectors 
            }
            digitalWrite(rideLED, HIGH); // turns blue ride LED on
            while (digitalRead(cancelPin) == 0) delay(10); // If cancel pin is held down, wait until it's not
            idx = 0; // sets index to 0
        }

        if (idx >= two_second_length){ // if idx is larger than the history length, reset idx to start writing over the history 
            idx = 0;
        }

        if (digitalRead(cancelPin) == 0){ // if cancel pin pushed
            states::updateState(2, 0); // go back to sleep 
            return; // return back to main loop
        }

        states::commonLoopTasks(); // runs loop functions

        history_accelerometer[idx] = current_accelerometer; // load accelerometer data into history
        history_gyroscope[idx] = current_gyroscope; // load gyro data into history
        history_times[idx] = avg_time; // sets time of current index (micro-seconds)

        if (current_accelerometer >= accel_limit && canCrash){ // if not in middle of crash, and acceleration value is greater than threshold
            if (largestAccel < current_accelerometer){ // if current accel is larger than largest accel
                largestAccel = current_accelerometer; // updates largest accel value
                largestAccelTime = avg_time; // updates largest accel time
                largestAccel_idx = crashIDX; // updates largest accel index
                firstAccelTime = avg_time; // updates time for first accel over threshold i.e. the start of a crash 
            }
            states::updateState(2, 3); // mark to update state to potentialCrashState() 
            return; // return back to main loop
        }
        else { // if normal and not above threshold, update index
            idx++;
        }
    }
}