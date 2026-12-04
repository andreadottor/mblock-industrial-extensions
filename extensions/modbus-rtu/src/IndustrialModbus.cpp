#include "IndustrialModbus.h"

namespace {
bool integerInRange(double value, uint32_t min, uint32_t max) {
    return value >= min && value <= max && value == static_cast<uint32_t>(value);
}

uint16_t crc16(const uint8_t* bytes, uint8_t length) {
    uint16_t crc = 0xffff;
    while (length--) {
        crc ^= *bytes++;
        for (uint8_t bit = 0; bit < 8; ++bit) {
            crc = (crc & 1) ? (crc >> 1) ^ 0xa001 : crc >> 1;
        }
    }
    return crc;
}

uint32_t elapsed(uint32_t start) {
    return static_cast<uint32_t>(micros()) - start;
}
}

IndustrialModbusClient industrialModbus(Serial);

void IndustrialModbusClient::begin(double baud) {
    count_ = 0;
    exception_ = 0;
    if (!integerInRange(baud, 1200, 115200)) {
        error_ = InvalidParameter;
        return;
    }
    if (initialized()) {
        serial_.end();
    }
    baud_ = static_cast<uint32_t>(baud);
    serial_.begin(baud_, SERIAL_8N1);
    error_ = Ok;
}

void IndustrialModbusClient::setTimeout(double milliseconds) {
    if (!integerInRange(milliseconds, 20, 5000)) {
        error_ = InvalidParameter;
        return;
    }
    timeoutMs_ = static_cast<uint16_t>(milliseconds);
    error_ = Ok;
}

void IndustrialModbusClient::readHolding(double device, double start, double quantity) {
    read(3, device, start, quantity);
}

void IndustrialModbusClient::readInput(double device, double start, double quantity) {
    read(4, device, start, quantity);
}

void IndustrialModbusClient::read(uint8_t function, double device, double start, double quantity) {
    count_ = 0;
    exception_ = 0;
    if (!initialized()) {
        error_ = NotInitialized;
    } else if (!integerInRange(device, 1, 247)) {
        error_ = InvalidDevice;
    } else if (!integerInRange(start, 0, 65535) ||
               !integerInRange(quantity, 1, 125) || start + quantity > 65536) {
        error_ = InvalidParameter;
    } else if (quantity > MaxRegisters) {
        error_ = BufferTooSmall;
    } else {
        error_ = exchange(function, static_cast<uint8_t>(device),
                          static_cast<uint16_t>(start), static_cast<uint8_t>(quantity));
    }
}

IndustrialModbusClient::Error IndustrialModbusClient::exchange(
    uint8_t function, uint8_t device, uint16_t start, uint8_t quantity) {
    const uint32_t character = (10000000UL + baud_ - 1) / baud_; // 8N1, ten bits.
    const uint32_t interCharacter = baud_ <= 19200 ? (3 * character + 1) / 2 : 750;
    // Four 8N1 characters also cover the SEN0604's stated silence requirement.
    const uint32_t interFrame = baud_ <= 19200 ? 4 * character : 1750;
    const uint32_t timeout = static_cast<uint32_t>(timeoutMs_) * 1000;
    const uint32_t started = micros();

    uint8_t request[] = {device, function, static_cast<uint8_t>(start >> 8),
                         static_cast<uint8_t>(start), 0, quantity, 0, 0};
    const uint16_t crc = crc16(request, 6);
    request[6] = static_cast<uint8_t>(crc);
    request[7] = static_cast<uint8_t>(crc >> 8);

    // Check an idle interval even after a failure, and drain any stale bytes.
    uint32_t lastByte = started;
    while (true) {
        if (elapsed(started) + 9 * character >= timeout) {
            return Timeout;
        }
        if (serial_.read() >= 0) {
            lastByte = micros();
        } else if (elapsed(lastByte) >= interFrame + character) {
            break;
        }
    }

    // Exclusive hardware UART ownership bounds this flush to the eight queued bytes.
    serial_.write(request, sizeof(request));
    serial_.flush();

    uint8_t frame[2 * MaxRegisters + 5];
    uint8_t length = 0;
    while (true) {
        if (elapsed(started) >= timeout) {
            return length == 0 ? Timeout : InvalidResponse;
        }
        const int byte = serial_.read();
        if (byte >= 0) {
            const uint32_t gap = elapsed(lastByte);
            if (length && gap > interCharacter + character) {
                return InvalidResponse;
            }
            if (length == sizeof(frame)) {
                return BufferTooSmall;
            }
            frame[length++] = static_cast<uint8_t>(byte);
            lastByte = micros();
        } else if (length && elapsed(lastByte) >= interFrame + character) {
            break;
        }
    }

    if (length < 5 ||
        (frame[1] == function && (frame[2] != 2 * quantity || length != 2 * quantity + 5)) ||
        (frame[1] == (function | 0x80) && length != 5)) {
        return InvalidResponse;
    }
    const uint16_t receivedCrc = frame[length - 2] | (uint16_t(frame[length - 1]) << 8);
    if (crc16(frame, length - 2) != receivedCrc) {
        return BadCrc;
    }
    if (frame[0] != device) {
        return WrongDevice;
    }
    if (frame[1] == (function | 0x80)) {
        if (frame[2] == 0) {
            return InvalidResponse;
        }
        exception_ = frame[2];
        return Exception;
    }
    if (frame[1] != function) {
        return WrongFunction;
    }
    for (uint8_t index = 0; index < quantity; ++index) {
        registers_[index] = (uint16_t(frame[3 + 2 * index]) << 8) | frame[4 + 2 * index];
    }
    count_ = quantity;
    return Ok;
}

uint16_t IndustrialModbusClient::unsignedValue(double index) {
    if (count_ == 0 || !integerInRange(index, 0, count_ - 1)) {
        // Preserve the original transaction diagnostic when there is no result.
        if (count_ != 0) {
            error_ = InvalidIndex;
        }
        return 0;
    }
    return registers_[static_cast<uint8_t>(index)];
}

int16_t IndustrialModbusClient::signedValue(double index) {
    const uint16_t value = unsignedValue(index);
    return value <= 32767 ? static_cast<int16_t>(value) : static_cast<int32_t>(value) - 65536;
}
