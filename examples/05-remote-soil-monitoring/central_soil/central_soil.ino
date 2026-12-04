#include <IndustrialLoRa.h>

float fields[5];

bool parseMeasurements() {
    uint8_t field = 0;
    uint8_t digits = 0;
    float magnitude = 0;
    float scale = 1;
    bool decimal = false;
    bool negative = false;
    const uint8_t length = industrialLoRa.length();
    for (uint8_t index = 0; index <= length; ++index) {
        const uint8_t byte = index == length ? ';' : industrialLoRa.messageByte(index);
        if (byte == ';') {
            if (!digits || field == 5 || (decimal && scale == 1)) {
                return false;
            }
            fields[field++] = (negative ? -magnitude : magnitude) / scale;
            digits = 0;
            magnitude = 0;
            scale = 1;
            decimal = negative = false;
        } else if (byte == '-' && !digits && !decimal && !negative) {
            negative = true;
        } else if (byte == '.' && digits && !decimal) {
            decimal = true;
        } else if (byte >= '0' && byte <= '9' && digits < 8) {
            magnitude = magnitude * 10 + (byte - '0');
            ++digits;
            if (decimal) {
                scale *= 10;
            }
        } else {
            return false;
        }
    }
    return field == 5 && fields[0] == 1;
}

void setup() {
    pinMode(4, OUTPUT);
    pinMode(5, OUTPUT);
    Serial.begin(9600);
    industrialLoRa.begin(868.3);
    digitalWrite(5, !industrialLoRa.initialized());
}

void loop() {
    industrialLoRa.update();
    if (industrialLoRa.hasNewMessage()) {
        const bool valid = parseMeasurements();
        digitalWrite(5, !valid);
        digitalWrite(4, valid && fields[1] < 35.0);
        if (valid) {
            Serial.println(industrialLoRa.message());
        }
    }
}
