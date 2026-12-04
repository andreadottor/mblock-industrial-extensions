#include "IndustrialLoRa.h"

namespace {
bool integerInRange(double value, int min, int max) {
    return value >= min && value <= max && value == static_cast<int>(value);
}

bool controlPin(double pin) {
    // D0/D1 belong to the UART, and D11/D12/D13 belong to SPI.
    return integerInRange(pin, 2, 10) || integerInRange(pin, 14, 19);
}

bool fitsSubBand(long frequency, long bandwidth) {
    const long guard = bandwidth / 2 + 10000;
    return frequency >= 868000000L + guard && frequency <= 868600000L - guard;
}
}

IndustrialLoRaRadio industrialLoRa(LoRa);

void IndustrialLoRaRadio::configurePins(double chipSelect, double reset, double dio0) {
    if (initialized_) {
        error_ = PinChangeWhileActive;
        return;
    }
    if (!controlPin(chipSelect) || (reset != -1 && !controlPin(reset)) ||
        (dio0 != -1 && (!controlPin(dio0) || dio0 == 10)) ||
        chipSelect == reset || chipSelect == dio0 || (reset != -1 && reset == dio0)) {
        error_ = InvalidParameter;
        return;
    }
    cs_ = static_cast<int8_t>(chipSelect);
    reset_ = static_cast<int8_t>(reset);
    dio0_ = static_cast<int8_t>(dio0);
    error_ = Ok;
}

void IndustrialLoRaRadio::begin(double frequencyMhz) {
    if (!(frequencyMhz >= 868.0 && frequencyMhz <= 868.6)) {
        error_ = InvalidParameter;
        return;
    }
    const long frequency = static_cast<long>(frequencyMhz * 1000000.0 + 0.5);
    if (!fitsSubBand(frequency, bandwidth_)) {
        error_ = InvalidParameter;
        return;
    }

    initialized_ = false;
    fresh_ = false;
    txSucceeded_ = false;
    message_[0] = '\0';
    length_ = 0;
    rssi_ = 0;
    snr_ = 0;
    radio_.setPins(cs_, reset_, dio0_);
    // Use a conservative SPI clock for shields and short level-shifted jumper wires.
    radio_.setSPIFrequency(2000000);
    if (!radio_.begin(frequency)) {
        error_ = InitFailed;
        return;
    }
    frequency_ = frequency;
    radio_.setTxPower(power_);
    radio_.setSpreadingFactor(spreadingFactor_);
    radio_.setSignalBandwidth(bandwidth_);
    radio_.setSyncWord(syncWord_);
    radio_.enableCrc();
    radio_.receive();
    initialized_ = true;
    error_ = Ok;
}

void IndustrialLoRaRadio::setPower(double dbm) {
    if (!integerInRange(dbm, 2, 10)) {
        error_ = InvalidParameter;
        return;
    }
    power_ = static_cast<uint8_t>(dbm);
    if (initialized_) {
        radio_.idle();
        radio_.setTxPower(power_);
        radio_.receive();
    }
    error_ = Ok;
}

void IndustrialLoRaRadio::setSpreadingFactor(double factor) {
    // SF6 requires implicit headers and a fixed payload size.
    if (!integerInRange(factor, 7, 12)) {
        error_ = InvalidParameter;
        return;
    }
    spreadingFactor_ = static_cast<uint8_t>(factor);
    if (initialized_) {
        radio_.idle();
        radio_.setSpreadingFactor(spreadingFactor_);
        radio_.receive();
    }
    error_ = Ok;
}

void IndustrialLoRaRadio::setBandwidth(double kilohertz) {
    if (kilohertz != 125 && kilohertz != 250 && kilohertz != 500) {
        error_ = InvalidParameter;
        return;
    }
    const long bandwidth = static_cast<long>(kilohertz * 1000);
    if (initialized_ && !fitsSubBand(frequency_, bandwidth)) {
        error_ = InvalidParameter;
        return;
    }
    bandwidth_ = bandwidth;
    if (initialized_) {
        radio_.idle();
        radio_.setSignalBandwidth(bandwidth_);
        radio_.receive();
    }
    error_ = Ok;
}

void IndustrialLoRaRadio::setSyncWord(double word) {
    if (!integerInRange(word, 0, 255)) {
        error_ = InvalidParameter;
        return;
    }
    syncWord_ = static_cast<uint8_t>(word);
    if (initialized_) {
        radio_.idle();
        radio_.setSyncWord(syncWord_);
        radio_.receive();
    }
    error_ = Ok;
}

void IndustrialLoRaRadio::send(const char* text) {
    size_t length = 0;
    if (text) {
        while (length <= MaxMessage && text[length] != '\0') {
            ++length;
        }
    }
    sendBytes(text, length);
}

void IndustrialLoRaRadio::send(const String& text) {
    sendBytes(text.c_str(), text.length());
}

void IndustrialLoRaRadio::sendBytes(const char* text, size_t length) {
    txSucceeded_ = false;
    if (!initialized_) {
        error_ = NotInitialized;
    } else if (length == 0) {
        error_ = EmptyMessage;
    } else if (length > MaxMessage) {
        error_ = MessageTooLong;
    } else {
        for (size_t index = 0; index < length; ++index) {
            if (text[index] == '\0') {
                error_ = InvalidMessage;
                return;
            }
        }
        if (!radio_.beginPacket()) {
            error_ = TxFailed;
            return;
        }
        if (radio_.write(reinterpret_cast<const uint8_t*>(text), length) != length ||
            !radio_.endPacket(true)) {
            radio_.receive();
            error_ = TxFailed;
            return;
        }
        const uint32_t started = millis();
        while (!radio_.packetSent()) {
            if (static_cast<uint32_t>(millis() - started) >= 4000) {
                radio_.receive();
                error_ = TxTimeout;
                return;
            }
        }
        radio_.receive();
        txSucceeded_ = true;
        error_ = Ok;
    }
}

void IndustrialLoRaRadio::update() {
    fresh_ = false;
    if (!initialized_) {
        error_ = NotInitialized;
        return;
    }
    const int size = radio_.parsePacket();
    error_ = Ok;
    if (size <= 0) {
        return;
    }
    // parsePacket leaves the radio idle after a non-empty frame. Re-arming RX
    // permits the next frame to replace a rejected FIFO without draining it.
    if (size > MaxMessage) {
        radio_.receive();
        error_ = MessageTooLong;
        return;
    }
    char candidate[MaxMessage];
    for (int index = 0; index < size; ++index) {
        const int byte = radio_.read();
        if (byte <= 0 || byte > 255) {
            radio_.receive();
            error_ = InvalidMessage;
            return;
        }
        candidate[index] = static_cast<char>(byte);
    }
    for (int index = 0; index < size; ++index) {
        message_[index] = candidate[index];
    }
    message_[size] = '\0';
    length_ = static_cast<uint8_t>(size);
    rssi_ = radio_.packetRssi();
    snr_ = radio_.packetSnr();
    fresh_ = true;
    radio_.receive();
}

uint8_t IndustrialLoRaRadio::messageByte(double index) const {
    if (length_ == 0 || !integerInRange(index, 0, length_ - 1)) {
        return 0;
    }
    return static_cast<uint8_t>(message_[static_cast<uint8_t>(index)]);
}
