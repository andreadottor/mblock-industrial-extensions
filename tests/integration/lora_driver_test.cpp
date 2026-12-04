#include "LoRa.h"

#include <cassert>

SPIClass SPI;

namespace {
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
}
