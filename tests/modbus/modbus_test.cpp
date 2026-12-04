#include "IndustrialModbus.h"

#include <cassert>
#include <cmath>

uint32_t fakeMicros = 0;
HardwareSerial Serial;

namespace {
using Client = IndustrialModbusClient;

void readsDocumentedSoilFrame() {
    HardwareSerial serial;
    Client client(serial);
    client.begin(9600);
    assert(serial.baudRate == 9600 && serial.serialConfig == SERIAL_8N1);
    // DFRobot SEN0604 reference, four holding registers, temperature -10.1 C.
    serial.reply({0x01, 0x03, 0x08, 0x02, 0x92, 0xff, 0x9b, 0x03, 0xe8, 0x00, 0x38, 0x57, 0xb6});
    client.readHolding(1, 0, 4);
    assert((serial.request == std::vector<uint8_t>{1, 3, 0, 0, 0, 4, 0x44, 0x09}));
    assert(client.initialized() && client.readSucceeded() && client.error() == Client::Ok);
    assert(client.count() == 4 && client.exception() == 0);
    assert(client.unsignedValue(0) == 658 && client.unsignedValue(1) == 65435);
    assert(client.signedValue(1) == -101 && client.unsignedValue(2) == 1000 && client.unsignedValue(3) == 56);
    assert(client.unsignedValue(4) == 0 && client.error() == Client::InvalidIndex);
    assert(client.signedValue(-1) == 0 && client.unsignedValue(1.5) == 0);
    assert(client.readSucceeded() && serial.requests == 1);

    // Independent CRC fixtures generated using polynomial 0xa001.
    serial.reply({0x02, 0x04, 0x02, 0x00, 0x2a, 0x7c, 0xef});
    client.readInput(2, 0x1234, 1);
    assert((serial.request == std::vector<uint8_t>{2, 4, 0x12, 0x34, 0, 1, 0x75, 0x4f}));
    assert(client.readSucceeded() && client.count() == 1 && client.unsignedValue(0) == 42);
    assert(client.unsignedValue(1) == 0 && serial.requests == 2);

    serial.reply({});
    client.readHolding(1, 0, 1);
    assert(!client.readSucceeded() && client.count() == 0 && client.unsignedValue(0) == 0);
    assert(client.error() == Client::Timeout);
}

void readsMaximumWithSignedEndpoints() {
    HardwareSerial serial;
    Client client(serial);
    client.begin(9600);
    serial.reply({247, 4, 32, 0x80, 0, 0x7f, 0xff,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                  0xff, 0xff, 0x9b, 0x5c});
    client.readInput(247, 65520, 16);
    assert(client.readSucceeded() && client.count() == 16);
    assert(client.signedValue(0) == -32768 && client.signedValue(1) == 32767);
    assert(client.signedValue(15) == -1 && client.unsignedValue(15) == 65535);
}

void distinguishesResponseFailures() {
    HardwareSerial serial;
    Client client(serial);
    client.begin(9600);
    const auto failure = [&](std::initializer_list<uint8_t> frame, Client::Error expected) {
        serial.reply(frame);
        client.readHolding(1, 0, 1);
        assert(client.error() == expected);
        assert(!client.readSucceeded() && client.count() == 0);
    };

    failure({1, 3, 2, 0, 42, 0, 0}, Client::BadCrc);
    failure({1, 3, 2, 0}, Client::InvalidResponse);
    failure({1, 3, 2, 0, 42, 0x39}, Client::InvalidResponse);
    failure({2, 4, 2, 0, 42, 0x7c, 0xef}, Client::WrongDevice);
    failure({1, 4, 2, 0, 42, 0x38, 0xef}, Client::WrongFunction);
    failure({1, 3, 0, 0x20, 0xf0}, Client::InvalidResponse);
    failure({1, 0x83, 2, 0xc0, 0xf1}, Client::Exception);
    assert(client.exception() == 2);
    failure({}, Client::Timeout);
    assert(client.exception() == 0);

    serial.reply({1, 3, 2, 0, 42, 0x39, 0x9b});
    serial.response[1].time += 1900; // 2,940 us between completed bytes.
    client.readHolding(1, 0, 1);
    assert(client.error() == Client::InvalidResponse);

    serial.reply(std::vector<uint8_t>(38, 0));
    client.readHolding(1, 0, 16);
    assert(client.error() == Client::BufferTooSmall);
}

void validatesParametersAndDeadlineAcrossRollover() {
    HardwareSerial serial;
    Client client(serial);
    client.readHolding(1, 0, 1);
    assert(client.error() == Client::NotInitialized);
    client.begin(NAN);
    assert(!client.initialized() && client.error() == Client::InvalidParameter);
    client.begin(9600);
    for (double device : {0.0, 248.0, 1.5}) {
        client.readHolding(device, 0, 1);
        assert(client.error() == Client::InvalidDevice);
    }
    client.readHolding(1, 65535, 2);
    assert(client.error() == Client::InvalidParameter);
    client.readHolding(1, 0, 0);
    assert(client.error() == Client::InvalidParameter);
    client.readHolding(1, 0, 17);
    assert(client.error() == Client::BufferTooSmall && serial.requests == 0);

    client.setTimeout(19);
    assert(client.error() == Client::InvalidParameter);
    client.setTimeout(20);
    const uint32_t start = UINT32_MAX - 9000;
    fakeMicros = start;
    client.readHolding(247, 65535, 1);
    assert(serial.requests == 1 && client.error() == Client::Timeout);
    assert(fakeMicros - start >= 20000 && fakeMicros - start < 20100);
}
}

int main() {
    readsDocumentedSoilFrame();
    readsMaximumWithSignedEndpoints();
    distinguishesResponseFailures();
    validatesParametersAndDeadlineAcrossRollover();
}
