#pragma once
#include <Arduino.h>

inline void industrialProbeSet(bool on) {
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, on ? HIGH : LOW);
}

inline bool industrialProbeIsOn() {
    return digitalRead(LED_BUILTIN) == HIGH;
}

inline int industrialProbeValue() {
    return industrialProbeIsOn() ? 1 : 0;
}
