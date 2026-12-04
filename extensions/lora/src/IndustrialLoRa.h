#pragma once

#include <Arduino.h>
#include <LoRa.h>

class IndustrialLoRaRadio {
public:
    enum Error : uint8_t {
        Ok = 0, NotInitialized = 1, InvalidParameter = 2, PinChangeWhileActive = 3,
        InitFailed = 4, EmptyMessage = 5, MessageTooLong = 6, TxFailed = 7,
        TxTimeout = 8, InvalidMessage = 9
    };
    static constexpr uint8_t MaxMessage = 64;

    explicit IndustrialLoRaRadio(LoRaClass& radio) : radio_(radio) {}
    void configurePins(double chipSelect, double reset, double dio0);
    void begin(double frequencyMhz);
    void setPower(double dbm);
    void setSpreadingFactor(double factor);
    void setBandwidth(double kilohertz);
    void setSyncWord(double word);
    void send(const char* text);
    void send(const String& text);
    void update();
    bool initialized() const { return initialized_; }
    bool hasNewMessage() const { return fresh_; }
    bool txSucceeded() const { return txSucceeded_; }
    const char* message() const { return message_; }
    uint8_t messageByte(double index) const;
    uint8_t length() const { return length_; }
    int rssi() const { return rssi_; }
    float snr() const { return snr_; }
    uint8_t error() const { return error_; }

private:
    void sendBytes(const char* text, size_t length);
    LoRaClass& radio_;
    long frequency_ = 868300000;
    long bandwidth_ = 125000;
    uint8_t power_ = 10;
    uint8_t spreadingFactor_ = 7;
    uint8_t syncWord_ = 0x12;
    int8_t cs_ = 10;
    int8_t reset_ = 9;
    int8_t dio0_ = -1;
    char message_[MaxMessage + 1] = {};
    uint8_t length_ = 0;
    int rssi_ = 0;
    float snr_ = 0;
    Error error_ = NotInitialized;
    bool initialized_ = false;
    bool fresh_ = false;
    bool txSucceeded_ = false;
};

extern IndustrialLoRaRadio industrialLoRa;
