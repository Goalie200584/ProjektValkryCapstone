#include "imu_regs.h"

/*
    Base code adapted from an AI-generated example; comments added with AI assistance. Comments added in the same chat on December 9th 2026
    See the citation in imu_regs.h.
*/

namespace imu {

    // Writes one byte to an IMU register; returns true if the IMU acknowledged every byte
    bool writeReg(TwoWire &bus, uint8_t reg, uint8_t value) {
        bus.beginTransmission(ADDR);         // starts an I2C write to the IMU at 0x6A (bytes are buffered, nothing is sent yet)
        bus.write(reg);                      // first byte: the register address to write to
        bus.write(value);                    // second byte: the value to store in that register
        return bus.endTransmission() == 0;   // sends the buffered bytes followed by a STOP; 0 = success
    }

    // Reads one byte from an IMU register into value; returns true on success
    bool readReg(TwoWire &bus, uint8_t reg, uint8_t &value) {
        bus.beginTransmission(ADDR);         // selects which register to read by writing its address
        bus.write(reg);
        if (bus.endTransmission(false) != 0) return false;          // false = repeated START instead of STOP, so the bus stays claimed and the read below comes from the selected register
        if (bus.requestFrom(ADDR, (uint8_t)1) != 1) return false;   // reads 1 byte; returns how many bytes arrived, so anything other than 1 is a failure
        value = bus.read();                  // takes the received byte out of the Wire buffer into the caller's variable (passed by reference)
        return true;
    }

    // Writes a value to a register, reads it back, and returns true only if they match
    bool setRegister(TwoWire &bus, uint8_t writeAddress, uint8_t value) {
        if (!writeReg(bus, writeAddress, value)) return false;      // stops early if the write wasn't acknowledged

        uint8_t check = 0;
        if (!readReg(bus, writeAddress, check)) return false;       // reads the same register back into check

        return check == value;               // true only if the register now holds exactly what was written
    }

}