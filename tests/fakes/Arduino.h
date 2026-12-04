#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

constexpr uint8_t SERIAL_8N1 = 6;
using String = std::string;

extern uint32_t fakeMicros;
extern uint32_t fakeMillis;

inline uint32_t micros() { return fakeMicros += 20; }
inline uint32_t millis() { return ++fakeMillis; }

class HardwareSerial {
public:
    void begin(uint32_t baud, uint8_t config) {
        baudRate = baud;
        serialConfig = config;
    }
    void end() { ended = true; }

    int read() {
        if (nextByte == response.size() ||
            fakeMicros - flushedAt < response[nextByte].time) {
            return -1;
        }
        return response[nextByte++].byte;
    }

    size_t write(const uint8_t* data, size_t length) {
        request.assign(data, data + length);
        ++requests;
        return length;
    }

    void flush() {
        flushedAt = fakeMicros;
        nextByte = 0;
    }

    void reply(const std::vector<uint8_t>& bytes) {
        response.clear();
        uint32_t time = 6000;
        for (const uint8_t byte : bytes) {
            response.push_back({time, byte});
            time += 1040;
        }
        nextByte = response.size();
    }

    struct ScheduledByte {
        uint32_t time;
        uint8_t byte;
    };

    std::vector<uint8_t> request;
    std::vector<ScheduledByte> response;
    uint32_t baudRate = 0;
    uint8_t serialConfig = 0;
    bool ended = false;
    unsigned requests = 0;

private:
    size_t nextByte = 0;
    uint32_t flushedAt = 0;
};

extern HardwareSerial Serial;
