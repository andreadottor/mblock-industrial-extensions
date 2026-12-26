#include <IndustrialOled.h>
#include <Wire.h>

#include <array>
#include <cassert>
#include <climits>

FakeWire Wire;
using Screen = std::array<uint8_t, 1024>;

Screen readScreen(size_t first) {
    Screen result{};
    for (int page = 0; page < 8; ++page) {
        const auto& position = Wire.transactions.at(first++).bytes;
        assert((position == std::vector<uint8_t>{0, uint8_t(0xb0 + page), 2, 0x10}));
        for (int chunk = 0; chunk < 8; ++chunk) {
            const auto& data = Wire.transactions.at(first++).bytes;
            assert(data.size() == 17 && data[0] == 0x40);
            for (int i = 0; i < 16; ++i) result[128 * page + 16 * chunk + i] = data[i + 1];
        }
    }
    return result;
}

template <typename Draw>
Screen render(Draw draw) {
    Wire.transactions.clear();
    industrialOled.startFrame();
    for (int page = 0; page < 8; ++page) {
        draw();
        industrialOled.sendPage();
    }
    industrialOled.sendPage();
    assert(Wire.transactions.size() == 72);
    return readScreen(0);
}

bool lit(const Screen& screen, int x, int y) {
    return screen[128 * (y / 8) + x] & (1 << (y % 8));
}

void initializesAndRecovers() {
    industrialOled.begin(120);
    assert(!industrialOled.ready() && Wire.transactions.empty());
    Wire.failAt = 1;
    industrialOled.begin(60);
    assert(!industrialOled.ready() && Wire.transactions.size() == 1);
    Wire = {};
    industrialOled.begin(61);
    assert(industrialOled.ready() && Wire.timeout == 25000 && Wire.resetOnTimeout);
    assert(Wire.transactions.size() == 74);
    for (const auto& tx : Wire.transactions) assert(tx.address == 61);
    assert(Wire.transactions.front().bytes[1] == 0xae);
    assert(readScreen(1) == Screen{});
    assert((Wire.transactions.back().bytes == std::vector<uint8_t>{0, 0xaf}));
    industrialOled.contrast(300);
    assert((Wire.transactions.back().bytes == std::vector<uint8_t>{0, 0x81, 255}));
    industrialOled.power(0);
    assert(Wire.transactions.back().bytes[1] == 0xae);
    Wire.failAt = 79;
    industrialOled.startFrame();
    industrialOled.sendPage();
    industrialOled.sendPage();
    assert(!industrialOled.ready() && Wire.transactions.size() == 79);
    Wire = {};
    industrialOled.begin(60);
    assert(industrialOled.ready() && Wire.transactions[0].address == 60);
}

void wrapsAndScalesText() {
    auto wrapped = render([] { industrialOled.text(2, 5, 24, 1, "ab cde fghij"); });
    auto positioned = render([] {
        industrialOled.text(2, 5, 24, 1, "ab\r\ncde\nfghi\nj");
    });
    assert(wrapped == positioned && lit(wrapped, 2, 10));
    auto accents = render([] { industrialOled.text(0, 0, 128, 1, "àèéìòù°"); });
    assert(lit(accents, 1, 0) && lit(accents, 15, 0) && lit(accents, 36, 1));
    assert(!lit(accents, 42, 0));
    auto scaled = render([] { industrialOled.text(0, 0, 12, 2, "A"); });
    assert(lit(scaled, 0, 2) && lit(scaled, 1, 3) && lit(scaled, 9, 13));
    assert(render([] { industrialOled.text(124, 0, 128, 1, "A"); }) == Screen{});
    assert(render([] { industrialOled.number(0, 0, 1, -3.25, 2); }) ==
           render([] { industrialOled.text(0, 0, 128, 1, "-3.25"); }));
    assert(render([] { industrialOled.number(0, 0, 1, 1e30, 2); }) ==
           render([] { industrialOled.text(0, 0, 128, 1, "?"); }));
    assert(render([] { industrialOled.text(0, 0, 128, 1, String("ciao")); }) ==
           render([] { industrialOled.text(0, 0, 128, 1, "ciao"); }));
}

void drawsClippedGraphics() {
    auto shapes = render([] {
        industrialOled.line(-2, -2, 70, 70);
        industrialOled.rectangle(90, 6, 9, 7, 0);
        industrialOled.circle(80, 32, 4, 1);
        industrialOled.circle(100, 32, 4, 0);
        industrialOled.bar(120, 63, 12, 10);
        industrialOled.pixel(127, 63, 0);
        industrialOled.line(INT_MIN, INT_MAX, INT_MIN, INT_MIN);
    });
    for (int i = 0; i < 64; ++i) assert(lit(shapes, i, i));
    assert(lit(shapes, 90, 8) && !lit(shapes, 91, 8) && lit(shapes, 98, 12));
    assert(lit(shapes, 80, 32) && lit(shapes, 100, 28) && !lit(shapes, 100, 32));
    assert(lit(shapes, 120, 54) && !lit(shapes, 120, 53) && !lit(shapes, 127, 63));
}

void drawsIndicatorsAndIndependentCurves() {
    auto screen = render([] {
        industrialOled.battery(0, 0, 50);
        industrialOled.battery(30, 0, -1);
        industrialOled.battery(60, 0, 120);
        industrialOled.icon(90, 0, 1);
        industrialOled.icon(102, 0, 2);
        industrialOled.icon(116, 0, 3);
        industrialOled.plot(0, 16);
        industrialOled.plot(32, 48);
        industrialOled.resetCurve();
        industrialOled.plot(64, 32);
        industrialOled.plot(127, 32);
    });
    assert(lit(screen, 9, 4) && !lit(screen, 10, 4) && lit(screen, 21, 4));
    assert(!lit(screen, 32, 4) && lit(screen, 77, 4));
    assert(lit(screen, 93, 7) && lit(screen, 107, 0) && lit(screen, 120, 0));
    assert(lit(screen, 16, 32) && !lit(screen, 48, 40) && lit(screen, 100, 32));
    assert(render([] {}) == Screen{});
}

int main() {
    initializesAndRecovers();
    wrapsAndScalesText();
    drawsClippedGraphics();
    drawsIndicatorsAndIndependentCurves();
}
