#include "sleep_state.h"
namespace sleeps{
    void sleepState(){ // Runs when state = 0 
        /*
            If cancel button is pressed, don't do anything while it is, this is so that the ESP doesnt get put into sleep mode
            WHILE the button is pressed if it does, it comes straight back out of sleep mode, since the pin that wakes it is pushed
        */
        while(digitalRead(cancelPin) == 0){
            delay(10);
        }
        
        // if (SerialBT.available()){ // if app connected
        //     SerialBT.println("Entering deep sleep..."); // FOR LATER USE WHEN APP IS RUNNING, SEND NOTIFICATION IF CONNECTED
        //     SerialBT.flush(); // flushes bluetooth serial
        // }

        digitalWrite(SENSOR_PWR_PIN, HIGH); // Cuts power to sensors
        gpio_hold_en((gpio_num_t)SENSOR_PWR_PIN); // holds sensor vcc gpio pin to high
        Serial.flush(); // flushes Serial data 
        esp_deep_sleep_start(); // puts ESP into deepsleep
    }
}