#include "IndustrialOled.h"
#include "IndustrialOledFont.h"

#include <Wire.h>
#include <stdlib.h>
#include <string.h>

IndustrialOled industrialOled;

namespace {
int clamp(int value, int lower, int upper) {
    return value < lower ? lower : (value > upper ? upper : value);
}

// Keep intermediate distances and doubled Bresenham errors within AVR int.
int coordinate(int value) {
    return clamp(value, -256, 256);
}

uint8_t readCharacter(const char*& cursor) {
    const uint8_t first = *cursor++;
    if (first < 128) return first;

    const uint8_t second = *cursor;
    if (first == 0xc2 && second == 0xb0) {
        ++cursor;
        return 133;
    }
    if (first == 0xc3) {
        switch (second) {
            case 0x80: case 0xa0: ++cursor; return 127;
            case 0x88: case 0xa8: ++cursor; return 128;
            case 0x89: case 0xa9: ++cursor; return 129;
            case 0x8c: case 0xac: ++cursor; return 130;
            case 0x92: case 0xb2: ++cursor; return 131;
            case 0x99: case 0xb9: ++cursor; return 132;
        }
    }
    while ((uint8_t(*cursor) & 0xc0) == 0x80) ++cursor;
    return '?';
}
}

bool IndustrialOled::transmit(uint8_t control, const uint8_t* bytes, uint8_t length) {
    if (!connected) return false;
    Wire.beginTransmission(address);
    const bool written = Wire.write(control) == 1 && Wire.write(bytes, length) == length;
    connected = Wire.endTransmission() == 0 && written;
    return connected;
}

void IndustrialOled::begin(int deviceAddress) {
    page = 8;
    connected = deviceAddress == 0x3c || deviceAddress == 0x3d;
    if (!connected) return;
    address = deviceAddress;
    Wire.begin();
    Wire.setWireTimeout(25000, true);
    delay(100);
    // Display off, 64 rows, internal DC/DC, segment and COM direction, normal mode.
    const uint8_t commands[] = {
        0xae, 0xd5, 0x80, 0xa8, 0x3f, 0xd3, 0x00, 0x40, 0xad, 0x8b,
        0xa1, 0xc8, 0xda, 0x12, 0x81, 0x7f, 0xd9, 0x22, 0xdb, 0x35, 0xa4, 0xa6
    };
    if (!transmit(0, commands, sizeof(commands))) return;
    startFrame();
    for (uint8_t i = 0; i < 8; ++i) sendPage();
    power(1);
}

void IndustrialOled::contrast(int level) {
    const uint8_t commands[] = {0x81, uint8_t(clamp(level, 0, 255))};
    transmit(0, commands, sizeof(commands));
}

void IndustrialOled::power(int enabled) {
    const uint8_t command = enabled ? 0xaf : 0xae;
    transmit(0, &command, 1);
}

void IndustrialOled::clearPage() {
    memset(pixels, 0, sizeof(pixels));
    resetCurve();
}

void IndustrialOled::startFrame() {
    page = connected ? 0 : 8;
    clearPage();
}

void IndustrialOled::sendPage() {
    if (page >= 8 || !connected) return;
    // The visible 128 columns start at column 2 in the 132-column SH1106 RAM.
    const uint8_t commands[] = {uint8_t(0xb0 + page), 0x02, 0x10};
    if (!transmit(0, commands, sizeof(commands))) return;
    // One control byte and 16 data bytes per Wire transaction.
    for (uint8_t x = 0; x < sizeof(pixels); x += 16) {
        if (!transmit(0x40, pixels + x, 16)) return;
    }
    ++page;
    clearPage();
}

void IndustrialOled::pixel(int x, int y, int on) {
    if (page >= 8 || x < 0 || x >= 128 || y < 0 || y >= 64 || y / 8 != page) return;
    const uint8_t mask = 1U << (y % 8);
    if (on) pixels[x] |= mask;
    else pixels[x] &= ~mask;
}

void IndustrialOled::line(int x0, int y0, int x1, int y1) {
    x0 = coordinate(x0);
    y0 = coordinate(y0);
    x1 = coordinate(x1);
    y1 = coordinate(y1);
    const int dx = abs(x1 - x0);
    const int dy = -abs(y1 - y0);
    const int stepX = x0 < x1 ? 1 : -1;
    const int stepY = y0 < y1 ? 1 : -1;
    int error = dx + dy;
    while (true) {
        pixel(x0, y0, 1);
        if (x0 == x1 && y0 == y1) break;
        const int doubled = 2 * error;
        if (doubled >= dy) {
            error += dy;
            x0 += stepX;
        }
        if (doubled <= dx) {
            error += dx;
            y0 += stepY;
        }
    }
}

void IndustrialOled::rectangle(int x, int y, int width, int height, int filled) {
    if (width <= 0 || height <= 0 || page >= 8) return;
    x = coordinate(x);
    y = coordinate(y);
    const int right = x + clamp(width, 1, 512) - 1;
    const int bottom = y + clamp(height, 1, 512) - 1;
    if (bottom < page * 8 || y >= page * 8 + 8) return;
    const int left = clamp(x, 0, 128);
    const int end = clamp(right, -1, 127);
    const int first = clamp(y, page * 8, page * 8 + 7);
    const int last = clamp(bottom, page * 8, page * 8 + 7);
    for (int row = first; row <= last; ++row) {
        if (filled || row == y || row == bottom) {
            for (int col = left; col <= end; ++col) pixel(col, row, 1);
        } else {
            pixel(x, row, 1);
            pixel(right, row, 1);
        }
    }
}

