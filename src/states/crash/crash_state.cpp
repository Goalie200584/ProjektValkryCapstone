#include "crash_state.h"

#define four_k_hz = 4000
#define three_k_hz = 3000

bool isTone = false;
bool isfour_k_hz = false;
bool isthree_k_hz = false;

uint32_t start_time;

       
namespace crash{
    void crashState(int lastState){
        if (lastState != 4){
            start_time == milis();
            tone(buzzerPin, four_k_hz);
            isfour_k_hz = true;
            isTone == true;
        }
        digitalWrite(buzzerPin, HIGH);
        if (millis() - lastBuzzer >= 500){
            if (isfour_k_hz){
                isfour_k_hz = false;
                tone(buzzerPin, three_k_hz);
                isthree_k_hz = true;
            }
            else if (isthree_k_hz){
                isthree_k_hz= false;
                tone(buzzerPin, four_k_hz);
            }
            lastBuzzer = millis();
        }

        if (digitalread(cancelPin)){
            states::updateState(4, 2);
            return;
        }

        if (millis() - start_time >= 2000){
            Serial.println("Crash Occured!");
            SerialBT.println("CRASH");
            tone(buzzerPin, 4000);
            delay(500);
            noTone(buzzerPin);
            states::updateState(4, 2);
            return;
        }


        
    }
}
