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

```sh
bash scripts/setup.sh
bash scripts/test.sh
bash scripts/build.sh
bash scripts/package.sh
```

The generated `dist/` contains two Builder source bundles and a memory report.
The private `.mext` exports require Makeblock Extension Builder. The
Arduino fixtures and six lesson sketches compile locally for
`arduino:avr:uno`. Export, import, mBlock-generated code, and physical
acceptance have their own checklist. Save the visual lesson projects in the
desktop client after import.

The original code is [MIT licensed](LICENSE). The staged LoRa driver includes
its upstream MIT notice. See [sources and specifications](docs/sources.md).
