#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/environment.sh"
need() { command -v "$1" >/dev/null || { echo "Missing required command: $1" >&2; exit 1; }; }
need "${CXX:-g++}"
need python3
version=1.3.1
mkdir -p "$toolchain/bin"
if ! [[ -x "$cli" ]] || ! "$cli" version | grep -q "Version: $version "; then
    need curl
    case "$(uname -s):$(uname -m)" in
        Linux:x86_64) arch=64bit; sha=376428d7d45be640c00812a71612e1742edc2f5f9ee3742a2d6da7870e079588 ;;
        Linux:aarch64) arch=ARM64; sha=cf4f668b1add7a20310d79e83a1f3eb148031f95e5673d9171c65f5e9a126a94 ;;
        *) echo "Use Linux x86_64 or aarch64 for automatic CLI setup." >&2; exit 1 ;;
    esac
    tmp=$(mktemp -d "$toolchain/install.XXXXXX")
    trap 'rm -rf -- "$tmp"' EXIT
    curl -fsSL --retry 3 "https://downloads.arduino.cc/arduino-cli/arduino-cli_${version}_Linux_${arch}.tar.gz" -o "$tmp/cli.tgz"
    printf '%s  %s\n' "$sha" "$tmp/cli.tgz" | sha256sum --check
    tar -xzf "$tmp/cli.tgz" -C "$tmp" arduino-cli
    mv -- "$tmp/arduino-cli" "$cli"
fi
core="$ARDUINO_DIRECTORIES_DATA/packages/arduino/hardware/avr/$avr_version"
library="$ARDUINO_DIRECTORIES_USER/libraries/LoRa/library.properties"
if ! [[ -f "$core/platform.txt" ]] || ! grep -Fxsq "version=$lora_version" "$library" ||
    ! grep -Fxsq "version=$rf24_version" "$rf24/library.properties"; then
    "$cli" core update-index
    [[ -f "$core/platform.txt" ]] || "$cli" core install "arduino:avr@$avr_version"
    grep -Fxsq "version=$lora_version" "$library" || "$cli" lib install "LoRa@$lora_version"
    grep -Fxsq "version=$rf24_version" "$rf24/library.properties" || "$cli" lib install "RF24@$rf24_version"
fi
"$cli" version
"$cli" core list
python3 "$root/third-party/patch-lora.py" "$ARDUINO_DIRECTORIES_USER/libraries/LoRa" "$toolchain/patched/LoRa"
