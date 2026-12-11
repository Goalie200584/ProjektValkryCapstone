#ifndef IMU_REGS_H
#define IMU_REGS_H
#include <Arduino.h>
#include <Wire.h>

/*
    Adapted from AI generated example file
    I extended this to use gyroscope registers as well, and adjusted roughly how ODR and FS are loaded into the registers 
    reviewed and verified against the datasheet by me (Carson Palmer)
    setRegister replaces the example setAccel I generalized it to use any address and bits
    Citation: https://claude.ai, Claude Opus 5.5, 2026, Input: "so if I wanted to have this section in a different straight up C++ file, can you shows me a general way to do it and let me adapt it?"
    comments added in the same chat, on December 9th 2026
    
    IMU changed from ISM330DLC to the LSM6DSL however all code remains identical as the two IMUs have identical register maps (that Projekt Valkry uses) along with 
    identical address and bit layouts
    The ISM330DLC Library (ISM330DLCSensor class) is still used for the same reasons as above
*/

// IMU register addresses and config values (LSM6DSL datasheet DocID028475 Rev 7, register map Table 19, p. 48)
namespace imu{
    constexpr uint8_t ADDR = 0x6A; // 7-bit I2C address with SA0/SDO tied low (§6.3.1, pp. 38-39)

    // Register Address
    constexpr uint8_t CNTRL1_XL = 0x10; // CTRL1_XL register address: accelerometer ODR and full scale (§9.13, p. 60)
    constexpr uint8_t CNTRL2_G = 0x11; // CTRL2_G register address: gyroscope ODR and full scale (§9.14, p. 61)

    constexpr uint8_t ODR_XL_416HZ = 0b0110; // accelerometer output data rate, ODR_XL bits [7:4] of CTRL1_XL
    constexpr uint8_t ODR_XL_833HZ = 0b0111;
    constexpr uint8_t ODR_XL_1660HZ = 0b1000;

    constexpr uint8_t FS_XL_16G = 0b01; // accelerometer full scale, FS_XL bits [3:2] of CTRL1_XL (00 = ±2 g, 01 = ±16 g, 10 = ±4 g, 11 = ±8 g)
    constexpr uint8_t FS_XL_8G = 0b11;
    constexpr uint8_t FS_XL_4G = 0b10;
    constexpr uint8_t FS_XL_2G = 0b00;


    constexpr uint8_t ODR_G_416HZ = 0b0110; // gyroscope output data rate, ODR_G bits [7:4] of CTRL2_G (Tables 53-55, p. 61)
    constexpr uint8_t ODR_G_833HZ = 0b0111;
    constexpr uint8_t ODR_G_1660HZ = 0b1000;

    constexpr uint8_t FS_G_500 = 0b01; // gyroscope full scale, FS_G bits [3:2] of CTRL2_G in dps (00 = 250, 01 = 500, 10 = 1000, 11 = 2000)
    constexpr uint8_t FS_G_1000 = 0b10;
    constexpr uint8_t FS_G_2000 = 0b11;

    constexpr uint8_t XL_ODR833HZ_FS16G = (ODR_XL_833HZ << 4) | (FS_XL_16G << 2); // CTRL1_XL value: 833 Hz, ±16 g; ODR shifted into bits [7:4], FS into bits [3:2] = 0x74
    constexpr uint8_t G_ODR833HZ_FS2000DPS = (ODR_G_833HZ << 4) | (FS_G_2000 << 2); // CTRL2_G value: 833 Hz, ±2000 dps; same bit layout = 0x7C

    bool writeReg(TwoWire &bus, uint8_t reg, uint8_t value); // writes one byte to an IMU register; returns true on success
    bool readReg(TwoWire &bus, uint8_t reg, uint8_t &value); // reads one byte from an IMU register into value; returns true on success
    bool setRegister(TwoWire &bus, uint8_t writeAddress, uint8_t value); // writes value to a register and reads it back to confirm; returns true if they match
}

#endif