#pragma once

#include <Arduino.h>

class IndustrialModbusClient {
public:
    enum Error : uint8_t {
        Ok = 0, NotInitialized = 1, InvalidDevice = 2, InvalidParameter = 3,
        Timeout = 4, BadCrc = 5, WrongDevice = 6, WrongFunction = 7,
        InvalidResponse = 8, Exception = 9, InvalidIndex = 10, BufferTooSmall = 11
    };
    static constexpr uint8_t MaxRegisters = 16;

    explicit IndustrialModbusClient(HardwareSerial& serial) : serial_(serial) {}
    void begin(double baud);
    void setTimeout(double milliseconds);
    void readHolding(double device, double start, double quantity);
    void readInput(double device, double start, double quantity);
    uint16_t unsignedValue(double index);
    int16_t signedValue(double index);
    bool initialized() const { return baud_ != 0; }
    bool readSucceeded() const { return count_ != 0; }
    uint8_t count() const { return count_; }
    uint8_t error() const { return error_; }
    uint8_t exception() const { return exception_; }

private:
    void read(uint8_t function, double device, double start, double quantity);
    Error exchange(uint8_t function, uint8_t device, uint16_t start, uint8_t quantity);
    HardwareSerial& serial_;
    uint32_t baud_ = 0;
    uint16_t timeoutMs_ = 500;
    uint16_t registers_[MaxRegisters] = {};
    uint8_t count_ = 0;
    Error error_ = NotInitialized;
    uint8_t exception_ = 0;
};

extern IndustrialModbusClient industrialModbus;
