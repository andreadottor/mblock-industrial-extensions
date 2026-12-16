#include <IndustrialNrf24.h>

void setup() {
    pinMode(4, OUTPUT);
    Serial.begin(9600);
    industrialNrf24.begin(1);
    digitalWrite(4, !industrialNrf24.initialized());
}

void loop() {
    if (industrialNrf24.initialized()) {
        industrialNrf24.update();
        if (industrialNrf24.hasNewMessage()) {
            Serial.println(industrialNrf24.message());
            digitalWrite(4, !digitalRead(4));
        }
    }
}
