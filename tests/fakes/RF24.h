#pragma once

#include <Arduino.h>
#include <algorithm>
#include <cassert>

enum { RF24_1MBPS, RF24_PA_MIN, RF24_CRC_16 };

struct FakeRadio {
    bool connected = true;
    bool ack = true;
    bool listening = false;
    bool pending = false;
    uint8_t channel = 0;
    std::vector<uint8_t> address, sent, incoming;
};

extern FakeRadio fakeRadio;

class RF24 {
public:
    RF24(uint8_t ce, uint8_t csn, uint32_t speed) {
        assert(ce == 9 && csn == 10 && speed == 4000000);
    }
    bool begin() {
        fakeRadio.pending = fakeRadio.listening = false;
        return fakeRadio.connected;
    }
    bool setDataRate(uint8_t rate) { return rate == RF24_1MBPS; }
    void setChannel(uint8_t channel) { fakeRadio.channel = channel; }
    void setPALevel(uint8_t level) { assert(level == RF24_PA_MIN); }
    void setCRCLength(uint8_t length) { assert(length == RF24_CRC_16); }
    void setAutoAck(bool enabled) { assert(enabled); }
    void setRetries(uint8_t delay, uint8_t count) { assert(delay == 5 && count == 5); }
    void enableDynamicPayloads() {}
    void openWritingPipe(const uint8_t* address) {
        fakeRadio.address.assign(address, address + 5);
    }
    void openReadingPipe(uint8_t pipe, const uint8_t* address) {
        assert(pipe == 1 && std::equal(fakeRadio.address.begin(), fakeRadio.address.end(), address));
    }
    void startListening() { fakeRadio.listening = true; }
    void stopListening() { fakeRadio.listening = false; }
    bool write(const void* data, uint8_t length) {
        assert(!fakeRadio.listening);
        const auto* bytes = static_cast<const uint8_t*>(data);
        fakeRadio.sent.assign(bytes, bytes + length);
        return fakeRadio.ack;
    }
    bool available() { return fakeRadio.listening && fakeRadio.pending; }
    uint8_t getDynamicPayloadSize() { return fakeRadio.incoming.size(); }
    void flush_rx() { fakeRadio.pending = false; }
    void read(void* data, uint8_t length) {
        assert(fakeRadio.pending && length == fakeRadio.incoming.size());
        std::copy(fakeRadio.incoming.begin(), fakeRadio.incoming.end(), static_cast<uint8_t*>(data));
        fakeRadio.pending = false;
    }
};
