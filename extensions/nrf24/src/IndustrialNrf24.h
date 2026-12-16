#pragma once

#include <Arduino.h>
#include <RF24.h>

class IndustrialNrf24 {
public:
    void begin(double group);
    void send(const String& text);
    void update();
    bool initialized() const { return ready_; }
    bool hasNewMessage() const { return fresh_; }
    bool txSucceeded() const { return acknowledged_; }
    String message() const { return String(message_); }
    uint8_t error() const { return error_; }

private:
    enum Error : uint8_t {
        Ok, NotInitialized, InvalidGroup, RadioUnavailable,
        InvalidText, NoAcknowledgement, InvalidPayload
    };
    static constexpr uint8_t maxPayload = 32;

    RF24 radio_{9, 10, 4000000};
    char message_[maxPayload + 1]{};
    bool ready_ = false;
    bool fresh_ = false;
    bool acknowledged_ = false;
    Error error_ = Ok;
};

extern IndustrialNrf24 industrialNrf24;
