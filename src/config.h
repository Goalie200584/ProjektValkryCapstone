#ifndef CONFIG_H
#define CONFIG_H
#include <Arduino.h>
#include <Wire.h>
#include <ISM330DLCSensor.h>
#include <array>
#include <BluetoothSerial.h>
#include <SD.h>
#include <Preferences.h>
#include <cmath>
#include "imu_regs.h"

#define sdaPin 21 // sets esp32 I2C sda pin
#define sclPin 22 // sets esp32 I2C scl pin
#define still_low_limit 950 // lower limit for acceleration offset due to gravity; units - mg (milli g's)
#define still_high_limit 1100 // upper limit for acceleration offset due to gravity; units - mg (milli g's)
#define single_stationary_time_limit 1 // gives a limit for the amount of time being still to be considered stationary after the crash; units - seconds
#define total_stationary_time_limit 2 // limit for total time stationary for the full 5 secs; units - seconds
#define GYRO_LIMIT 5 // maximum limit in gyroscope that still counts as stationary; units - dps (degrees per second)
#define SPEED_THRESHOLD 2 // threshold for "moving" after a potentialcrash in MPH

#define frequency 833 // frequency (hz) of the IMU sampling rate
#define buzzerPin 25 // defines the pin for the piezo buzzer
#define cancelPin 33 // defines pin for cancel/startride button

#define greenBatteryLED 14 // pin for green battery LED
#define orangeBatteryLED 26 // pin for orange battery LED
#define redBatteryLED 16 // pin for red battery LED
#define rideLED 17 // pin for blue ride LED
#define connLED 27 // pin for red/green connection status LED

#define batteryLevelPin 35 // pin to read the battery voltage from

#define highBattery 4000 // about 4 volts; units - mV (milli-Volts)
#define lowBattery 3200 // about 3.2 volts; units - mV (milli-Volts)
#define deadBattery 3000 // about 3 volts, below this is critical; units - mV (milli-Volts)

#define CS_PIN 5 // chip select for micro SD card breakout board
#define SENSOR_PWR_PIN 13 // pin that controls the power going to IMU and microSD card

extern Preferences prefs; // defines instance of Preferences class for holding accel_limit between deepsleeps and full power-off, set by user in app; defaults to 9000 mg

const int two_second_length = frequency * 2; // defines length for 2 secs for history for sensors 
const int five_second_length = frequency * 5; // defines length of 5 secs after crash to collect sensor data

extern int accel_limit; // Limit for flagging a potential crash in mg; Adjustable from within app, default 9000; loaded from NVS (non-volatile storage) at boot

extern TwoWire bus; // creates object of TwoWire class for I2C
extern ISM330DLCSensor AccGyr; // creates object of ISM330DLCSensor class; to collect IMU data
extern BluetoothSerial SerialBT; // creates object of BluetoothSerial class; to communicate with app

extern int32_t accelerometer[3]; // Accelerometer will hold 3 values for x y and z
extern int32_t gyroscope[3]; // gyroscope will hold 3 values for x y and z
extern std::array<float, 3> downVectors; // Normalized vector to calculate if a bike is upright 
extern std::array<float, 3> compareVectors; // Normalized vector to compare to downVectors
extern int accelVectorSampleSize; // defines the amount of samples from the IMU to take when running calculateDown()
extern int degreesCrashCheck; // defines the degrees threshold for bike being considered "upright"  

extern uint32_t start_time; // time right before sample was taken; units - us (micro-seconds)
extern uint32_t end_time; // time right after sample was taken; units - us (micro-seconds)
extern uint32_t avg_time; // avg_time between start_time and end_time for more accurate results for when sample was taken; units - us (micro-seconds)
 
extern int idx; // index for writing 2 sec history before a crash 
extern int i; // index i used in for loops

