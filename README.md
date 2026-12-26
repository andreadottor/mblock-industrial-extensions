# mBlock Industrial Extensions

[![Arduino Uno verification](https://github.com/andreadottor/mblock-industrial-extensions/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/andreadottor/mblock-industrial-extensions/actions/workflows/ci.yml)

## Download

- [Modbus RTU nightly (.mext)](https://github.com/andreadottor/mblock-industrial-extensions/releases/download/nightly/modbus-rtu.mext)
- [LoRa nightly (.mext)](https://github.com/andreadottor/mblock-industrial-extensions/releases/download/nightly/lora.mext)
- [Latest stable release, when available](https://github.com/andreadottor/mblock-industrial-extensions/releases/latest)

For the nRF24L01+ course, start with the [Italian teacher guide](docs/nrf24-teacher.md).
The [Builder procedure](docs/mblock-extension-builder.md#nrf24-export) explains
how to prepare the official extension. The local build also produces an
offline desktop candidate for testing.

In **mBlock 5 desktop**, add **Arduino Uno** under **Devices**, drag the downloaded
`.mext` files into the window, and add them under **Extensions → Device Extensions**.
Select **Upload** mode to use the blocks. [Installation guide in Italian](docs/installation.md)

Nightly builds pass automated tests, Arduino Uno compilation and MEXT structural
checks. Desktop compatibility and hardware acceptance require separate testing.
Versioned releases stay in draft until acceptance is confirmed.

Four independent open-source device extensions for **Arduino Uno R3** in
**mBlock 5 desktop Upload mode**. Students program the application with
visual blocks. The Arduino C++ libraries implement hardware communication.

| Extension | Blocks | Reference hardware |
|---|---:|---|
| Modbus RTU for mBlock | 11 | DFR0259 in AUTO, SEN0604, or another 8N1 Modbus RTU device with FC03/FC04 |
| LoRa for mBlock | 17 | Dragino 868 MHz LoRa Shield or a level-shifted SX1276/RFM95 breakout, point-to-point |
| nRF24L01+ for mBlock | 8 | Two nRF24L01+ PA+LNA modules at 2.4 GHz, point-to-point |
| OLED SH1106 for mBlock | 17 | 1.3-inch 128×64 I²C display at 0x3C or 0x3D |

## Start here

- **Docenti e studenti** · [Installazione in mBlock](docs/installation.md),
  [collegamenti](docs/wiring.md) e [cinque lezioni in italiano](docs/teaching-guide.md).
- **Display OLED** · [Guida in italiano](docs/oled-teacher.md),
  [scheda progetto](examples/08-oled-project/README.md) e [grafici](examples/09-oled-charts/README.md).
- **Extension maintainers** · [Export through Makeblock](docs/mblock-extension-builder.md),
  [architecture and dependency versions](docs/architecture.md), and
  [verification and memory measurements](docs/verification.md).
- **Bench tests** · [Pinout and coexistence](docs/hardware.md),
  [Modbus contract](docs/modbus-rtu.md), [LoRa contract and RF conditions](docs/lora.md),
  [OLED contract](docs/oled.md) and [acceptance plan](docs/hardware-test-plan.md).

## Compile and package on Ubuntu or Paseo

Run these commands from the repository root in the Paseo workspace terminal.
Node.js is required by the JavaScript runtime tests. The packager itself uses
the Python 3 standard library.

```sh
bash scripts/setup.sh
bash scripts/test.sh
bash scripts/build.sh
bash scripts/package.sh
```

The Paseo **package** script also runs `scripts/package.sh`. The command writes
deterministic desktop candidates `dist/modbus-rtu.mext`, `dist/lora.mext`
`dist/nrf24.mext` and `dist/oled.mext`, plus four Builder source bundles. The build writes `dist/memory.md`.
CI supplies the four candidates as test artifacts and publishes the Modbus and LoRa candidates in the Nightly Build
pre-release on successful builds of `main`. See the [format analysis](docs/mext-format.md)
and [three-block probe](docs/prototype/README.md) for reproduction and validation.

Desktop import, mBlock-generated Arduino code and the physical radio tests are
pending. The teacher reports successful Modbus operation. The [maintainer guide](docs/mblock-extension-builder.md) covers the
official export fallback and the release process.

The original code is [MIT licensed](LICENSE). The staged LoRa driver includes
its upstream MIT notice. The nRF24 bundle includes RF24 under GPL-2.0.
See [sources and specifications](docs/sources.md).
