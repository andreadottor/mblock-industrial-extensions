#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/environment.sh"
driver="$toolchain/patched/LoRa"
if ! [[ -f "$driver/src/LoRa.cpp" && -f "$rf24/RF24.cpp" ]]; then
    echo "Run scripts/setup.sh first." >&2
    exit 1
fi
temp=$(mktemp -d)
trap 'rm -rf -- "$temp"' EXIT
mkdir -p "$root/dist"
python3 "$root/scripts/builder.py" package "$temp" "$driver" "$rf24"
for extension in modbus-rtu lora nrf24 oled; do
    tar --sort=name --mtime=@0 --owner=0 --group=0 --numeric-owner \
        -C "$temp" -czf "$root/dist/$extension-builder.tar.gz" "$extension"
done
python3 "$root/scripts/mext.py" build "$root/dist" "$driver" "$rf24"
printf 'Created Builder bundles and structurally validated MEXT candidates in dist/.\n'
