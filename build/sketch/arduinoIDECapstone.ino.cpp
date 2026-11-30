#include <Arduino.h>
#line 1 "/home/linuxhacker/Desktop/ProjektValkryCapstone/arduinoIDECapstone/arduinoIDECapstone.ino"
//Test Script using ESP32 DEVBOARD
#include <Wire.h>
#include <ISM330DLCSensor.h>
#include <BluetoothSerial.h>
#include <SD.h>
#include "imu_regs.h"
#include "config.h"
#include "crash.h"
#include "battery.h"
#include "state_setup.h"

#line 12 "/home/linuxhacker/Desktop/ProjektValkryCapstone/arduinoIDECapstone/arduinoIDECapstone.ino"
void setup();
#line 41 "/home/linuxhacker/Desktop/ProjektValkryCapstone/arduinoIDECapstone/arduinoIDECapstone.ino"
void loop();
#line 12 "/home/linuxhacker/Desktop/ProjektValkryCapstone/arduinoIDECapstone/arduinoIDECapstone.ino"
void setup(){
  Serial.begin(115200);
  Serial.println();
  bus.begin(sdaPin, sclPin);
  bus.setClock(400000);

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
  changeState = true;

  if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT0){
    config::buttonDecision();
  }

}

void loop(){
  if (CRITICAL_SHUTDOWN){
    // send notif to phone, that devcie is shutting down, due to battery drain
    state = 0;
  }
  if (state == 0 || state == 1){
    digitalWrite(rideLED, LOW);
  }
  
  
  switch (state){
    case(0):
      states::sleepState();
      break;
    case(1):
      states::dataState(prevState);
      break;
    case(2):
      states::rideState(prevState);
      break;
    case(3):
      states::potentialCrashState(prevState);
      break;
  }
}
