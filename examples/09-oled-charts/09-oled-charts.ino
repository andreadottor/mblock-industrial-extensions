#include <IndustrialOled.h>

void setup() {
    industrialOled.begin(60);
    if (!industrialOled.ready()) return;

    industrialOled.startFrame();
    for (int strip = 0; strip < 8; ++strip) {
        industrialOled.text(0, 0, 78, 1, "sin(x)");
        industrialOled.text(86, 0, 42, 1, "Livelli");
        industrialOled.line(0, 36, 79, 36);
        industrialOled.line(0, 12, 0, 60);
        industrialOled.resetCurve();
        for (int x = 0; x < 80; ++x) {
            const int y = round(36 - 20 * sin(x * PI / 40));
            industrialOled.plot(x, y);
        }
        industrialOled.line(84, 60, 127, 60);
        industrialOled.bar(86, 59, 8, 12);
        industrialOled.bar(97, 59, 8, 34);
        industrialOled.bar(108, 59, 8, 20);
        industrialOled.bar(119, 59, 8, 44);
        industrialOled.sendPage();
    }
}

void loop() {}
