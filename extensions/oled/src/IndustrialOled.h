#pragma once

#include <Arduino.h>

class IndustrialOled {
public:
    void begin(int address);
    bool ready() const { return connected; }
    void contrast(int level);
    void power(int enabled);

    void startFrame();
    void sendPage();
    void text(int x, int y, int width, int scale, const char* value);
    void text(int x, int y, int width, int scale, const String& value) {
        text(x, y, width, scale, value.c_str());
    }
    void number(int x, int y, int scale, double value, int decimals);
    void pixel(int x, int y, int on);
    void line(int x0, int y0, int x1, int y1);
    void rectangle(int x, int y, int width, int height, int filled);
    void circle(int x, int y, int radius, int filled);
    void battery(int x, int y, int percent);
    void icon(int x, int y, int symbol);
    void bar(int x, int baseline, int width, int height);
    void resetCurve();
    void plot(int x, int y);

private:
    bool transmit(uint8_t control, const uint8_t* bytes, uint8_t length);
    void clearPage();
    void glyph(int x, int y, uint8_t scale, uint8_t character);

    uint8_t pixels[128];
    uint8_t address = 0;
    uint8_t page = 8;
    bool connected = false;
    bool hasPoint = false;
    int previousX = 0;
    int previousY = 0;
};

extern IndustrialOled industrialOled;
