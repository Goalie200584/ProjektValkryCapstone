#include <Wire.h>
#include <ISM330DLCSensor.h>
#include <BluetoothSerial.h>
#include <SD.h>
#include <Preferences.h>
#include "./src/imu_regs.h"
#include "./src/battery.h"
#include "./src/config.h"
#include "./src/states/potentialCrash/crash_detection.h"
#include "./src/states/sleep/sleep_state.h"
#include "./src/states/data/data_state.h"
#include "./src/states/ride/ride_state.h"
#include "./src/states/potentialCrash/potentialCrash_state.h"
#include "./src/states/crash/crash_state.h"

void setup(){
    Serial.begin(115200); // Starts Serial
    Serial.println(); // prints empty line
    bus.begin(sdaPin, sclPin); // starts I2C bus 
    bus.setClock(400000); // sets I2C clock

    prefs.begin("valkry", false); // starts preferences storage container
    accel_limit = prefs.getInt("Threshold", 9000); // grabs the previously defined acceleration threshold from storage, if not found, default of 9000

    gpio_hold_dis((gpio_num_t)SENSOR_PWR_PIN); // Releases the hold on sensor VCC pin, returns back to powered on state 

    /*
        GPIO inits
    */
    pinMode(SENSOR_PWR_PIN, OUTPUT);
    pinMode(buzzerPin, OUTPUT);
    pinMode(cancelPin, INPUT);
    pinMode(batteryLevelPin, INPUT);
    pinMode(greenBatteryLED, OUTPUT);
    pinMode(orangeBatteryLED, OUTPUT);
    pinMode(redBatteryLED, OUTPUT);
    pinMode(connLED, OUTPUT);
    pinMode(rideLED, OUTPUT);
    
    lastBatteryCheck = millis(); // sets time of last battery check 
    battery::check_battery(); // checks battery voltage level & sets battery LEDs
    esp_sleep_enable_ext0_wakeup((gpio_num_t)cancelPin, 0); // sets cancelPin gpio to wake up ESP from deepsleep

    state = 0; // indicates state SLEEP; default state unless otherwise chosen by buttonDecision()
    
    

    if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT0){ // if cancel button pushed while esp is in deepsleep
        states::buttonDecision(); // decide which state to go to next, again, default of sleep state 
    }
    states::updateState(0,2); // for JTAG debugging, starts in ride mode
}

void loop(){
    if (CRITICAL_SHUTDOWN){ // if battery voltage critically low (< 3v)
        // send notification to phone, that device is shutting down, due to battery drain
        if (SerialBT.hasClient()){ // if Bluetooth has device connected
            SerialBT.println("BATTERY LOW"); // send bluetooth notification to tell app device is shutting down
            delay(500); // short delay to allow message to transmit properly
        }
        states::updateState(0,0); // marks state to update to sleep 
    }
    if (state == 0 || state == 1){ // if state is sleep or data 
        digitalWrite(rideLED, LOW); // turn ride LED off
    }
    if (SerialBT.hasClient()){ // if bluetooth app is connected 
        digitalWrite(connLED, HIGH); // turn conection LED green 
    }
    else { // if not connected via bluetooth
        digitalWrite(connLED, LOW); // turn connection LED red
    }
    /* 
        Checks if variable isConnected to false, if it is false, we know that in the previous loop,
        the bluetooth was not connected, therefore, if bluetooth is now connected and
        isConnected is false, we know that the device was only just connected to app, 
        if isConnected was not there, we would never know WHEN the app connects or disconnects 
    */
    if (!isConnected && SerialBT.hasClient()){
        isConnected = true; // set to true 
        SerialBT.print("STARTUP:THRESHOLD:"); // Tell bluetooth device, the next thing that comes will be the threshold value
        SerialBT.println(accel_limit/1000); // send threshold value right after
    }
    else if (isConnected && !SerialBT.hasClient()){
        isConnected = false; // sets to false
    }

    switch (state){ // chooses which state to run next 
        case(0): // if state == 0
            sleeps::sleepState(); // run sleep state 
            break; // break out of case statement
        case(1):
            data::dataState(prevState); // run data state 
            break; // break out of case statement
        case(2):
            ride::rideState(prevState); // run ride state 
            break; // break out of case statement
        case(3):
            potentialCrash::potentialCrashState(prevState); // run potentialCrash state 
            break; // break out of case statement
        case(4):
            crash::crashState(prevState); // run crash state
            break; // break out of case statement
    }
}