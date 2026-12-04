# mBlock Industrial Extensions

Two independent open-source device extensions for **Arduino Uno R3** in
**mBlock 5 desktop Upload mode**. Students program the application with
visual blocks. The Arduino C++ libraries implement hardware communication.

| Extension | Blocks | Reference hardware |
|---|---:|---|
| Modbus RTU for mBlock | 11 | DFR0259 in AUTO, SEN0604, or another 8N1 Modbus RTU device with FC03/FC04 |
| LoRa for mBlock | 17 | Dragino 868 MHz LoRa Shield or a level-shifted SX1276/RFM95 breakout, point-to-point |

## Start here

- **Docenti e studenti** · [Installazione in mBlock](docs/installation.md),
  [collegamenti](docs/wiring.md) e [cinque lezioni in italiano](docs/teaching-guide.md).
- **Extension maintainers** · [Export through Makeblock](docs/mblock-extension-builder.md),
  [architecture and dependency versions](docs/architecture.md), and
  [verification and memory measurements](docs/verification.md).
- **Bench tests** · [Pinout and coexistence](docs/hardware.md),
  [Modbus contract](docs/modbus-rtu.md), [LoRa contract and RF conditions](docs/lora.md),
  and [acceptance plan](docs/hardware-test-plan.md).

## Install in mBlock 5

Use the verified `modbus-rtu.mext` and `lora.mext` from
[GitHub Releases](https://github.com/andreadottor/mblock-industrial-extensions/releases)
when available. Follow the [Italian installation guide](docs/installation.md)
to import them, add them to Arduino Uno and use the blocks in Upload mode.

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
deterministic desktop candidates `dist/modbus-rtu.mext` and `dist/lora.mext`,
plus two Builder source bundles. The build writes `dist/memory.md`.
CI supplies the candidates as test artifacts. See the [format analysis](docs/mext-format.md)
and [three-block probe](docs/prototype/README.md) for reproduction and validation.

Desktop import, mBlock-generated Arduino code and physical acceptance are
pending. The [maintainer guide](docs/mblock-extension-builder.md) covers the
official export fallback and the release process.

The original code is [MIT licensed](LICENSE). The staged LoRa driver includes
its upstream MIT notice. See [sources and specifications](docs/sources.md).
