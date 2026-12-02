#include "crash_state.h"

namespace crash{
    void crashState(int lastState){
        Serial.println("Crash Occured!");
        SerialBT.println("CRASH");
        tone(buzzerPin, 4000);
        delay(1000);
        noTone(buzzerPin);
        states::updateState(4, 2);
    }
}
