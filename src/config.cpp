#include "config.h"

Preferences prefs;

TwoWire bus = TwoWire(1); // starts I2C
ISM330DLCSensor AccGyr(&bus, ISM330DLC_ACC_GYRO_I2C_ADDRESS_LOW); // Initializes IMU
BluetoothSerial SerialBT;

int accel_limit = 9000; // Limit for flagging a potential crash in mg; Adjustable from within app, default 9000
int32_t accelerometer[3]; // Accelerometer will hold 3 values for x y and z
int32_t gyroscope[3]; // gyroscope will hold 3 values for x y and z
std::array<float, 3> downVectors;
std::array<float, 3> compareVectors;
int accelVectorSampleSize = 200;
int degreesCrashCheck = 15; // Amount of +- degrees acceptable as "upright"

uint32_t start_time; 
uint32_t end_time;
uint32_t avg_time; // For discovering how long the "spike" was

int idx;
int i;

bool regSetOK;

int hasCrashed = 0;
int batteryVoltage = 0;
bool isSDCard = false;
String crashFile = "/crashData.csv";
int16_t crash_accelerometer[five_second_length]; // For the 5 seconds of data AFTER a potential crash
int16_t crash_gyroscope[five_second_length];
uint32_t crash_times[five_second_length];
float avg_speed_after_crash = 0;
int speed_samples = 0;

int crashIDX = 0; 
int16_t current_accelerometer;
int16_t current_gyroscope;

int16_t history_accelerometer[two_second_length]; // For the 2 seconds of history BEFORE the crash 
int16_t history_gyroscope[two_second_length];
uint32_t history_times[two_second_length];

uint32_t firstAccelTime;
uint32_t lastAccelTime;
uint32_t crashLength; 

uint32_t largestAccelTime; //Records the time that the largest accel had taken place 
float largestAccel = 0; //records the magnitutde of the largest accleration during a crash
int largestAccel_idx;


bool canCrash = true;

uint32_t lastBatteryCheck = 0;
uint32_t timeSinceBatteryCheck = 0;
uint32_t lastConnectionCheck = 0;
uint32_t lastBuzzer = 0;

bool CRITICAL_SHUTDOWN = 0;

int state = 0;
int prevState = 0;
bool changeState = false;

bool isConnected = false;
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

    bool compareDirections(){
        float dotProduct;
        dotProduct = (
            downVectors[0]*compareVectors[0] +
            downVectors[1]*compareVectors[1] +
            downVectors[2]*compareVectors[2]
        );
        if (dotProduct >= cos(degreesCrashCheck * PI / 180)){ // compares dot product to cos(15°) or in radians as cos(0.2618)
            return true;
        }
        else{
            return false;
        }
    }
    void getSpeed(){
        SerialBT.println("GET SPEED");
    }
    void processSpeed(){
        if (speed_samples != 0){
            avg_speed_after_crash = avg_speed_after_crash / speed_samples;
        }
        
    }
    void getBluetoothReceived(){
        if (SerialBT.available() > 0){ // Updates accleration threshold or int16_t accel_limit
            String message = SerialBT.readStringUntil('\n');
            message.trim();
            if (message.startsWith("THRESHOLD:")){
                int threshold = message.substring(10).toInt();
                if (threshold >= 7 && threshold <= 12){
                    accel_limit = threshold * 1000;
                    prefs.putInt("Threshold", accel_limit);
                    SerialBT.println("TU"); // "Threshold Updated" Sent back to app as a confirmation
                }
                else{
                    SerialBT.println("TNU"); // Threshold Not Updated" send back to app
                }
                
            }
            else if (message.startsWith("SPEED:")){
                avg_speed_after_crash += message.substring(6).toFloat();
                speed_samples += 1;
            }
            
        }
    }

}