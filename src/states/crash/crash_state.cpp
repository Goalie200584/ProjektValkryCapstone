#include "crash_state.h"

#define four_k_hz 4000
#define three_k_hz 3000

bool isTone = false;
bool isfour_k_hz = false;
bool isthree_k_hz = false;

uint32_t buzzer_start_time;

       
namespace crash{
    void crashState(int lastState){
        if (lastState != 4){
            states::updateState(state, state);
            buzzer_start_time = millis();
            tone(buzzerPin, four_k_hz);
            lastBuzzer = millis();
            isfour_k_hz = true;
            isTone = true;
        }
        if (millis() - lastBuzzer >= 500){
            if (isfour_k_hz){
                isfour_k_hz = false;
                tone(buzzerPin, three_k_hz);
                isthree_k_hz = true;
            }
            else if (isthree_k_hz){
                isthree_k_hz= false;
                tone(buzzerPin, four_k_hz);
                isfour_k_hz = true;
            }
            lastBuzzer = millis();
        }

        if (!digitalRead(cancelPin)){
            noTone(buzzerPin);
            isfour_k_hz = false;
            isthree_k_hz= false;
            isTone = false;
            states::updateState(4, 2);
            return;
        }


        if (millis() - buzzer_start_time >= 2000){
            noTone(buzzerPin);
            isfour_k_hz = false;
            isthree_k_hz= false;
            isTone = false;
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
