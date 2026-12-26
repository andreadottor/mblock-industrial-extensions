# Architecture and build

Each device extension exposes one namespaced-by-prefix global instance and
calls it directly from its Upload blocks. There is one hardware UART
controller and one SPI radio per Uno. The libraries have no shared globals.
The Modbus transport owns `Serial`. The radio polls IRQ flags over hardware SPI.
The OLED uses the Arduino AVR Wire library and its TWI interrupt on A4/A5.
Lessons own the calculations, parsing, thresholds and transmission
schedule. The same source compiles as an Arduino library and as a set of
sketch-local Builder source files.

## Library selection

- **ModbusMaster 2.0.1 (Apache-2.0).** Uses Arduino Stream and exposes common
  status codes, but its response timeout is a 2000 ms constant, request and
  response storage include two 64-word member buffers and a 256-byte local
  ADU, and the receive code does not expose a distinct partial-frame timeout.
  Its exception branch precedes CRC validation in the selected version.
- **DFRobot_RTU (MIT).** Uses Arduino Stream and has configurable timeout
  and an AUTO-compatible no-DE mode. The packet implementation allocates
  request and response memory dynamically and groups receive errors. Its
  example prints to UART independently of the library, which does not fit
  the dedicated Modbus UART here.
- The implemented Modbus subset is read-only and needs a 37-byte stack receive
  buffer, an eight-byte request, and 32 persistent data bytes. It has no heap
  storage. No upstream Modbus implementation is redistributed.
- **arduino-LoRa 0.8.0 (MIT)** handles SX127x SPI and packet handling. The pinned
  release is used reproducibly via Arduino Library Manager. The project
  applies small source changes: expose a read-and-clear TX completion
  operation, keep continuous RX during empty polls or zero-length frames,
  require a payload CRC for explicit-header frames, and clear unread RX
  indications before TX reuses the FIFO.
  This preserves the driver and avoids a DIO0 interrupt or the unbounded
  synchronous transmit path. The source remains under upstream MIT with
  the original attribution. No proprietary Makeblock component is included.
- LoRa uses a persistent 65-byte NUL-terminated buffer and up to 64 bytes on
  stack to stage a received message. The C++ wrapper doesn't allocate.
  The String reporter creates a bounded Arduino String at the mBlock
  language boundary. Joins and user variables can allocate additional memory.

- The SH1106 driver uses the pinned core's Wire library and one 128-byte
  drawing page. The font resides in Flash. The lesson repeats drawing for
  each of eight pages using a single snapshot of application data. See the
  [OLED contract](oled.md) for the page lifecycle and I²C transactions.

## Reproducible verification

Linux x86_64 or aarch64, Bash, GNU core tools, curl, a native C++ compiler with
UBSan (GCC or Clang), and Python 3 are sufficient. Setup installs Arduino
CLI **1.3.1** with release SHA-256 verification, Arduino AVR **1.8.6** and LoRa
**0.8.0**. AVR 1.8.6 resolves AVR GCC 7.3.0-atmel3.6.1-arduino7 in the measured
Linux x86_64 installation. CMake, Node.js and Arduino IDE are unnecessary.

```sh
bash scripts/setup.sh
bash scripts/test.sh
bash scripts/build.sh
bash scripts/package.sh
```

All dependencies default to the ignored worktree directory `.toolchain/`.
`INDUSTRIAL_TOOLCHAIN` can point at an absolute, writable, project-specific
cache. If reusing it for several worktrees, finish one setup before starting
another. Subsequent setup calls reuse installed versions and reapply the
small driver patch from unmodified upstream sources. Paseo 0.18.2 is the
local CLI version. The committed `paseo.json` uses the documented
`worktree.setup` and finite command scripts; no persistent task or teardown
hook is required. Existing checkouts can run setup directly. New worktrees
based on a commit containing the configuration run setup at creation.

CI runs the same commands and uploads the four Builder input bundles and the
memory report. Local fixtures compile the substituted commands/reporters,
including repeated blocks and String input expressions, with the exact staged
source layout. Native tests use timed fake UART input and a fake radio at
the wrapper boundary. Compile verification cannot exercise the mBlock
generator, radio hardware or electrical behavior. See [measurements](verification.md).
