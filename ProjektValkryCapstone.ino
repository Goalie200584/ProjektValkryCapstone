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
#include "./src/simulation/simulate_crash.h"

void setup(){
  Serial.begin(115200);
  Serial.println();
  bus.begin(sdaPin, sclPin);
  bus.setClock(400000);

  prefs.begin("valkry", false);
  accel_limit = prefs.getInt("Threshold", 9000);

  gpio_hold_dis((gpio_num_t)SENSOR_PWR_PIN); // Restores power to sensors

  pinMode(SENSOR_PWR_PIN, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(cancelPin, INPUT);
  pinMode(batteryLevelPin, INPUT);
  pinMode(greenBatteryLED, OUTPUT);
  pinMode(orangeBatteryLED, OUTPUT);
  pinMode(redBatteryLED, OUTPUT);
  pinMode(connLED, OUTPUT);
  pinMode(rideLED, OUTPUT);
  
  lastBatteryCheck = millis();
  battery::check_battery();
  esp_sleep_enable_ext0_wakeup((gpio_num_t)cancelPin, 0);

  state = 0; // indicates state SLEEP
  
  

  if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT0){
    states::buttonDecision();
  }
  if (simLock){
    simulation::setupSimulation();
  }
}

void loop(){
  if (CRITICAL_SHUTDOWN){
    // send notification to phone, that device is shutting down, due to battery drain
    if (SerialBT.hasClient()){
      SerialBT.println("BATTERY LOW");
      delay(500);
    }
    states::updateState(0,0);
  }
  if (state == 0 || state == 1){
    digitalWrite(rideLED, LOW);
  }
  if (SerialBT.hasClient()){
    digitalWrite(connLED, HIGH);
  }
  else {
    digitalWrite(connLED, LOW);
  }
  if (!isConnected && SerialBT.hasClient()){
    isConnected = true;
    SerialBT.print("STARTUP:THRESHOLD:");
    SerialBT.println(accel_limit/1000);
  }
  else if (isConnected && !SerialBT.hasClient()){
    isConnected = false;
  }

  switch (state){
    case(0):
      sleeps::sleepState();
      break;
    case(1):
      data::dataState(prevState);
      break;
    case(2):
      ride::rideState(prevState, simLock);
      break;
    case(3):
      potentialCrash::potentialCrashState(prevState);
      break;
    case(4):
      crash::crashState(prevState);
      break;
  }
}