#include "crash_state.h"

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
       
namespace crash{
    void crashState(int lastState){
        Serial.println("Crash Occured!");
        SerialBT.println("CRASH");
        tone(buzzerPin, 4000);
        delay(500);
        noTone(buzzerPin);
        states::updateState(4, 2);
    }
}
