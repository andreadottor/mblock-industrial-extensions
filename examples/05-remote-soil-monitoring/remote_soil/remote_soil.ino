#include <IndustrialModbus.h>
#include <IndustrialLoRa.h>

void setup() {
    pinMode(4, OUTPUT);
    industrialModbus.begin(9600);
    industrialModbus.setTimeout(500);
    industrialLoRa.begin(868.3);
}

void loop() {
    industrialModbus.readHolding(1, 0, 4);
    if (industrialModbus.readSucceeded() && industrialLoRa.initialized()) {
        const float moisture = industrialModbus.unsignedValue(0) / 10.0;
        const float temperature = industrialModbus.signedValue(1) / 10.0;
        const uint16_t conductivity = industrialModbus.unsignedValue(2);
        const float ph = industrialModbus.unsignedValue(3) / 10.0;
        // This composition is application logic. In mBlock students build it with join blocks.
        const String packet = String("1;") + String(moisture, 1) + ";" + String(temperature, 1)
                              + ";" + String(conductivity) + ";" + String(ph, 1);
        industrialLoRa.send(packet);
        digitalWrite(4, !industrialLoRa.txSucceeded());
    } else {
        digitalWrite(4, HIGH);
    }
    delay(15000);
}
