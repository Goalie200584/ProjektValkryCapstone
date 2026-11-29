#include "state_setup.h"

namespace states{
    int l;


    void commonSetupTasks(){
        start_time = 0;
        for (l = 0; l < std::size(accelerometer); l++){ // sets everything in accelrometer to 0
            accelerometer[l] = 0;
        }
        for (l = 0; l < std::size(gyroscope); l++){ // sets everything in accelrometer to 0
            gyroscope[l] = 0;
        }
    }
    void commonLoopTasks(){
        start_time = esp_timer_get_time();
        AccGyr.Get_X_Axes(accelerometer);
        AccGyr.Get_G_Axes(gyroscope);
        end_time = esp_timer_get_time();

        avg_time = start_time + (end_time - start_time) / 2; // avoids overflow as opposed to a direct (start_time + end_time) / 2; averaging scheme
        current_accelerometer = config::standardize_xyz(accelerometer);
        current_gyroscope = config::standardize_xyz(gyroscope)/1000;

        if (millis() - lastBatteryCheck >= 10000){
            lastBatteryCheck = millis();
            battery::check_battery();
        }
    }




    void sleepState(){
        Serial.println("Entered Into Sleep State");
        while(digitalRead(cancelPin) == 0){
            delay(10);
        }
        
        // if (SerialBT.available()){
        //     SerialBT.println("Entering deep sleep..."); // FOR LATER USE WHEN APP IS RUNNING, SEND NOTIFICATION IF CONNECTED
        //     SerialBT.flush();
        // }

        Serial.flush();
        esp_deep_sleep_start();
    }



    void dataSetup(){
        bool reading = false;
        bool writing = false;
        if (!SD.begin(CS_PIN)) {
            Serial.println("Card mount failed"); 
            isSDCard = false;
            state = 0;
        }
        else{
            Serial.println("SD Card Mounted");
            isSDCard = true;
            config::initializeSD(isSDCard);
        }
        int file_number = SD::identify_files();
        Serial.println(file_number);
    }
    void dataState(bool changeState){
        if (changeState){
            while(digitalRead(cancelPin) == 0){
                delay(10);
            }
            Serial.println("Entered Into Data State");
            dataSetup();
        }
        if (digitalRead(cancelPin) == 0){
            state = 0;
        }
        SD::readingsSwitch();
        commonLoopTasks();
        if (reading && !writing){
            output_accelerometer.push_back(values_accelerometer[idx]);
            output_times.push_back(values_time[idx]);
            output_arr_idx++;
        }
        else if (!reading && writing){
            writeToSD();
            SerialBT.println("Writing to SD Card Finished"); 
            writing = 0;
            output_arr_idx = 0; 
        }
        if (reading && output_arr_idx >= 2000){
            output_arr_idx = 0;
            writeToSD();
            SerialBT.println("Writing to SD Card");
        }
        
    }



    void rideSetup(){
        bus.begin(sdaPin, sclPin); // used in state RIDE
        bus.setClock(400000); // used in state RIDE
        
        AccGyr.begin(); 
        AccGyr.Enable_X(); 
        AccGyr.Enable_G(); 

        if (!imu::setRegister(bus, imu::CNTRL1_XL, imu::ODR_XL_833HZ, imu::FS_XL_16G)) { 
            Serial.println("Accel config failed");
        } 

        SerialBT.begin("Projekt Valkry"); // Turns on Bluetooth Serial
        SerialBT.setTimeout(50); // Doesn't wait long if a line has no newline 

        idx = 0;
                
    }
    void rideState(bool changeState){
        if (changeState){
            while(digitalRead(cancelPin) == 0){
                delay(10);
            }

            Serial.println("Entered Into Ride State");
            rideSetup();
        }


        if (digitalRead(cancelPin) == 0){
            state = 0;
        }
        commonLoopTasks();

        history_accelerometer[idx] = config::standardize_xyz(accelerometer); // Standardizes acceleration to one vector
        history_gyroscope[idx] = config::standardize_xyz(gyroscope)/1000; // Standardizes gyro to one vector
        history_times[idx] = avg_time; 

        if (current_accelerometer >= accel_limit && canCrash){
            Serial.println(current_accelerometer);
            Serial.println("We have exceeded the accel_limit my friend");
            state = 3;
        }
    }



    void potentialCrashSetup(){

    }
    void potentialCrashState(bool changeState){
        if (changeState){
            Serial.println("Entered Into potentialCrash State");
            potentialCrashSetup();
        }
    }  

    void crashSetup(){

    }
    void crashState(){

    }
   
}