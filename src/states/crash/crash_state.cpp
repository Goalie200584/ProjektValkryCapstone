#include "crash_state.h"

#define four_k_hz 4000 // 4000 hz signal 
#define three_k_hz 3000 // 3000 hz signal

//  static makes vars available only in the same file they are declared
static bool isfour_k_hz = false; 
static bool isthree_k_hz = false;

static uint32_t buzzer_start_time;

       
namespace crash{
    void crashState(int lastState){ 
        if (lastState != 4){ // if first loop
            states::updateState(state, state); // set prevState to 4
            buzzer_start_time = millis(); // record when beeping starts 
            tone(buzzerPin, four_k_hz); // starts beeping at 4000 hz
            lastBuzzer = millis(); // updates the last time the buzzer's frequency was switched 
            isfour_k_hz = true; // 4000 hz beep is active
        }
        if (millis() - lastBuzzer >= 500){ // if one frequency has been on for 500 ms or longer
            if (isfour_k_hz){ // if 4000 hz signal is active
                isfour_k_hz = false; // marks 4000 hz signal off
                tone(buzzerPin, three_k_hz); // stops 4000hz signal and runs 3000 hz signal
                isthree_k_hz = true; // marks 3000 hz signal on
            }
            else if (isthree_k_hz){ // if 3000 hz signal is active 
                isthree_k_hz = false; // mark 3000 hz signal as inactive
                tone(buzzerPin, four_k_hz); // stop 3000 hz and starts 4000 hz signal
                isfour_k_hz = true; // marks 4000 hz signal as active
            }
            lastBuzzer = millis(); // updates the last time the buzzer switched 
        }

        if (!digitalRead(cancelPin)){ // if cancel button is pushed; cancel button is active low 
            noTone(buzzerPin); // stop buzzer 
            isfour_k_hz = false; // mark 4000 hz as not running
            isthree_k_hz= false; // mark 3000 hz as not running
            states::updateState(4, 2); // update state from crash back to ride
            return;
        }


        if (millis() - buzzer_start_time >= 2000){ // end of cancel window 
            noTone(buzzerPin); // stop buzzing
            isfour_k_hz = false; // mark 4000 hz as not running
            isthree_k_hz= false; // mark 3000 hz as not running
            /*
                sends notification to app that a crash has occurred
                if phone is not connected the board returns to RIDE and nobody is notified
                looking to change in future models, maybe using some sort of
                LTE system, inspiration is "Walter": https://www.youtube.com/watch?v=6QUVzvhEhu4
            */
            SerialBT.println("CRASH");
            
            /*
                confirmation beep that signal was sent but that doesn't necessarily mean it was received;
                will be continuing to develop a system to give feedback back to board if received
            */
            tone(buzzerPin, four_k_hz);
            delay(500); // wait for 500 ms
            noTone(buzzerPin); // stops buzzer
            states::updateState(4, 2); // updates state to ride 
            return;
        }


        
    }
}
