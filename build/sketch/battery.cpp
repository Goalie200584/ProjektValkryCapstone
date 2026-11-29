#line 1 "/home/carsonpalmer/Desktop/ProjektValkryCapstone/arduinoIDECapstone/battery.cpp"
#include "battery.h"

namespace battery{
    void check_battery(){
        int battery_level;
        batteryVoltage = analogReadMilliVolts(batteryLevelPin) * 2;
        if(batteryVoltage > highBattery){
            battery_level = 3;
        }
        else if (batteryVoltage <= highBattery && batteryVoltage > lowBattery){
            battery_level = 2;
        }
        else if (batteryVoltage <= lowBattery && batteryVoltage > deadBattery){
            battery_level = 1;
        }
        else{
            battery_level = 0;
        }
        set_light(battery_level);
        if (battery_level == 0){
            CRITICAL_SHUTDOWN = 1;
        }

    }
    void set_light(int level){
        switch(level){
            case 0:
                digitalWrite(greenBatteryLED, LOW);
                digitalWrite(orangeBatteryLED, LOW);
                digitalWrite(redBatteryLED, LOW);
                break;
            case 1:
                digitalWrite(greenBatteryLED, LOW);
                digitalWrite(orangeBatteryLED, LOW);
                digitalWrite(redBatteryLED, HIGH);
                break;
            case 2:
                digitalWrite(greenBatteryLED, LOW);
                digitalWrite(orangeBatteryLED, HIGH);
                digitalWrite(redBatteryLED, LOW);
                break;
            case 3:
                digitalWrite(greenBatteryLED, HIGH);
                digitalWrite(orangeBatteryLED, LOW);
                digitalWrite(redBatteryLED, LOW);
                break;
                
        }
    }
}