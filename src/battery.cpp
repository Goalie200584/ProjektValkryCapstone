#include "battery.h"

namespace battery{
    void check_battery(){
        int battery_level;
        batteryVoltage = analogReadMilliVolts(batteryLevelPin) * 2; // multiplies battery level by 2 - input is through an equal voltage divider 
        if(batteryVoltage > highBattery){ // if battery is high above the threshold
            battery_level = 3;
        }
        else if (batteryVoltage <= highBattery && batteryVoltage > lowBattery){ // battery is in between thresholds
            battery_level = 2;
        }
        else if (batteryVoltage <= lowBattery && batteryVoltage > deadBattery){ // battery is low
            battery_level = 1;
        }
        else{
            battery_level = 0;
        }
        set_light(battery_level);
        if (battery_level == 0){ // battery is critical, triggers critical shutdown
            CRITICAL_SHUTDOWN = 1;
        }

    }
    void set_light(int level){ // sets battery LED to display battery level
        switch(level){
            case 0: // critical shutdown
                digitalWrite(greenBatteryLED, LOW);
                digitalWrite(orangeBatteryLED, LOW);
                digitalWrite(redBatteryLED, LOW);
                break;
            case 1: // low battery
                digitalWrite(greenBatteryLED, LOW);
                digitalWrite(orangeBatteryLED, LOW);
                digitalWrite(redBatteryLED, HIGH);
                break;
            case 2: // medium battery
                digitalWrite(greenBatteryLED, LOW);
                digitalWrite(orangeBatteryLED, HIGH);
                digitalWrite(redBatteryLED, LOW);
                break;
            case 3: // high battery 
                digitalWrite(greenBatteryLED, HIGH);
                digitalWrite(orangeBatteryLED, LOW);
                digitalWrite(redBatteryLED, LOW);
                break;
                
        }
    }
}