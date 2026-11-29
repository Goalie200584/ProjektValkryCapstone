#include <Arduino.h>
#line 1 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/arduinoIDECapstone.ino"
//Test Script using ESP32 DEVBOARD
#include <Wire.h>
#include <ISM330DLCSensor.h>
#include <imu_regs.h>
#include <BluetoothSerial.h>
#include <SD.h>
#include <config.h>
#include <crash.h>




#line 13 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/arduinoIDECapstone.ino"
void setup();
#line 51 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/arduinoIDECapstone.ino"
void loop();
#line 13 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/arduinoIDECapstone.ino"
void setup() {
  Serial.begin(115200); 
  Serial.print("\n");

  pinMode(buzzerPin, OUTPUT);
  pinMode(cancelPin, INPUT);
  pinMode(batteryLevelPin, INPUT);
  pinMode(greenBatteryLED, OUTPUT);
  pinMode(orangeBatteryLED, OUTPUT);
  pinMode(redBatteryLED, OUTPUT);

  bus.begin(sdaPin, sclPin);
  bus.setClock(400000);

  AccGyr.begin();
  AccGyr.Enable_X();
  AccGyr.Enable_G();

  if (!imu::setRegister(bus, imu::CNTRL1_XL, imu::ODR_XL_833HZ, imu::FS_XL_16G)) {
    Serial.println("Accel config failed");
  } 

  SerialBT.begin("Projekt Valkry"); // Turns on Bluetooth Serial
  SerialBT.setTimeout(50); // Doesn't wait long if a line has no newline

  if (!SD.begin(5)) { // CS pin = 5
    Serial.println("Card mount failed");
    isSDCard = false;
  }
  else{
    Serial.println("SD Card Mounted");
    isSDCard = true;
    config::initializeSD();
  }

  idx = 0;
}

void loop() {
  batteryVoltage = analogReadMilliVolts(batteryLevelPin) * 2;
  start_time = esp_timer_get_time();
  AccGyr.Get_X_Axes(accelerometer);
  AccGyr.Get_G_Axes(gyroscope);
  end_time = esp_timer_get_time();

  avg_time = start_time + (end_time - start_time) / 2; // avoids overflow as opposed to a direct (start_time + end_time) / 2; averaging scheme
  current_accelerometer = config::standardize_xyz(accelerometer);

  if(batteryVoltage > highBattery){
    digitalWrite(greenBatteryLED, HIGH);
    digitalWrite(orangeBatteryLED, LOW);
    digitalWrite(redBatteryLED, LOW);
    Serial.println("HIGH BATTERY");
  }
  else if (batteryVoltage <= highBattery && batteryVoltage <= lowBattery){
    digitalWrite(greenBatteryLED, LOW);
    digitalWrite(orangeBatteryLED, HIGH);
    digitalWrite(redBatteryLED, LOW);
    Serial.println("MEDIUM BATTERY");
  }
  else if (batteryVoltage < lowBattery){
    digitalWrite(greenBatteryLED, LOW);
    digitalWrite(orangeBatteryLED, LOW);
    digitalWrite(redBatteryLED, HIGH);
    Serial.println("LOW BATTERY");
  }
  else{
    Serial.println("BATTERY LEVEL UNKNOWN");
  }
  if (potentialCrash != 1){
    history_accelerometer[idx] = config::standardize_xyz(accelerometer); // Standardizes acceleration to one vector
    history_gyroscope[idx] = config::standardize_xyz(gyroscope)/1000; // Standardizes gyro to one vector
    history_times[idx] = avg_time; 
  }

  // If potential crash detected i.e. if acceleration value is past threshold 
  if (current_accelerometer >= accel_limit && canCrash){
    Serial.println(current_accelerometer);
    Serial.println("We have exceeded the accel_limit my friend");

    potentialCrash = 1; // Notifies board that a crash may hvae occured 
  

    // Find peak of crash ie. find the highest number of g's exerted on the device
    if (largestAccel < current_accelerometer){
      largestAccel = current_accelerometer;
      largestAccelTime = avg_time;
      largestAccel_idx = crashIDX;
    }

  }
  else if (potentialCrash == 1 && current_accelerometer < accel_limit && canCrash){
    canCrash = false;
  }
  
  /*(history_)
    This portion stores the 5 secs AFTER the suspected crash 
    It stores all the values after the crash to be analyzed by the next portion of the if statement
  */
  if (potentialCrash == 1 && (avg_time - (largestAccelTime)) < 5000000){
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
  else if (potentialCrash == 1 && (avg_time - (largestAccelTime)) >= 5000000){ //If 5 second window after crash is over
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
    }
    else if (crash == 0){
      Serial.println("Crash Did not Occur");
    }
    
    largestAccel = 0;
    largestAccelTime = 0;
    largestAccel_idx = 0;
    crashIDX = 0;
    canCrash = true;
  }

  if (potentialCrash != 1){
    idx++;
  }
  if (idx >= two_second_length){
    idx = 0;
  }
}


  

  


