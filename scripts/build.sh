#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/environment.sh"
driver="$toolchain/patched/LoRa"
if ! [[ -x "$cli" && -f "$driver/src/LoRa.cpp" && -f "$rf24/RF24.cpp" ]]; then
    echo "Run scripts/setup.sh first." >&2
    exit 1
fi

export LC_ALL=C
build="$root/.toolchain/build"
report="$root/dist/memory.md"
mkdir -p "$build" "$(dirname "$report")"
python3 "$root/scripts/builder.py" fixtures "$build/fixtures" "$driver" "$rf24"
{
    printf '# Arduino Uno R3 memory report\n\n'
    printf '| Sketch | Flash (B / 32256) | Static SRAM (B / 2048) | SRAM remaining (B) | Warnings |\n'
    printf '|---|---:|---:|---:|---:|\n'
} > "$report"

while IFS= read -r -d '' sketch; do
    name=$(basename -- "$(dirname -- "$sketch")")
    echo "Compiling $name"
    args=()
    if [[ "$sketch" == "$root"/examples/* ]]; then
        args=(--library "$root/extensions/modbus-rtu" --library "$root/extensions/lora" --library "$driver"
              --library "$root/extensions/nrf24" --library "$rf24"
              --library "$root/extensions/oled")
    fi
    log="$build/$name.log"
    "$cli" compile --clean --fqbn arduino:avr:uno --warnings all "${args[@]}" \
        --build-path "$build/$name" "$(dirname -- "$sketch")" 2>&1 | tee "$log"
    flash=$(awk '/^Sketch uses / {print $3}' "$log")
    sram=$(awk '/^Global variables use / {print $4}' "$log")
    [[ "$flash" =~ ^[0-9]+$ && "$sram" =~ ^[0-9]+$ ]]
    warnings=$(awk '/warning:/ {count++} END {print count+0}' "$log")
    printf '| %s | %s | %s | %s | %s |\n' "$name" "$flash" "$sram" "$((2048-sram))" "$warnings" >> "$report"
done < <(find "$root/examples" "$build/fixtures" -name '*.ino' -print0 | sort -z)
