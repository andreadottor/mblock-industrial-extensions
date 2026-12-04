#pragma once

#include <cstdint>

constexpr int MSBFIRST = 1;
constexpr int SPI_MODE0 = 0;

class SPISettings {
public:
    SPISettings(uint32_t, int, int) {}
};

class SPIClass {
public:
    void begin() {}
    void end() {}
    void beginTransaction(SPISettings) { hasAddress = false; }
    void endTransaction() {}
    uint8_t transfer(uint8_t value) {
        if (!hasAddress) {
            address = value;
            hasAddress = true;
            return 0;
        }
        const uint8_t index = address & 0x7f;
        const bool writing = (address & 0x80) != 0;
        if (index == 0) { // RX and TX share a FIFO with an auto-incrementing pointer.
            uint8_t& byte = fifo[registers[0x0d]++];
            if (writing) {
                byte = value;
            }
            return byte;
        }
        if (!writing) {
            return registers[index];
        }
        if (index == 0x12) { // SX127x IRQ flags clear on write-one.
            registers[index] &= ~value;
        } else if (index == 0x01 && value == 0x83) {
            registers[0x01] = 0x81; // Complete TX immediately and return to standby.
            registers[0x12] |= 0x08; // TX_DONE leaves other flags untouched.
        } else {
            registers[index] = value;
        }
        return 0;
    }

    uint8_t registers[128] = {};
    uint8_t fifo[256] = {};

private:
    uint8_t address = 0;
    bool hasAddress = false;
};

extern SPIClass SPI;
