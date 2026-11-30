#line 1 "/home/linuxhacker/Desktop/ProjektValkryCapstone/imu_regs.h"
#ifndef IMU_REGS_H
#define IMU_REGS_H
#include <Arduino.h>
#include <Wire.h>

namespace imu{
    constexpr uint8_t ADDR = 0x6A;

    // Register Address
    constexpr uint8_t CNTRL1_XL = 0x10; // base address for whole reg
    constexpr uint8_t CNTRL1_XL_FS_XL_1 = 0x0C; 
    constexpr uint8_t CNTRL2_G = 0x11;

    constexpr uint8_t ODR_XL_416HZ = 0b0110;
    constexpr uint8_t ODR_XL_833HZ = 0b0111;
    constexpr uint8_t ODR_XL_1660HZ = 0b1000;

    constexpr uint8_t FS_XL_16G = 0b01; 
    constexpr uint8_t FS_XL_8G = 0b11;
    constexpr uint8_t FS_XL_4G = 0b10;
    constexpr uint8_t FS_XL_2G = 0b00;


    constexpr uint8_t ODR_G_416HZ = 0b0110;
    constexpr uint8_t ODR_G_833HZ = 0b0111;
    constexpr uint8_t ODR_G_1660HZ = 0b1000;

    constexpr uint8_t FS_G_500 = 0b01;
    constexpr uint8_t FS_G_1000 = 0b10;
    constexpr uint8_t FS_G_2000 = 0b11;

    constexpr uint8_t XL_ODR833HZ_FS16G = (ODR_XL_833HZ << 4) | (FS_XL_16G << 2); 
    constexpr uint8_t G_ODR833HZ_FS2000DPS = (ODR_G_833HZ << 4) | (FS_G_2000 << 2);

    bool writeReg(TwoWire &bus, uint8_t reg, uint8_t value);
    bool readReg(TwoWire &bus, uint8_t reg, uint8_t &value);
    bool setRegister(TwoWire &bus, uint8_t writeAddress, uint8_t value);
}

#endif