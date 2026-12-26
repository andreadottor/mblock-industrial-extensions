#include <IndustrialOled.h>

void setup() {
    industrialOled.begin(60);
    if (!industrialOled.ready()) return;

    // Sample values. In a sensor lesson, read them once before starting the frame.
    const float humidity = 42.5;
    const int charge = 75;
    const String description("La serra misura l'umidità del terreno.");
    const String status("Irrigazione in pausa");

    industrialOled.startFrame();
    for (int strip = 0; strip < 8; ++strip) {
        industrialOled.text(0, 0, 102, 1, "Serra smart");
        industrialOled.battery(106, 0, charge);
        industrialOled.line(0, 11, 127, 11);
        industrialOled.text(0, 15, 128, 1, description);
        industrialOled.icon(0, 35, 3);
        industrialOled.number(16, 33, 2, humidity, 1);
        industrialOled.text(68, 33, 60, 2, "%");
        industrialOled.text(0, 56, 128, 1, status);
        industrialOled.sendPage();
    }
}

void loop() {}
