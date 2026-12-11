#include "state_setup.h"

namespace states{
    int l;

    void startBluetooth(){
        SerialBT.begin("Projekt Valkry"); // Turns on Bluetooth Serial
        SerialBT.setTimeout(50); // Doesn't wait long if a line has no newline 
    }
    void updateState(int currentState, int newState){
        prevState = currentState;
        state = newState;
    }
    void commonSetupTasks(){ // All states use this minus deepsleep and potentialCrash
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
    void commonLoopTasks(){ // All states use this minus deepsleep and potentialCrash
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
        if (SerialBT.hasClient() && (millis() - lastConnectionCheck) > 1000){
            lastConnectionCheck = millis();
            SerialBT.println("AC"); // "Awake Check"
        }
        config::getBluetoothReceived();
    }
    void buttonDecision(){
        int taps = 0;
        bool tapping = true;
        int currentTimePressed = millis();

        while(millis() - currentTimePressed < 1000){// stalls for 1 seconds to count taps of button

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
            states::updateState(0,2);
        }
        else if (taps == 3){
            simLock = true;
            states::updateState(0,2);
        }
        else if (taps == 0 && tapping == true){
            // states::updateState(0,1);
            // digitalWrite(rideLED, HIGH);
        }
    }   
    std::array<float, 3> calculateDown(int sampleSize){
        int32_t accelZero = 0;
        int32_t accelOne = 0;
        int32_t accelTwo = 0;
        std::array<float, 3> normalVectors;
        int32_t accelVectors[3];
        for (int i = 0; i < sampleSize; i++){
            AccGyr.Get_X_Axes(accelVectors);
            accelZero += accelVectors[0];
            accelOne += accelVectors[1];
            accelTwo += accelVectors[2];
            delay(2);
        }
        accelZero /= sampleSize;
        accelOne /= sampleSize;
        accelTwo /= sampleSize;
        float magnitude = sqrt(accelZero * accelZero + accelOne * accelOne + accelTwo * accelTwo);
        normalVectors[0] = accelZero / magnitude;
        normalVectors[1] = accelOne / magnitude;
        normalVectors[2] = accelTwo / magnitude;
        return normalVectors;
    }
    
}