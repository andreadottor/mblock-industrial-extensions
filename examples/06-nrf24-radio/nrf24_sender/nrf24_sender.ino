#include <IndustrialNrf24.h>

void setup() {
    pinMode(4, OUTPUT);
    industrialNrf24.begin(1);
    digitalWrite(4, !industrialNrf24.initialized());
}

void loop() {
    if (industrialNrf24.initialized()) {
        industrialNrf24.send("ciao");
        digitalWrite(4, !industrialNrf24.txSucceeded());
    }
    delay(1000);
}
