#pragma once

#include <Arduino.h>

class LoRaClass {
public:
    void setPins(int cs, int reset, int dio0) { pins = {cs, reset, dio0}; }
    void setSPIFrequency(uint32_t hz) { spiClock = hz; }
    bool begin(long hz) { frequency = hz; return present; }
    void setTxPower(int value) { power = value; }
    void setSpreadingFactor(int value) { sf = value; }
    void setSignalBandwidth(long value) { bandwidth = value; }
    void setSyncWord(int value) { syncWord = value; }
    void enableCrc() { crc = true; }
    bool beginPacket() { return !busy; }
    size_t write(const uint8_t* bytes, size_t length) {
        transmitted.assign(bytes, bytes + length);
        return shortWrite ? length - 1 : length;
    }
    bool endPacket(bool async) { asyncTx = async; return txStarted; }
    bool packetSent() { return txDone; }
    void receive() { ++receiveCalls; }
    void idle() {}
    int parsePacket() {
        ++polls;
        offset = 0;
        const int length = pendingLength;
        pendingLength = 0;
        return length;
    }
    int read() { return offset < packet.size() ? packet[offset++] : -1; }
    int packetRssi() { return -86; }
    float packetSnr() { return 7.25f; }

    void reply(std::string bytes) {
        packet = std::move(bytes);
        pendingLength = static_cast<int>(packet.size());
    }

    bool present = true;
    bool crc = false;
    bool busy = false;
    bool shortWrite = false;
    bool txStarted = true;
    bool txDone = true;
    bool asyncTx = false;
    uint32_t spiClock = 0;
    long frequency = 0;
    int power = 0;
    int sf = 0;
    long bandwidth = 0;
    int syncWord = 0;
    int receiveCalls = 0;
    int polls = 0;
    int pendingLength = 0;
    std::vector<int> pins;
    std::string transmitted;

private:
    size_t offset = 0;
    std::string packet;
};

extern LoRaClass LoRa;
