#include "state_setup.h"

namespace states{
    int l;

    void startBluetooth(){
        SerialBT.begin("Projekt Valkry"); // Turns on Bluetooth Serial
        SerialBT.setTimeout(50); // Doesn't wait long if a line has no newline 
    }
    void updateState(int currentState, int newState){
        prevState = currentState; // updates prevState var
        state = newState; // update state var 
    }
    void commonSetupTasks(){ // Only used by ride state 
        start_time = 0; 
        AccGyr.begin(); // Start IMU
        AccGyr.Enable_X(); // Enable accelerometer 
        AccGyr.Enable_G(); // Enable gyroscope

        for (l = 0; l < std::size(accelerometer); l++){ // sets everything in accelerometer to 0
            accelerometer[l] = 0;
        }
        for (l = 0; l < std::size(gyroscope); l++){ // sets everything in gyroscope to 0
            gyroscope[l] = 0;
        }
        if (
            !imu::setRegister(bus, imu::CNTRL1_XL, imu::XL_ODR833HZ_FS16G)){ // sets register values to setup IMU
            Serial.println("Accel config failed"); // If config fails
        } 
        if (!imu::setRegister(bus, imu::CNTRL2_G, imu::G_ODR833HZ_FS2000DPS)){ // sets register values to setup IMU
            Serial.println("Gyro config failed"); // if config fails
        }
    }
    void commonLoopTasks(){ // Used in ride and potentialCrash state
        start_time = esp_timer_get_time(); // sets start time of the sample 
        AccGyr.Get_X_Axes(accelerometer); // get immediate accelerometer values from IMU
        AccGyr.Get_G_Axes(gyroscope); // get immediate gyroscope values from IMU
        end_time = esp_timer_get_time(); // sets end time of the sample 

        avg_time = start_time + (end_time - start_time) / 2; // avoids overflow as opposed to a direct (start_time + end_time) / 2; averaging scheme
        current_accelerometer = config::standardize_xyz(accelerometer); // gets magnitude of current acceleration vector
        current_gyroscope = config::standardize_xyz(gyroscope)/1000; // gets magnitude of current gyro vector, divides by 1k to convert from mdps to dps

        if (millis() - lastBatteryCheck >= 10000){ // if last battery check was more than 10 seconds ago 
            lastBatteryCheck = millis(); // record time of new battery check
            battery::check_battery(); // check battery and set LEDs
        }
        if (SerialBT.hasClient() && (millis() - lastConnectionCheck) > 1000){ // if bluetooth connected and last ping to app was more than 1 second ago
            lastConnectionCheck = millis(); // mark time of last connection check 
            SerialBT.println("AC"); // "Awake Check" sends to app to simply say "hey, im here and im still connected"
        }
        config::getBluetoothReceived(); // Parses through any received data from bluetooth app and takes action on what to do
    }
    void buttonDecision(){
        int taps = 0; // amount of taps within one second starting when esp is in deepsleep
        bool tapping = true; // sets tapping to true, as when this is called, the button has been pushed once
        int currentTimePressed = millis(); // records time that esp wakes up

        while(millis() - currentTimePressed < 1000){// stalls for 1 seconds to count taps of button

            if (digitalRead(cancelPin) == 1 && tapping){ // if button not pressed and release button
                taps++; //  add to tap count
                tapping = false; // flag button holding has stopped
            }
            else if (!tapping && digitalRead(cancelPin) == 0){ // if button pressed and transitioning from not pushing button
                tapping = true; // flag that button holding has started
            }
            delay(20); // small delay
        }
        // if there are two taps of the button within 1 second
        if (taps == 2){
            states::updateState(0,2); // marks state to be updated to ride state 
        }
        // if the button is held down for the full 1 second period with no taps
        else if (taps == 0 && tapping == true){
            // states::updateState(0,1); // marks to be updated to data state 
            // digitalWrite(rideLED, HIGH);
        }
    }   
    std::array<float, 3> calculateDown(int sampleSize){
        /*
            acceleration vector is broken down into its 3 components
        */
        int32_t accelXYZ[3] = {0};
        std::array<float, 3> normalVectors; // creates array for the unit vector conversion
        int32_t accelVectors[3]; // creates temporary memory for the 3 directions to live in
        for (int i = 0; i < sampleSize; i++){ // loops sampleSize times
            AccGyr.Get_X_Axes(accelVectors); // stores acceleration vector inside of accelVectors
            /*
                keeps a running total of all samples
            */
            accelXYZ[0] += accelVectors[0];
            accelXYZ[1] += accelVectors[1];
            accelXYZ[2] += accelVectors[2];
            delay(2); // small delay as to not collect the same accelerometer data more than once
        }
        /*
            Finds average of vector in each direction
        */
        accelXYZ[0] /= sampleSize;
        accelXYZ[1] /= sampleSize;
        accelXYZ[2] /= sampleSize;

        float magnitude = config::standardize_xyz(accelXYZ); // computes magnitude of the average vector over the {sampleSize} samples in all 3 directions
        /*
            Computes unit vector of the average vector
        */
        normalVectors[0] = accelXYZ[0] / magnitude;
        normalVectors[1] = accelXYZ[1] / magnitude;
        normalVectors[2] = accelXYZ[2] / magnitude;
        return normalVectors; // returns the unit vector of the average 
    }
    
}