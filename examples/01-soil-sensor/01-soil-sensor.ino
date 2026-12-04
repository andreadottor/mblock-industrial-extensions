#include <IndustrialModbus.h>

constexpr uint8_t MoistureLed = 4;
constexpr uint8_t ErrorLed = 5;
float moisture, temperature, conductivity, ph;
uint8_t modbusError;

void setup() {
    pinMode(MoistureLed, OUTPUT);
    pinMode(ErrorLed, OUTPUT);
    industrialModbus.begin(9600);
    industrialModbus.setTimeout(500);
}

void loop() {
    industrialModbus.readHolding(1, 0, 4);
    if (industrialModbus.readSucceeded()) {
        moisture = industrialModbus.unsignedValue(0) / 10.0;
        temperature = industrialModbus.signedValue(1) / 10.0;
        conductivity = industrialModbus.unsignedValue(2);
        ph = industrialModbus.unsignedValue(3) / 10.0;
        modbusError = 0;
        digitalWrite(MoistureLed, moisture < 35.0);
        digitalWrite(ErrorLed, LOW);
    } else {
        modbusError = industrialModbus.error();
        digitalWrite(MoistureLed, LOW);
        digitalWrite(ErrorLed, HIGH);
    }
    delay(1000);
}
