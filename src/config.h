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

#define sdaPin 21
#define sclPin 22
#define degrees_limit 90 // limit for flagging whether the bike is upright or not 
#define still_low_limit 950
#define still_high_limit 1100
#define single_stationary_time_limit 1 // gives a limit for the amount of time being still to be considered stationary after the crash 
#define total_stationary_time_limit 2 // limit for the full 5 secs
#define GYRO_LIMIT 5 // limit in dps
#define SPEED_THRESHOLD 2 // in MPH

#define frequency 833
#define buzzerPin 25
#define cancelPin 33

#define greenBatteryLED 14
#define orangeBatteryLED 26
#define redBatteryLED 16
#define rideLED 17
#define connLED 27

#define batteryLevelPin 35

#define highBattery 4000 // about 4 volts
#define mediumBattery 3500 // about 3.5 volts
#define lowBattery 3200 // about 3.2 volts
#define deadBattery 3000 // about 3 volts

#define CS_PIN 5
#define SENSOR_PWR_PIN 13

extern Preferences prefs;

const int two_second_length = frequency * 2;
const int five_second_length = frequency * 5;

extern int accel_limit; // Limit for flagging a potential crash in mg; Adjustable from within app, default 12000 

extern TwoWire bus; // starts I2C
extern ISM330DLCSensor AccGyr; // Initializes IMU
extern BluetoothSerial SerialBT;

extern int32_t accelerometer[3]; // Accelerometer will hold 3 values for x y and z
extern int32_t gyroscope[3]; // gyroscope will hold 3 values for x y and z
extern std::array<float, 3> downVectors; // Normalized Vectors to calculate if a bike is upright
extern std::array<float, 3> compareVectors; // Normalized Vectors to compare to downVectors
extern int accelVectorSampleSize;
extern int degreesCrashCheck;

extern uint32_t start_time; 
extern uint32_t end_time;
extern uint32_t avg_time; // For discovering how long the "spike" was
 
extern int idx;
extern int i;

extern bool regSetOK;

extern int hasCrashed; 
extern int batteryVoltage;
extern bool isSDCard;
extern String crashFile;
extern int16_t crash_accelerometer[five_second_length]; // For the 5 seconds of data AFTER a potential crash
extern int16_t crash_gyroscope[five_second_length];
extern uint32_t crash_times[five_second_length];
extern float avg_speed_after_crash;
extern int speed_samples;

extern int crashIDX;

extern int16_t current_accelerometer;
extern int16_t current_gyroscope;

extern int16_t history_accelerometer[two_second_length]; // For the 2 seconds of history BEFORE the crash 
extern int16_t history_gyroscope[two_second_length];
extern uint32_t history_times[two_second_length];

extern uint32_t firstAccelTime;
extern uint32_t lastAccelTime;
extern uint32_t crashLength; 

extern uint32_t largestAccelTime; //Records the time that the largest accel had taken place 
extern float largestAccel; //records the magnitutde of the largest accleration during a crash
extern int largestAccel_idx;

extern bool canCrash;

extern uint32_t lastBatteryCheck;
extern uint32_t timeSinceBatteryCheck;
extern uint32_t lastConnectionCheck;
extern uint32_t lastBuzzer;

extern bool CRITICAL_SHUTDOWN;

extern int state;
extern int prevState;
extern bool changeState;

extern bool isConnected;

namespace config{
    float power_of(float number, int power);
    int32_t standardize_xyz(int32_t values[3]);
    void initializeSD(bool isSD = false);
    bool compareDirections();
    void getSpeed();
    void processSpeed();
    void getBluetoothReceived();
}

#endif
