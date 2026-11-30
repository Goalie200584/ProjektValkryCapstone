#line 1 "/home/linuxhacker/Desktop/ProjektValkryCapstone/state_setup.cpp"
#include "state_setup.h"
static uint32_t ledTime;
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




    void sleepState(){ // Runs when state = 0 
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


    void dataState(int lastState){ // runs on a loop if state = 1
        if (lastState != 1){ // if state changed
            while(digitalRead(cancelPin) == 0){
                delay(10);
            }
            Serial.println("Entered Into Data State");
            config::updateState(state, state);
            if (!SD.begin(CS_PIN)) {
                Serial.println("Card mount failed"); 
                isSDCard = false;
                config::updateState(1, 0);
            }
            else{
                Serial.println("SD Card Mounted");
                isSDCard = true;
                config::initializeSD(isSDCard);
            }
            if (lastState == 0){
                startBluetooth();
                commonSetupTasks();  
            }
        }
        
        if (digitalRead(cancelPin) == 0){
            config::updateState(1, 0);
        }

        sd_card::readingsSwitch();
        commonLoopTasks();

        if (reading){
            crash_accelerometer[dataIDX] = current_accelerometer;
            crash_gyroscope[dataIDX] = current_gyroscope;
            crash_times[dataIDX] = avg_time;
            dataIDX++;

            if (dataIDX >= five_second_length){ // buffer full, flush it
                sd_card::writeToSD(dataIDX);
                dataIDX = 0;
                SerialBT.println("Writing to SD Card");
            }
        }
        else if (writing){ // "stop" was received, flush whatever is left
            sd_card::writeToSD(dataIDX);
            dataIDX = 0;
            writing = false;
            SerialBT.println("Writing to SD Card Finished");
        }

        idx++;

        if (idx >= 50){
            idx = 0;
        }
        
    }


    void rideState(int lastState){ // runs on a loop if state = 2
        if (lastState != 2){ // if states changed
            while(digitalRead(cancelPin) == 0){
                delay(10);
            }

            Serial.println("Entered Into Ride State");
            config::updateState(state, state);

            if (lastState == 0){
                startBluetooth();
                commonSetupTasks();      
            }
            digitalWrite(rideLED, HIGH);
            idx = 0;
        }


        if (idx >= two_second_length){
            idx = 0;
        }

        if (digitalRead(cancelPin) == 0){
            config::updateState(2, 0);
        }

        commonLoopTasks();

        history_accelerometer[idx] = current_accelerometer; // Standardizes acceleration to one vector
        history_gyroscope[idx] = current_gyroscope; // Standardizes gyro to one vector
        history_times[idx] = avg_time; 

        if (current_accelerometer >= accel_limit && canCrash){
            Serial.println(current_accelerometer);
            Serial.println("We have exceeded the accel_limit my friend");
            if (largestAccel < current_accelerometer){
                largestAccel = current_accelerometer;
                largestAccelTime = avg_time;
                largestAccel_idx = crashIDX;
            }
            config::updateState(2, 3);
        }
        else {
            idx++;
        }
    }



    void potentialCrashState(int lastState){
        if (lastState != 3){
            Serial.println("Entered Into potentialCrash State");
            config::updateState(state, state);
            digitalWrite(rideLED, !digitalRead(rideLED));
            ledTime = millis();
        }

        if (ledTime != 0 && millis() - ledTime >= 500){
            digitalWrite(rideLED, !digitalRead(rideLED));
            ledTime = 0;
        }

        commonLoopTasks();
        if (current_accelerometer > accel_limit && canCrash){
            Serial.println(current_accelerometer);
            Serial.println("We have exceeded the accel limit my friend");
            if (largestAccel < current_accelerometer){
                largestAccel = current_accelerometer;
                largestAccelTime = avg_time;
                largestAccel_idx = crashIDX;
            }
        }
        else if (current_accelerometer < accel_limit && canCrash){
            canCrash = false;
        }

        if (avg_time - (largestAccelTime) < 5000000){
            if (!(crashIDX > five_second_length - 1)){
                crash_accelerometer[crashIDX] = config::standardize_xyz(accelerometer); // Standardizes acceleration to one vector
                crash_gyroscope[crashIDX] = config::standardize_xyz(gyroscope)/1000; // Standardizes gyro to one vector
                crash_times[crashIDX] = avg_time;
                crashIDX++;
            }
        }    
        /*DECISION PART OF THE CRASH TEST
            This if statement is after the 5 seconds of a potential crash
            this is where we analyze data from it, and determine if it is a crash or not 
        */


        /*
            - Needs to identify which axis is down BEFORE the crash happens so that we can distinguish between somehow who simply 
            stopped on a trail, vs someone who crashed then the bike stopped 
            - Needs to measure the amount of acceleration AFTER the potentialCrash happens; if there is one or two large but less 
            than the original value spikes then it s most likely a crash
            - Needs to combine the detection from the one or two accelerations with gyro data, if a crash, the gyro will often be 
            large and quick twists from the bike 
        */

        else if (avg_time - (largestAccelTime) >= 5000000){ //If 5 second window after crash is over
            // config::crash_data_to_SD(history_accelerometer, history_gyroscope, history_times, crash_accelerometer, crash_gyroscope, crash_times); // Writes 5 secs after crash and 2 secs before to SD card
            Serial.println("Determining if Crash Occured");
            potentialCrash = 0;
            crash = crash_detection::detectCrash(
                history_accelerometer, history_gyroscope, history_times, 
                crash_accelerometer, crash_gyroscope, crash_times, 
                largestAccel_idx, crashIDX
            );
            if (crash == 1){
                Serial.println("Crash Occured!");
                tone(buzzerPin, 4000);
                delay(1000);
                noTone(buzzerPin);
                // Send notification
            }
            else if (crash == 0){
                Serial.println("Crash Did not Occur");
            }
            
            largestAccel = 0;
            largestAccelTime = 0;
            largestAccel_idx = 0;
            crashIDX = 0;
            canCrash = true;
            config::updateState(3, 2);
        }
        
    }  

    void crashSetup(){

    }
    void crashState(){

    }
   
}