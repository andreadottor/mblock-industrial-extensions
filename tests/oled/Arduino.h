#pragma once

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>

using String = std::string;

inline char* dtostrf(double value, signed char width, unsigned char decimals, char* buffer) {
    sprintf(buffer, "%*.*f", width, decimals, value);
    return buffer;
}

inline void delay(unsigned long) {}