extern int hasCrashed; // holds result of detectCrash() updates state either back to ride state or to crash state 
extern int batteryVoltage; // stores battery voltage for checks; units - mV (milli-Volts)
extern bool isSDCard; // tells whether or not sd card has been initialized properly 
extern String crashFile; // string for name of file to store crash results on micro sd card for testing and data collection purposes 
extern int16_t crash_accelerometer[five_second_length]; // For the 5 seconds of accelerometer data AFTER a potential crash; units - mg (milli g's) 
extern int16_t crash_gyroscope[five_second_length]; // For the 5 seconds of gyro data AFTER a potential crash; units - dps (degrees per second)
extern uint32_t crash_times[five_second_length]; // For the 5 seconds of time data AFTER a potential crash; units - us (micro-seconds)
extern float avg_speed_after_crash; // holds the average speed of last 2 secs of the 5 second window; units - m/s (meters per second)
extern int speed_samples; // how many samples of speed we grab from the app during the last 2 secs of the 5 second window 

extern int crashIDX; // index used for writing the accelerometer, gyroscope and time data for 5 secs after crash 

extern int16_t current_accelerometer; // accelerometer immediate value to be processed; units - mg (milli g's)
extern int16_t current_gyroscope; // gyroscope immediate value to be processed; units - dps (degrees per second)

extern int16_t history_accelerometer[two_second_length]; // For the 2 seconds of accelerometer history BEFORE the crash; units - mg (milli g's)
extern int16_t history_gyroscope[two_second_length]; // For the 2 seconds of gyroscope history BEFORE the crash; units - dps (degrees per second)
extern uint32_t history_times[two_second_length]; // For the 2 seconds of time history BEFORE the crash; units - us (micro-seconds)

extern uint32_t firstAccelTime; // timestamp of first acceleration of a potential crash that is above the threshold; units - us (micro-seconds)
extern uint32_t lastAccelTime; // timestamp of last acceleration above the threshold during a potential crash; units - us (micro-seconds)
extern uint32_t crashLength; // duration of when accel is above the threshold accel_limit; i.e. lastAccelTime - firstAccelTime; units - us (micro-seconds)

extern uint32_t largestAccelTime; //Records the time that the largest accel had taken place; units - us (micro-seconds)
extern float largestAccel; // records the magnitude of the largest acceleration during a crash; units - mg (milli g's)
extern int largestAccel_idx; // records the largest acceleration index from a potential crash

extern bool canCrash; // if the bike is in a state to detect another crash or not  

extern uint32_t lastBatteryCheck; // timestamp of the previous battery level check; units - ms (milli-seconds)
extern uint32_t lastConnectionCheck; // timestamp of the previous app connection check; units - ms (milli-seconds)
extern uint32_t lastBuzzer; // timestamp of the previous buzzer freq change; units - ms (milli-seconds)

extern bool CRITICAL_SHUTDOWN; // Tells the system to go to sleep state if battery level is critically low 

extern int state; // stores current board state i.e. 0 - sleep; 1 - data; 2 - ride; 3 - potential crash; 4 - crash
extern int prevState; // stores prev state, so the new state can run initialization code

extern bool isConnected; // stores whether or not the app is connected to device 

extern bool simLock;

extern int16_t sim_history_accelerometer[two_second_length]; 
extern int16_t sim_history_gyroscope[two_second_length];
extern uint32_t sim_history_times[two_second_length];

extern int16_t sim_crash_accelerometer[five_second_length]; 
extern int16_t sim_crash_gyroscope[five_second_length];
extern uint32_t sim_crash_gyroscope[five_second_length];

namespace config{
    float power_of(float number, int power); // function to compute numbers to a power of something, -> returns float 
    int32_t standardize_xyz(int32_t values[3]); // computes magnitude of a vector in 3d space -> returns int32_t
    void initializeSD(bool isSD = false); // initializes micro SD card, no return 
    bool compareDirections(); // compares downVectors and compareVectors to determine if the two directions are within <degreesCrashCheck> degrees; shows if bike is upright -> returns bool
    void getSpeed(); // sends bluetooth notification "GET SPEED" to app 
    void processSpeed(); // processes the speed gathered from app in the last 2secs of the 5 sec potentialcrash window 
    void getBluetoothReceived(); // processes everything coming back from the app via bluetooth
}

#endif
