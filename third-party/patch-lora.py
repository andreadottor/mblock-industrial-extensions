"""Apply the polling and CRC changes to the pinned upstream LoRa source."""
import shutil
import sys
from pathlib import Path


def replace_once(path, before, after):
    source = path.read_text()
    if source.count(before) != 1:
        raise SystemExit(f"Unexpected upstream source: {path}")
    path.write_text(source.replace(before, after))


upstream, destination = map(Path, sys.argv[1:])
version = (upstream / "library.properties").read_text().splitlines()
if "version=0.8.0" not in version:
    raise SystemExit("Expected upstream LoRa 0.8.0")
destination.mkdir(parents=True, exist_ok=True)
for filename in ("library.properties", "LICENSE"):
    shutil.copyfile(upstream / filename, destination / filename)
(destination / "src").mkdir(exist_ok=True)
for filename in ("LoRa.h", "LoRa.cpp"):
    shutil.copyfile(upstream / "src" / filename, destination / "src" / filename)
replace_once(destination / "src" / "LoRa.h", "  int endPacket(bool async = false);",
             "  int endPacket(bool async = false);\n  bool packetSent();")
replace_once(destination / "src" / "LoRa.cpp", "bool LoRaClass::isTransmitting()",
             """bool LoRaClass::packetSent()
{
  // Reject a disconnected radio even if the SPI bus reads all ones.
  if (readRegister(REG_VERSION) != 0x12 || !(readRegister(REG_IRQ_FLAGS) & IRQ_TX_DONE_MASK)) {
    return false;
  }
  writeRegister(REG_IRQ_FLAGS, IRQ_TX_DONE_MASK);
  return true;
}

bool LoRaClass::isTransmitting()""")
replace_once(destination / "src" / "LoRa.cpp",
             """  } else if (readRegister(REG_OP_MODE) != (MODE_LONG_RANGE_MODE | MODE_RX_SINGLE)) {""",
             """  } else if (readRegister(REG_OP_MODE) != (MODE_LONG_RANGE_MODE | MODE_RX_CONTINUOUS) &&
             readRegister(REG_OP_MODE) != (MODE_LONG_RANGE_MODE | MODE_RX_SINGLE)) {""")
replace_once(destination / "src" / "LoRa.cpp",
             "#define REG_PKT_RSSI_VALUE       0x1a",
             """#define REG_PKT_RSSI_VALUE       0x1a
#define REG_HOP_CHANNEL          0x1c
#define CRC_ON_PAYLOAD_MASK      0x40""")
replace_once(destination / "src" / "LoRa.cpp",
             "  if ((irqFlags & IRQ_RX_DONE_MASK) && (irqFlags & IRQ_PAYLOAD_CRC_ERROR_MASK) == 0) {",
             """  // Explicit headers carry the TX CRC setting. Reject frames without a payload CRC.
  if ((irqFlags & IRQ_RX_DONE_MASK) && (irqFlags & IRQ_PAYLOAD_CRC_ERROR_MASK) == 0 &&
      (_implicitHeaderMode || (readRegister(REG_HOP_CHANNEL) & CRC_ON_PAYLOAD_MASK))) {""")
replace_once(destination / "src" / "LoRa.cpp",
             "    // set FIFO address to current RX address\n"
             "    writeRegister(REG_FIFO_ADDR_PTR, readRegister(REG_FIFO_RX_CURRENT_ADDR));\n",
             """    // Empty frames have no payload to read. Leave continuous RX running.
    if (packetLength == 0) {
      return 0;
    }

    // set FIFO address to current RX address
    writeRegister(REG_FIFO_ADDR_PTR, readRegister(REG_FIFO_RX_CURRENT_ADDR));
""")
replace_once(destination / "src" / "LoRa.cpp",
             "  // put in standby mode\n  idle();\n\n  if (implicitHeader) {",
             """  // Stop RX before dropping its flags and reusing the shared FIFO for TX.
  idle();
  writeRegister(REG_IRQ_FLAGS, IRQ_RX_DONE_MASK | IRQ_PAYLOAD_CRC_ERROR_MASK);

  if (implicitHeader) {""")
