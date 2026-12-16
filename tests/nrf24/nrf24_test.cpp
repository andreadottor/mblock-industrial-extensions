#include "IndustrialNrf24.h"

#include <cassert>
#include <limits>

FakeRadio fakeRadio;

void receive(std::vector<uint8_t> bytes) {
    fakeRadio.incoming = bytes;
    fakeRadio.pending = true;
    industrialNrf24.update();
}

int main() {
    industrialNrf24.send("hello");
    assert(industrialNrf24.error() == 1 && !industrialNrf24.txSucceeded());

    industrialNrf24.begin(std::numeric_limits<double>::quiet_NaN());
    assert(industrialNrf24.error() == 2);
    industrialNrf24.begin(1.5);
    assert(industrialNrf24.error() == 2 && !industrialNrf24.initialized());

    fakeRadio.connected = false;
    industrialNrf24.begin(1);
    assert(industrialNrf24.error() == 3 && !industrialNrf24.initialized());
    fakeRadio.connected = true;
    industrialNrf24.begin(16);
    assert(industrialNrf24.initialized() && fakeRadio.channel == 65);
    assert(fakeRadio.address == std::vector<uint8_t>({'m', 'B', '2', '4', 16}));

    const String maximum(32, 'a');
    industrialNrf24.send(maximum);
    assert(industrialNrf24.txSucceeded() && fakeRadio.listening);
    assert(fakeRadio.sent == std::vector<uint8_t>(32, 'a'));
    for (const String& invalid : {String(), String(33, 'b'), String("a\0b", 3)}) {
        industrialNrf24.send(invalid);
        assert(industrialNrf24.error() == 4 && !industrialNrf24.txSucceeded());
        assert(fakeRadio.sent == std::vector<uint8_t>(32, 'a'));
    }

    fakeRadio.ack = false;
    industrialNrf24.send("x");
    assert(industrialNrf24.error() == 5 && !industrialNrf24.txSucceeded() && fakeRadio.listening);

    receive(std::vector<uint8_t>(32, 'a'));
    assert(industrialNrf24.hasNewMessage() && industrialNrf24.message() == maximum);
    industrialNrf24.update();
    assert(!industrialNrf24.hasNewMessage() && industrialNrf24.message() == maximum);
    for (const auto& malformed : {std::vector<uint8_t>{}, std::vector<uint8_t>(33, 'b'),
                                 std::vector<uint8_t>{'c', 0}}) {
        receive(malformed);
        assert(!industrialNrf24.hasNewMessage() && industrialNrf24.message() == maximum);
        assert(industrialNrf24.error() == 6 && !fakeRadio.pending);
    }

    receive({'o', 'k'});
    assert(industrialNrf24.hasNewMessage() && industrialNrf24.message() == "ok");
    industrialNrf24.begin(1);
    assert(industrialNrf24.error() == 0 && fakeRadio.channel == 5 && fakeRadio.listening);
    assert(!industrialNrf24.hasNewMessage() && industrialNrf24.message().empty());
}
