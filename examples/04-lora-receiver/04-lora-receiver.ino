#include <IndustrialLoRa.h>

void setup() {
    pinMode(4, OUTPUT);
    Serial.begin(9600);
    industrialLoRa.begin(868.3);
    digitalWrite(4, !industrialLoRa.initialized());
}

void loop() {
    industrialLoRa.update();
    if (industrialLoRa.hasNewMessage()) {
        Serial.print(industrialLoRa.message());
        Serial.print(F(" RSSI="));
        Serial.print(industrialLoRa.rssi());
        Serial.print(F(" SNR="));
        Serial.println(industrialLoRa.snr());
        digitalWrite(4, !digitalRead(4));
    }
}
