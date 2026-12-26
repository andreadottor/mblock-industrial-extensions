#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/environment.sh"
temp=$(mktemp -d)
trap 'rm -rf -- "$temp"' EXIT
cd "$root"
flags=(-std=c++11 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined -fno-sanitize-recover=all -I tests/fakes)
"${CXX:-g++}" "${flags[@]}" -I extensions/modbus-rtu/src \
    tests/modbus/modbus_test.cpp extensions/modbus-rtu/src/IndustrialModbus.cpp -o "$temp/modbus"
"$temp/modbus"
echo "Modbus native tests passed"
"${CXX:-g++}" "${flags[@]}" -I extensions/lora/src \
    tests/lora/lora_test.cpp extensions/lora/src/IndustrialLoRa.cpp -o "$temp/lora"
"$temp/lora"
echo "LoRa native tests passed"
"${CXX:-g++}" "${flags[@]}" -I extensions/nrf24/src \
    tests/nrf24/nrf24_test.cpp extensions/nrf24/src/IndustrialNrf24.cpp -o "$temp/nrf24"
"$temp/nrf24"
echo "nRF24 native tests passed"
"${CXX:-g++}" -I tests/oled "${flags[@]}" -I extensions/oled/src \
    tests/oled/oled_test.cpp extensions/oled/src/IndustrialOled.cpp -o "$temp/oled"
"$temp/oled"
echo "OLED native tests passed"
python3 scripts/builder.py check
driver="$toolchain/patched/LoRa/src"
if ! [[ -f "$driver/LoRa.cpp" ]]; then
    echo "Run scripts/setup.sh to test the pinned LoRa driver." >&2
    exit 1
fi
# Compile the wrapper and patched driver against a minimal SPI register fake.
"${CXX:-g++}" -std=c++11 -Wall -Wextra -Wpedantic -fsanitize=undefined \
    -fno-sanitize-recover=all -I tests/integration/fakes -I "$driver" -I extensions/lora/src \
    tests/integration/lora_driver_test.cpp extensions/lora/src/IndustrialLoRa.cpp \
    "$driver/LoRa.cpp" -o "$temp/lora_driver"
"$temp/lora_driver"
echo "LoRa driver polling and CRC tests passed"
python3 tests/packaging/test_mext.py "$toolchain/patched/LoRa" "$rf24"
