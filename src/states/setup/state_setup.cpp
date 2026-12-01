#include "state_setup.h"

namespace states{
    int l;

    void startBluetooth(){
        SerialBT.begin("Projekt Valkry"); // Turns on Bluetooth Serial
        SerialBT.setTimeout(50); // Doesn't wait long if a line has no newline 
    }

    void commonSetupTasks(){ // All states use this minus deepsleep
        start_time = 0;
        AccGyr.begin(); 
        AccGyr.Enable_X(); 
        AccGyr.Enable_G(); 

        for (l = 0; l < std::size(accelerometer); l++){ // sets everything in accelrometer to 0
            accelerometer[l] = 0;
        }
        for (l = 0; l < std::size(gyroscope); l++){ // sets everything in accelrometer to 0
            gyroscope[l] = 0;
        }
        if (
            !imu::setRegister(bus, imu::CNTRL1_XL, imu::XL_ODR833HZ_FS16G)){
            Serial.println("Accel config failed");
        } 
        if (!imu::setRegister(bus, imu::CNTRL2_G, imu::G_ODR833HZ_FS2000DPS)){
            Serial.println("Gyro config failed");
        }
        
      
       
    }
    void commonLoopTasks(){ // All states use this minus deepsleep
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




    


    



     

    void crashSetup(){

    }
    void crashState(){

    }
   
}