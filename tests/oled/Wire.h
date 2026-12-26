#pragma once

#include <Arduino.h>
#include <vector>

struct Transaction {
    uint8_t address;
    std::vector<uint8_t> bytes;
};

struct FakeWire {
    std::vector<Transaction> transactions;
    unsigned long timeout = 0;
    bool resetOnTimeout = false;
    int failAt = -1;

    void begin() {}
    void setWireTimeout(unsigned long duration, bool reset) {
        timeout = duration;
        resetOnTimeout = reset;
    }
    void beginTransmission(uint8_t address) {
        transactions.push_back({address, {}});
    }
    size_t write(uint8_t value) {
        return write(&value, 1);
    }
    size_t write(const uint8_t* bytes, size_t count) {
        auto& data = transactions.back().bytes;
        if (data.size() + count > 32) return 0;
        data.insert(data.end(), bytes, bytes + count);
        return count;
    }
    uint8_t endTransmission() {
        return int(transactions.size()) == failAt ? 2 : 0;
    }
};

extern FakeWire Wire;
