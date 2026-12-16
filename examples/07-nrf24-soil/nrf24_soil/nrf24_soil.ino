#include <IndustrialModbus.h>
#include <IndustrialNrf24.h>

void setup() {
    pinMode(4, OUTPUT);
    industrialModbus.begin(9600);
    industrialNrf24.begin(1);
    digitalWrite(4, !industrialNrf24.initialized());
}

void loop() {
    industrialModbus.readHolding(1, 0, 4);
    if (industrialModbus.readSucceeded() && industrialNrf24.initialized()) {
        const float moisture = industrialModbus.unsignedValue(0) / 10.0;
        industrialNrf24.send(String("U=") + String(moisture, 1));
        digitalWrite(4, !industrialNrf24.txSucceeded());
    } else {
        digitalWrite(4, HIGH);
    }
    delay(5000);
}
