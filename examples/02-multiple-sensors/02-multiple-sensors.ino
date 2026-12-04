#include <IndustrialModbus.h>

struct SoilReading {
    float moisture, temperature, conductivity, ph;
    uint8_t error;
};

SoilReading firstSoil, secondSoil;

void readSoil(uint8_t device, SoilReading& soil) {
    industrialModbus.readHolding(device, 0, 4);
    soil.error = industrialModbus.error();
    if (industrialModbus.readSucceeded()) {
        soil.moisture = industrialModbus.unsignedValue(0) / 10.0;
        soil.temperature = industrialModbus.signedValue(1) / 10.0;
        soil.conductivity = industrialModbus.unsignedValue(2);
        soil.ph = industrialModbus.unsignedValue(3) / 10.0;
    }
}

void setup() {
    pinMode(4, OUTPUT);
    pinMode(5, OUTPUT);
    industrialModbus.begin(9600);
    industrialModbus.setTimeout(500);
}

void loop() {
    readSoil(1, firstSoil);
    digitalWrite(4, firstSoil.error != 0);
    readSoil(2, secondSoil);
    digitalWrite(5, secondSoil.error != 0);
    delay(1000);
}
