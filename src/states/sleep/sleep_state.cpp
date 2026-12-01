#include "sleep_state.h"
namespace sleeps{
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
}