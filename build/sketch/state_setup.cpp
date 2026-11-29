#line 1 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/state_setup.cpp"
#include "state_setup.h"

namespace states{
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
    }

    void rideSetup(){

        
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
    }

    void potentialCrashSetup(){

    }

    void potentialCrashState(bool changeState){
        if (changeState){
            Serial.println("Entered Into potentialCrash State");
            potentialCrashSetup();
        }
    }  
   
}