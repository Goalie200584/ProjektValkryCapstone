#line 1 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/config.cpp"
#include "config.h"

TwoWire bus = TwoWire(1); // starts I2C
ISM330DLCSensor AccGyr(&bus, ISM330DLC_ACC_GYRO_I2C_ADDRESS_LOW); // Initializes IMU
BluetoothSerial SerialBT;

int32_t accelerometer[3]; // Accelerometer will hold 3 values for x y and z
int32_t gyroscope[3]; // gyroscope will hold 3 values for x y and z

uint32_t start_time; 
uint32_t end_time;
uint32_t avg_time; // For discovering how long the "spike" was

int idx;
int i;

bool regSetOK;

int potentialCrash = 0;
int crash = 0;
int batteryVoltage = 0;
bool isSDCard = false;
String crashFile = "/crashData.csv";
int16_t crash_accelerometer[five_second_length]; // For the 5 seconds of data AFTER a potential crash
int16_t crash_gyroscope[five_second_length];
uint32_t crash_times[five_second_length];

int crashIDX = 0; 
int16_t current_accelerometer;

int16_t history_accelerometer[two_second_length]; // For the 2 seconds of history BEFORE the crash 
int16_t history_gyroscope[two_second_length];
uint32_t history_times[two_second_length];

uint32_t largestAccelTime; //Records the time that the largest accel had taken place 
float largestAccel = 0; //records the magnitutde of the largest accleration during a crash
int largestAccel_idx;

bool canCrash = true;

uint32_t lastBatteryCheck = 0;
uint32_t timeSinceBatteryCheck = 0;

bool CRITICAL_SHUTDOWN = 0;

int state = 0;
int lastState = 0;
bool changeState = false;


namespace config{
    float power_of(float number, int power){ // raises number to certain power
        float running = 1;
        for (int i = 0; i < power; i++){
            running = running * number;
        }
        return running;
    }

    int32_t standardize_xyz(int32_t values[3]){ // standardizes 3 vectors into a magnitude 
        return sqrt((power_of((float)values[0], 2) + power_of((float)values[1], 2) + power_of((float)values[2], 2)));
    }

    void initializeSD(bool isSD){ // "Format" file 
        if(!isSD){
            return;
        }
        File file = SD.open(crashFile, FILE_WRITE);
        file.close();
    }

    void crash_data_to_SD( // Writes crash data to SD card from memory 
        int16_t history_accel[two_second_length], int16_t history_gyro[two_second_length], uint32_t hisory_times[two_second_length],
        int16_t accel[five_second_length], int16_t gyro[five_second_length], uint32_t times[five_second_length]
    ){

            if (!isSDCard){
            return;
            }
            File file = SD.open(crashFile, FILE_WRITE);
            file.println("accelerometer(mg's),gyroscope(dps),time(us)");

            for (int k = 0; k < two_second_length; k++){
            int slot = (idx + 1 + k) % two_second_length;
            file.print(history_accelerometer[slot]);
            file.print(",");
            file.print(history_gyroscope[slot]);
            file.print(",");
            file.println(history_times[slot]);
            }

            for(i = 0; i < crashIDX; i++){
            file.print(accel[i]);
            file.print(",");
            file.print(gyro[i]);
            file.print(",");
            file.println(times[i]);
            }

            file.close();
        }

    void buttonDecision(){
        int taps = 0;
        bool tapping = true;
        int currentTimePressed = millis();

        while(millis() - currentTimePressed < 2000){// stalls for 2 seconds to count taps of button

            if (digitalRead(cancelPin) == 1 && tapping){ // if button not pressed and release button
                taps++; //  add to tap count
                tapping = false; // flag button holding has stopped
            }
            else if (!tapping && digitalRead(cancelPin) == 0){ // if button pressed and transitioning from not pushing button
                tapping = true; // flag that button holding has started
            }
            delay(20);

        }

        if (taps == 2){
            state = 1;
        }
        else if (digitalRead(cancelPin) == 0 && taps == 0){
            state = 2;
        }
        Serial.println(taps);
}
            
}