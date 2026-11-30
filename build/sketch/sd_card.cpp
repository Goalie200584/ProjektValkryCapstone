#line 1 "/home/linuxhacker/Desktop/ProjektValkryCapstone/arduinoIDECapstone/sd_card.cpp"
#include "sd_card.h"


bool reading = false;
bool writing = false;
int dataIDX = 0;
String filename = "data";
String new_filename;

namespace sd_card{ 
    int file_number = 0;

    void readingsSwitch(){
        if (!SerialBT.available()) return;

        String cmd = SerialBT.readStringUntil('\n');
        cmd.trim(); // strip \r and \n 
        cmd.toLowerCase(); // turns to lower case

        if (cmd == "start"){
            reading = true;
            writing = false;
            new_filename = "/" + filename + (String)file_number + ".txt";
            file_number++;
            File file = SD.open(new_filename, FILE_WRITE);
            file.close();
        }
        
        else if (cmd == "stop"){
            reading = false;
            writing = true;
        }
    }

    void writeToSD(int count){
        SerialBT.println("ENTERED WRITE");
        
        File file = SD.open(new_filename, FILE_APPEND);
        for (int k = 0; k < count; k++){
            file.printf("%d,%d,%lu\n", crash_accelerometer[k], crash_gyroscope[k], (unsigned long)crash_times[k]);
        }
        file.close();
    }

    int identify_files(){
        int current_file_number = -1;
        File root = SD.open("/");
        File entry = root.openNextFile();

        

        while(entry){
            String name = entry.name();     
            if (name.startsWith("/")) name = name.substring(1);      
            int dot = name.indexOf('.');          
            String base = name.substring(0, dot); 
            if (base.substring(0, 4) == filename){
            current_file_number = base.substring(4).toInt() + 1;  
            if (current_file_number > file_number){
                file_number = current_file_number;
            }
            }
            
            Serial.println(entry.name());
            entry.close();
            entry = root.openNextFile();
        }
        root.close();
        return file_number;
    }

    void crash_data_to_SD( // Writes crash data to SD card from memory 
        int16_t history_accel[two_second_length], int16_t history_gyro[two_second_length], uint32_t hisory_times[two_second_length],
        int16_t accel[five_second_length], int16_t gyro[five_second_length], uint32_t times[five_second_length]
    ){

            if (!isSDCard){
            return;
            }
            File file = SD.open(crashFile, FILE_WRITE);
            file.println("accelerometer(mg's),gyroscope(dps),time(us)");

            for (int k = 0; k < two_second_length; k++){
            int slot = (idx + 1 + k) % two_second_length;
            file.print(history_accelerometer[slot]);
            file.print(",");
            file.print(history_gyroscope[slot]);
            file.print(",");
            file.println(history_times[slot]);
            }

            for(i = 0; i < crashIDX; i++){
            file.print(accel[i]);
            file.print(",");
            file.print(gyro[i]);
            file.print(",");
            file.println(times[i]);
            }

            file.close();
        }
   

}