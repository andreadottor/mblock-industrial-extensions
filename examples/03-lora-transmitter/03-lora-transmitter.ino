#include <IndustrialLoRa.h>

void setup() {
    pinMode(4, OUTPUT);
    industrialLoRa.begin(868.3);
}

void loop() {
    if (industrialLoRa.initialized()) {
        industrialLoRa.send("ciao");
        digitalWrite(4, !industrialLoRa.txSucceeded());
    } else {
        digitalWrite(4, HIGH);
    }
    delay(15000);
}
