#include "IndustrialLoRa.h"

#include <cassert>

SPIClass SPI;

namespace {
void receiveFrame(const std::string& payload) {
    assert(SPI.registers[0x01] == 0x85); // MODE_RX_CONTINUOUS
    SPI.registers[0x10] = 0; // RX FIFO start overlaps the TX FIFO start.
    SPI.registers[0x13] = static_cast<uint8_t>(payload.size());
    SPI.registers[0x1c] = 0x40; // Payload CRC present.
    for (size_t i = 0; i < payload.size(); ++i) {
        SPI.fifo[i] = static_cast<uint8_t>(payload[i]);
    }
    SPI.registers[0x12] |= 0x40; // RX_DONE
}

void emptyFrameKeepsContinuousReception() {
    SPI = SPIClass{};
    SPI.registers[0x42] = 0x12;
    IndustrialLoRaRadio radio(LoRa);
    radio.begin(868.3);
    assert(radio.initialized());

    receiveFrame("");
    radio.update();
    assert(!radio.hasNewMessage() && radio.length() == 0);
    assert(SPI.registers[0x01] == 0x85);

    receiveFrame("next");
    radio.update();
    assert(radio.hasNewMessage() && String(radio.message()) == "next");
}

void sendDiscardsUnreadFrameBeforeReusingFifo() {
    SPI = SPIClass{};
    SPI.registers[0x42] = 0x12;
    IndustrialLoRaRadio radio(LoRa);
    radio.begin(868.3);
    assert(radio.initialized());
    receiveFrame("last");
    radio.update();
    assert(radio.hasNewMessage() && String(radio.message()) == "last");

    receiveFrame("old");
    radio.send("out");
    assert(radio.txSucceeded() && SPI.fifo[0] == 'o' && SPI.fifo[1] == 'u');
    radio.update();
    assert(!radio.hasNewMessage() && String(radio.message()) == "last");

    receiveFrame("new");
    radio.update();
    assert(radio.hasNewMessage() && String(radio.message()) == "new");
}

void receivePollingRequiresCrcAndKeepsContinuousMode() {
    SPI.registers[0x13] = 4;
    LoRa.receive();
    assert(SPI.registers[0x01] == 0x85);
    assert(LoRa.parsePacket() == 0 && SPI.registers[0x01] == 0x85);
    SPI.registers[0x12] = 0x40; // RX_DONE without payload CRC.
    assert(LoRa.parsePacket() == 0 && SPI.registers[0x01] == 0x85);
    SPI.registers[0x1c] = 0x40; // Explicit header advertises a CRC.
    SPI.registers[0x12] = 0x60; // RX_DONE and PAYLOAD_CRC_ERROR.
    assert(LoRa.parsePacket() == 0 && SPI.registers[0x01] == 0x85);
    SPI.registers[0x12] = 0x40;
    assert(LoRa.parsePacket() == 4 && SPI.registers[0x01] == 0x81);
}

void txCompletionRequiresLiveRadioAndClearsFlag() {
    SPI.registers[0x12] = 0xff; // An open bus must not report TX success.
    SPI.registers[0x42] = 0xff;
    assert(!LoRa.packetSent());
    SPI.registers[0x42] = 0x12;
    SPI.registers[0x12] = 0;
    assert(!LoRa.packetSent());
    SPI.registers[0x12] = 0x08;
    assert(LoRa.packetSent() && SPI.registers[0x12] == 0);
    assert(!LoRa.packetSent());
}
}

int main() {
    receivePollingRequiresCrcAndKeepsContinuousMode();
    txCompletionRequiresLiveRadioAndClearsFlag();
    emptyFrameKeepsContinuousReception();
    sendDiscardsUnreadFrameBeforeReusingFifo();
}
