#line 1 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/config.h"
#ifndef CONFIG_H
#define CONFIG_H
#include <Arduino.h>
#include <Wire.h>
#include <ISM330DLCSensor.h>
#include <imu_regs.h>
#include <BluetoothSerial.h>
#include <SD.h>

#define sdaPin 21
#define sclPin 22
#define accel_limit 5000 // Limit for flagging a potential crash in mg, 12 g's or 12000 mg's set at 13,000 to account for gravity
#define degrees_limit 90 // limit for flagging whether the bike is upright or not 
#define still_low_limit 950
#define still_high_limit 1100
#define single_stationary_time_limit 1 // gives a limit for the amount of time being still to be considered stationary after the crash 
#define total_stationary_time_limit 2 // limit for the full 5 secs
#define GYRO_LIMIT 5 // limit in dps

#define frequency 833
#define buzzerPin 25
#define cancelPin 33

#define greenBatteryLED 14
#define orangeBatteryLED 26
#define redBatteryLED 16

#define batteryLevelPin 35

#define highBattery 4000 // about 4 volts
#define mediumBattery 3500 // about 3.5 volts
#define lowBattery 3200 // about 3.2 volts
#define deadBattery 3000 // about 3 volts

const int two_second_length = frequency * 2;
const int five_second_length = frequency * 5;

extern TwoWire bus; // starts I2C
extern ISM330DLCSensor AccGyr; // Initializes IMU
extern BluetoothSerial SerialBT;

extern int32_t accelerometer[3]; // Accelerometer will hold 3 values for x y and z
extern int32_t gyroscope[3]; // gyroscope will hold 3 values for x y and z

extern uint32_t start_time; 
extern uint32_t end_time;
extern uint32_t avg_time; // For discovering how long the "spike" was
 
extern int idx;
extern int i;

extern bool regSetOK;

extern int potentialCrash; 
extern int crash; 
extern int batteryVoltage;
extern bool isSDCard;
extern String crashFile;
extern int16_t crash_accelerometer[five_second_length]; // For the 5 seconds of data AFTER a potential crash
extern int16_t crash_gyroscope[five_second_length];
extern uint32_t crash_times[five_second_length];
extern int crashIDX;

extern int16_t current_accelerometer;

extern int16_t history_accelerometer[two_second_length]; // For the 2 seconds of history BEFORE the crash 
extern int16_t history_gyroscope[two_second_length];
extern uint32_t history_times[two_second_length];

extern uint32_t largestAccelTime; //Records the time that the largest accel had taken place 
extern float largestAccel; //records the magnitutde of the largest accleration during a crash
extern int largestAccel_idx;

extern bool canCrash;

extern uint32_t lastBatteryCheck;
extern uint32_t timeSinceBatteryCheck;

extern bool CRITICAL_SHUTDOWN;

extern int state;
extern int lastState;
extern bool changeState;

namespace config{
    float power_of(float number, int power);
    int32_t standardize_xyz(int32_t values[3]);
    void initializeSD(bool isSD = false);
    void crash_data_to_SD( // Writes crash data to SD card from memory 
        int16_t history_accel[two_second_length], int16_t history_gyro[two_second_length], uint32_t hisory_times[two_second_length],
        int16_t accel[five_second_length], int16_t gyro[five_second_length], uint32_t times[five_second_length]
    );
    void buttonDecision();
}

#endif
