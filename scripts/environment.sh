#!/usr/bin/env bash
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
toolchain=${INDUSTRIAL_TOOLCHAIN:-"$root/.toolchain"}
export ARDUINO_DIRECTORIES_DATA="$toolchain/data"
export ARDUINO_DIRECTORIES_DOWNLOADS="$toolchain/downloads"
export ARDUINO_DIRECTORIES_USER="$toolchain/user"
export ARDUINO_BUILD_CACHE_PATH="$toolchain/cache"
cli="$toolchain/bin/arduino-cli"
avr_version=1.8.6
lora_version=0.8.0
rf24_version=1.4.11
rf24="$ARDUINO_DIRECTORIES_USER/libraries/RF24"
