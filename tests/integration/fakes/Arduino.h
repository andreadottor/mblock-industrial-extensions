#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

using byte = uint8_t;
using boolean = bool;
using String = std::string;

constexpr int LOW = 0;
constexpr int HIGH = 1;
constexpr int OUTPUT = 1;
constexpr int INPUT = 0;
constexpr int RISING = 3;
constexpr int HEX = 16;
constexpr int B111 = 7;
constexpr int B1000 = 8;

inline void digitalWrite(int, int) {}
inline void pinMode(int, int) {}
inline void delay(unsigned long) {}
inline void yield() {}
inline uint32_t millis() {
    static uint32_t time = 0;
    return ++time;
}
inline int digitalPinToInterrupt(int pin) { return pin; }
inline void attachInterrupt(int, void (*)(), int) {}
inline void detachInterrupt(int) {}

inline void bitWrite(uint8_t& value, uint8_t bit, bool set) {
    const uint8_t mask = 1U << bit;
    value = set ? (value | mask) : (value & ~mask);
}

class Stream {
public:
    virtual size_t write(uint8_t) = 0;
    virtual size_t write(const uint8_t*, size_t) = 0;
    virtual int available() = 0;
    virtual int read() = 0;
    virtual int peek() = 0;
    virtual void flush() = 0;
    void setTimeout(unsigned long) {}
    void print(const char*) {}
    void print(int, int) {}
    void println(int, int) {}
};
