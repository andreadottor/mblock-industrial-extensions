#include "IndustrialNrf24.h"

#include <string.h>

IndustrialNrf24 industrialNrf24;

void IndustrialNrf24::begin(double group) {
    if (!(group >= 1 && group <= 16) || group != static_cast<uint8_t>(group)) {
        error_ = InvalidGroup;
        return;
    }
    ready_ = fresh_ = acknowledged_ = false;
    message_[0] = '\0';
    if (!radio_.begin() || !radio_.setDataRate(RF24_1MBPS)) {
        error_ = RadioUnavailable;
        return;
    }
    const auto number = static_cast<uint8_t>(group);
    const uint8_t address[] = {'m', 'B', '2', '4', number};
    radio_.setChannel(5 + (number - 1) * 4);
    radio_.setPALevel(RF24_PA_MIN);
    radio_.setCRCLength(RF24_CRC_16);
    radio_.setAutoAck(true);
    radio_.setRetries(5, 5);
    radio_.enableDynamicPayloads();
    radio_.openWritingPipe(address);
    radio_.openReadingPipe(1, address);
    radio_.startListening();
    ready_ = true;
    error_ = Ok;
}

void IndustrialNrf24::send(const String& text) {
    acknowledged_ = false;
    if (!ready_) {
        error_ = NotInitialized;
        return;
    }
    const auto length = text.length();
    if (length == 0 || length > maxPayload || memchr(text.c_str(), '\0', length)) {
        error_ = InvalidText;
        return;
    }

    radio_.stopListening();
    acknowledged_ = radio_.write(text.c_str(), length);
    radio_.startListening();
    error_ = acknowledged_ ? Ok : NoAcknowledgement;
}

void IndustrialNrf24::update() {
    fresh_ = false;
    if (!ready_) {
        error_ = NotInitialized;
        return;
    }
    if (!radio_.available()) {
        return;
    }

    const uint8_t length = radio_.getDynamicPayloadSize();
    if (length == 0 || length > maxPayload) {
        radio_.flush_rx();
        error_ = InvalidPayload;
        return;
    }
    char payload[maxPayload];
    radio_.read(payload, length);
    if (memchr(payload, '\0', length)) {
        error_ = InvalidPayload;
        return;
    }
    memcpy(message_, payload, length);
    message_[length] = '\0';
    fresh_ = true;
    error_ = Ok;
}
