#include "ride_state.h"
namespace ride{
    void rideState(int lastState, bool simulate){ // runs on a loop if state = 2
        if (lastState != 2){ // if states changed
            while(digitalRead(cancelPin) == 0){
                delay(10);
            }

            Serial.println("Entered Into Ride State");
            states::updateState(state, state);

            if (lastState == 0){
                states::startBluetooth();
                states::commonSetupTasks();
                downVectors = states::calculateDown(accelVectorSampleSize); 
            }
            
            digitalWrite(rideLED, HIGH);
            idx = 0;
        }

        if (idx >= two_second_length){
            idx = 0;
        }

        if (digitalRead(cancelPin) == 0){
            states::updateState(2, 0);
            return;
        }

        states::commonLoopTasks();

        simulation::simulateLockint16_t(simLock, current_accelerometer, 0, idx);
        simulation::simulateLockint16_t(simLock, current_gyroscope, 2, idx);
        simulation::simulateLockuint32_t(simLock, current_gyroscope, 4, idx);
        // history_accelerometer[idx] = current_accelerometer; // Standardizes acceleration to one vector
        // history_gyroscope[idx] = current_gyroscope; // Standardizes gyro to one vector
        // history_times[idx] = avg_time; 

        if (current_accelerometer >= accel_limit && canCrash){
            Serial.println(current_accelerometer);
            Serial.println("We have exceeded the accel_limit my friend");
            if (largestAccel < current_accelerometer){
                largestAccel = current_accelerometer;
                largestAccelTime = avg_time;
                largestAccel_idx = crashIDX;
                firstAccelTime = avg_time;
            }
            states::updateState(2, 3);
            return;
        }
        else {
            idx++;
        }
    }
}