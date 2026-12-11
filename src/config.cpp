#include "config.h"

Preferences prefs;

TwoWire bus = TwoWire(1); // I2C object on the ESP32's 2nd hardware I2C controller (I2C1); started in setup() with bus.begin()
ISM330DLCSensor AccGyr(&bus, ISM330DLC_ACC_GYRO_I2C_ADDRESS_LOW); // IMU object ; started in commonSetupTasks() using AccGyr.begin()
BluetoothSerial SerialBT; // SerialBT object, starts in startBluetooth() using SerialBT.begin()

int accel_limit = 9000; //Default for fresh board
int32_t accelerometer[3]; 
int32_t gyroscope[3]; 
std::array<float, 3> downVectors; 
std::array<float, 3> compareVectors; 
int accelVectorSampleSize = 200;
int degreesCrashCheck = 15; 

uint32_t start_time; 
uint32_t end_time;
uint32_t avg_time; 

int idx;
int i;

int hasCrashed = 0;
int batteryVoltage = 0;
bool isSDCard = false;
String crashFile = "/crashData.csv";
int16_t crash_accelerometer[five_second_length]; 
int16_t crash_gyroscope[five_second_length];
uint32_t crash_times[five_second_length];
float avg_speed_after_crash = 0;
int speed_samples = 0;

int crashIDX = 0; 
int16_t current_accelerometer;
int16_t current_gyroscope;

int16_t history_accelerometer[two_second_length]; 
int16_t history_gyroscope[two_second_length];
uint32_t history_times[two_second_length];

uint32_t firstAccelTime;
uint32_t lastAccelTime;
uint32_t crashLength; 

uint32_t largestAccelTime; 
float largestAccel = 0; 
int largestAccel_idx;


bool canCrash = true;

uint32_t lastBatteryCheck = 0;
uint32_t lastConnectionCheck = 0;
uint32_t lastBuzzer = 0;

bool CRITICAL_SHUTDOWN = 0;

int state = 0; // starts in sleep state
int prevState = 0; 

bool isConnected = false; // not connected to app on startup

bool simulate = false;

int16_t sim_history_accelerometer[two_second_length]; 
int16_t sim_history_gyroscope[two_second_length];
uint32_t sim_history_times[two_second_length];

int16_t sim_crash_accelerometer[five_second_length]; 
int16_t sim_crash_gyroscope[five_second_length];
uint32_t sim_crash_times[five_second_length];

namespace config{
    float power_of(float number, int power){ // raises number to certain power
        float running = 1;
        for (int i = 0; i < power; i++){
            running = running * number;
        }
        return running;
    }

    int32_t standardize_xyz(int32_t values[3]){
        return sqrt((power_of((float)values[0], 2) + power_of((float)values[1], 2) + power_of((float)values[2], 2))); // magnitude = sqrt(x^2 + y^2 + z^2)
    }

    void initializeSD(bool isSD){ 
        if(!isSD){ // checks if SD card is mounted
            return;
        }
        File file = SD.open(crashFile, FILE_WRITE); // creates the file, or empties it if it already exists
        file.close(); //closes file
    }

    bool compareDirections(){
        float dotProduct;
        dotProduct = ( // dot product = x_1*x_2 + y_1*y_2 + z_1*z_2; this equals the cos(angle_between) (both are unit vectors)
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
        if (speed_samples != 0){ // avoids dividing by zero
            avg_speed_after_crash = avg_speed_after_crash / speed_samples; // turns running sum into average
        }
    }
    void getBluetoothReceived(){
        if (SerialBT.available() > 0){ // reads if there is a message waiting from bluetooth app
            String message = SerialBT.readStringUntil('\n');
            message.trim();
            if (message.startsWith("THRESHOLD:")){ // parses if bluetooth message is a threshold change 
                int threshold = message.substring(10).toInt(); // 10 as that is the index of threshold within the string
                if (threshold >= 7 && threshold <= 12){
                    accel_limit = threshold * 1000;
                    prefs.putInt("Threshold", accel_limit); // Stores accel_limit in NVS storage to survive reboots and deepsleep
                    SerialBT.println("TU"); // "Threshold Updated" Sent back to app as a confirmation
                }
                else{
                    SerialBT.println("TNU"); // "Threshold Not Updated" send back to app
                }
                
            }
            else if (message.startsWith("SPEED:")){ // parses bluetooth if message is an immediate speed value
                avg_speed_after_crash += message.substring(6).toFloat(); // 6 as that is the index of speed within the string
                speed_samples += 1;
            }
            
        }
    }

}