#include "simulate_crash.h"


namespace simulation{
    void setupSimulation(){
        int p;
        for (p = 0; p < two_second_length; p++){
            history_accelerometer[p] = sim_history_accelerometer[p];
            history_gyroscope[p] = sim_history_gyroscope[p];
            history_times[p] = sim_history_times[p];
        }
        for (p = 0; p < five_second_length; p++){
            crash_accelerometer[p] = sim_crash_accelerometer[p];
            crash_gyroscope[p] = sim_crash_gyroscope[p];
            crash_times[p] = sim_crash_times[p];
        }
    }
    void simulateLockint16_t(bool lock, int16_t data, int sensor_and_timeline, int sim_index){
        /*
            int sensor and timeline tracks which sensor is being writen to, both the sensor, and the timeline, either history or current
            int sim_data is the index in case the motion is simulated, we need to know which data point to grab from memory
        */
        if (!lock){ // if not simulated data
            switch (sensor_and_timeline){  
                case (0): { // case for 0: accelerometer, history
                    history_accelerometer[sim_index] = current_accelerometer;
                    break;
                }
                case (1): { // case for 1: accelerometer, crash
                    crash_accelerometer[sim_index] = config::standardize_xyz(accelerometer);
                    break;
                }
                case(2): { // case for 2: gyroscope, history
                    history_gyroscope[sim_index] = current_gyroscope;
                    break;
                }
                case(3): { // case for gyroscope, crash
                    crash_gyroscope[sim_index] = config::standardize_xyz(gyroscope)/1000;
                    break;
                } 
            }
            return;
        }
        else { return; } // if using simulated data stored in memory
    }
    void simulateLockuint32_t(bool lock, int sensor_and_timeline, int sim_index){
        if (!lock){
            switch (sensor_and_timeline){
                case(4): { // case for time, history
                   history_times[sim_index] =  avg_time;
                    break;
                }
                case(5): { // case for time, current
                    crash_times[sim_index] = avg_time;
                    break;
                }
            }
        }
        else { return; } // if using simulated data
    }
}