void IndustrialOled::circle(int x, int y, int radius, int filled) {
    if (radius < 0) return;
    x = coordinate(x);
    y = coordinate(y);
    int dx = clamp(radius, 0, 127);
    int dy = 0;
    int error = 1 - dx;
    while (dx >= dy) {
        for (int sign = -1; sign <= 1; sign += 2) {
            if (filled) {
                rectangle(x - dx, y + sign * dy, 2 * dx + 1, 1, 1);
                rectangle(x - dy, y + sign * dx, 2 * dy + 1, 1, 1);
            } else {
                pixel(x - dx, y + sign * dy, 1);
                pixel(x + dx, y + sign * dy, 1);
                pixel(x - dy, y + sign * dx, 1);
                pixel(x + dy, y + sign * dx, 1);
            }
        }
        ++dy;
        if (error < 0) error += 2 * dy + 1;
        else {
            --dx;
            error += 2 * (dy - dx) + 1;
        }
    }
}

void IndustrialOled::battery(int x, int y, int percent) {
    x = coordinate(x);
    y = coordinate(y);
    rectangle(x, y, 20, 10, 0);
    rectangle(x + 20, y + 3, 2, 4, 1);
    rectangle(x + 2, y + 2, (clamp(percent, 0, 100) * 16 + 50) / 100, 6, 1);
}

void IndustrialOled::icon(int x, int y, int symbol) {
    x = coordinate(x);
    y = coordinate(y);
    switch (symbol) {
        case 1: // Check
            line(x, y + 4, x + 3, y + 7);
            line(x + 3, y + 7, x + 9, y);
            break;
        case 2: // Warning
            line(x, y + 8, x + 5, y);
            line(x + 5, y, x + 10, y + 8);
            line(x, y + 8, x + 10, y + 8);
            line(x + 5, y + 3, x + 5, y + 5);
            pixel(x + 5, y + 7, 1);
            break;
        case 3: // Droplet
            line(x, y + 5, x + 4, y);
            line(x + 4, y, x + 8, y + 5);
            line(x, y + 5, x + 2, y + 8);
            line(x + 2, y + 8, x + 6, y + 8);
            line(x + 6, y + 8, x + 8, y + 5);
            break;
    }
}

void IndustrialOled::bar(int x, int baseline, int width, int height) {
    height = clamp(height, 0, 64);
    rectangle(x, coordinate(baseline) - height + 1, width, height, 1);
}

void IndustrialOled::resetCurve() {
    hasPoint = false;
}

void IndustrialOled::plot(int x, int y) {
    if (hasPoint) line(previousX, previousY, x, y);
    else pixel(x, y, 1);
    previousX = x;
    previousY = y;
    hasPoint = true;
}

void IndustrialOled::glyph(int x, int y, uint8_t scale, uint8_t character) {
    if (character < 32 || character > 133) character = '?';
    if (y + 7 * scale <= page * 8 || y >= page * 8 + 8) return;
    for (uint8_t col = 0; col < 5; ++col) {
        const uint8_t bits = fontColumn(character, col);
        for (uint8_t row = 0; row < 7; ++row) {
            if (bits & (1U << row)) {
                rectangle(x + col * scale, y + row * scale, scale, scale, 1);
            }
        }
    }
}

void IndustrialOled::text(int x, int y, int width, int scale, const char* cursor) {
    if (!cursor || x < 0 || x >= 128 || y < 0 || y >= 64 || page >= 8) return;
    scale = clamp(scale, 1, 3);
    const int cell = 6 * scale;
    const int columns = clamp(width, 0, 128 - x) / cell;
    if (!columns) return;
    int column = 0;
    while (*cursor && y < 64) {
        if (*cursor == '\r') {
            ++cursor;
            continue;
        }
        if (*cursor == '\n') {
            ++cursor;
            y += 8 * scale;
            column = 0;
            continue;
        }
        if (*cursor == ' ') {
            ++cursor;
            if (column && column < columns) ++column;
            continue;
        }

        // Look ahead only as far as the remaining cells. Split overlong words.
        if (column) {
            const char* look = cursor;
            int remaining = columns - column;
            while (*look && *look != ' ' && *look != '\n' && *look != '\r' && remaining >= 0) {
                readCharacter(look);
                --remaining;
            }
            if (remaining < 0) {
                y += 8 * scale;
                column = 0;
            }
        }
        while (*cursor && *cursor != ' ' && *cursor != '\n' && *cursor != '\r') {
            if (column == columns) {
                y += 8 * scale;
                column = 0;
            }
            if (y >= 64) return;
            glyph(x + column * cell, y, scale, readCharacter(cursor));
            ++column;
        }
    }
}

void IndustrialOled::number(int x, int y, int scale, double value, int decimals) {
    // Bound the decimal representation before formatting into a fixed stack buffer.
    if (!(value > -1e10 && value < 1e10)) {
        text(x, y, 128, scale, "?");
        return;
    }
    char buffer[18];
    dtostrf(value, 0, clamp(decimals, 0, 3), buffer);
    text(x, y, 128, scale, buffer);
}
