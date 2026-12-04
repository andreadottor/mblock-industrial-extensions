#include "IndustrialLoRa.h"

#include <cassert>
#include <cmath>

uint32_t fakeMillis = 0;
LoRaClass LoRa;

namespace {
using Radio = IndustrialLoRaRadio;

void validatesConfigurationAndInitializes() {
    LoRaClass hardware;
    Radio radio(hardware);
    assert(!radio.initialized() && !radio.hasNewMessage() && !radio.txSucceeded());
    assert(radio.length() == 0 && radio.rssi() == 0 && radio.snr() == 0 && radio.messageByte(0) == 0);
    radio.send("hello");
    assert(radio.error() == Radio::NotInitialized && hardware.transmitted.empty());
    radio.update();
    assert(radio.error() == Radio::NotInitialized && hardware.polls == 0);

    radio.begin(NAN);
    assert(radio.error() == Radio::InvalidParameter);
    radio.begin(868);
    assert(radio.error() == Radio::InvalidParameter);
    radio.configurePins(0, 9, -1);
    assert(radio.error() == Radio::InvalidParameter);
    radio.configurePins(10, 11, -1);
    assert(radio.error() == Radio::InvalidParameter);
    radio.configurePins(10, 9, 9);
    assert(radio.error() == Radio::InvalidParameter);
    radio.setPower(11);
    assert(radio.error() == Radio::InvalidParameter);
    radio.setSpreadingFactor(6);
    assert(radio.error() == Radio::InvalidParameter);
    radio.setBandwidth(126);
    assert(radio.error() == Radio::InvalidParameter);
    radio.setSyncWord(256);
    assert(radio.error() == Radio::InvalidParameter);

    hardware.present = false;
    radio.begin(868.3);
    assert(radio.error() == Radio::InitFailed && !radio.initialized());
    assert((hardware.pins == std::vector<int>{10, 9, -1}));
    hardware.present = true;
    radio.configurePins(8, -1, 3);
    radio.setPower(2);
    radio.setSpreadingFactor(12);
    radio.setBandwidth(250);
    radio.setSyncWord(42);
    radio.begin(868.2);
    assert(radio.initialized() && radio.error() == Radio::Ok);
    assert((hardware.pins == std::vector<int>{8, -1, 3}));
    assert(hardware.frequency == 868200000 && hardware.spiClock == 2000000 && hardware.crc);
    assert(hardware.power == 2 && hardware.sf == 12 && hardware.syncWord == 42);
    radio.setBandwidth(500);
    assert(radio.error() == Radio::InvalidParameter && hardware.bandwidth == 250000);
    radio.setBandwidth(125);
    assert(radio.error() == Radio::Ok && hardware.bandwidth == 125000);
    radio.configurePins(10, 9, -1);
    assert(radio.error() == Radio::PinChangeWhileActive);
}

void boundsTransmissionAndRecoversAfterFailure() {
    LoRaClass hardware;
    Radio radio(hardware);
    radio.begin(868.3);
    radio.send(nullptr);
    assert(radio.error() == Radio::EmptyMessage && !radio.txSucceeded());
    radio.send("");
    assert(radio.error() == Radio::EmptyMessage);
    radio.send(String(65, 'a'));
    assert(radio.error() == Radio::MessageTooLong);
    const String oversized(130, 'b');
    radio.send(oversized.c_str());
    assert(radio.error() == Radio::MessageTooLong && hardware.transmitted.empty());
    radio.send(String("a\0b", 3));
    assert(radio.error() == Radio::InvalidMessage);

    hardware.busy = true;
    radio.send("busy");
    assert(radio.error() == Radio::TxFailed && !radio.txSucceeded());
    hardware.busy = false;
    hardware.shortWrite = true;
    radio.send("partial write");
    assert(radio.error() == Radio::TxFailed && !radio.txSucceeded());
    hardware.shortWrite = false;
    hardware.txStarted = false;
    radio.send("failed start");
    assert(radio.error() == Radio::TxFailed && !radio.txSucceeded());
    hardware.txStarted = true;
    hardware.txDone = false;
    fakeMillis = UINT32_MAX - 1000;
    const auto started = fakeMillis;
    radio.send("timeout");
    assert(radio.error() == Radio::TxTimeout && !radio.txSucceeded());
    assert(fakeMillis - started == 4001);

    hardware.txDone = true;
    const String max(64, 'c');
    radio.send(max);
    assert(radio.txSucceeded() && radio.error() == Radio::Ok);
    assert(hardware.transmitted == max && hardware.asyncTx && hardware.receiveCalls == 5);
}

void cachesMessageAndMetricsUntilNextSuccessfulUpdate() {
    LoRaClass hardware;
    Radio radio(hardware);
    radio.begin(868.3);
    hardware.reply("ciao");
    assert(!radio.hasNewMessage() && radio.length() == 0);
    radio.update();
    assert(radio.hasNewMessage() && radio.length() == 4 && String(radio.message()) == "ciao");
    assert(radio.rssi() == -86 && radio.snr() == 7.25f && radio.messageByte(3) == 'o');
    assert(radio.messageByte(4) == 0 && radio.messageByte(-1) == 0 && hardware.polls == 1);
    assert(radio.hasNewMessage());
    radio.update();
    assert(!radio.hasNewMessage() && String(radio.message()) == "ciao");
    hardware.reply(String(65, 'a'));
    radio.update();
    assert(!radio.hasNewMessage() && radio.error() == Radio::MessageTooLong);
    assert(String(radio.message()) == "ciao" && radio.rssi() == -86);
    hardware.reply(String("a\0b", 3));
    radio.update();
    assert(!radio.hasNewMessage() && radio.error() == Radio::InvalidMessage);
    hardware.reply("x");
    hardware.pendingLength = 2;
    radio.update();
    assert(!radio.hasNewMessage() && radio.error() == Radio::InvalidMessage);
    hardware.reply(String(64, 'z'));
    radio.update();
    assert(radio.hasNewMessage() && radio.length() == 64 && String(radio.message()) == String(64, 'z'));
    radio.begin(868.3);
    assert(!radio.hasNewMessage() && radio.length() == 0 && String(radio.message()).empty());
}
}

int main() {
    validatesConfigurationAndInitializes();
    boundsTransmissionAndRecoversAfterFailure();
    cachesMessageAndMetricsUntilNextSuccessfulUpdate();
}
