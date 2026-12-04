# Hardware and coexistence

The target is Uno R3, ATmega328P at 16 MHz, 5 V I/O, 32 KiB Flash
(32,256 bytes for sketches with the stock bootloader) and 2 KiB SRAM.
The RS485 reference is DFR0259 in AUTO with SEN0604. The radio reference
is the 868 MHz Dragino LoRa Shield wired for Uno SPI, or an 868 MHz
SX1276/RFM95 breakout with regulated 3.3 V and suitable level translation.

| Uno connection | DFR0259 in AUTO | LoRa reference and constraints |
|---|---|---|
| D0 / RX | Hardware UART RX | Reserved for UART |
| D1 / TX | Hardware UART TX | Reserved for UART |
| D2 / INT0 | Direction control in **MANUAL** only | Dragino v1.4 routes DIO0 through a buffer and R5 to D2. The firmware does not require this connection or configure a LoRa ISR |
| D3–D8 | Unused by AUTO | Optional rewired control pins. D4/D5 are example LEDs |
| D9 | Unused | Dragino v1.4 routes RESET through R7 to D9. Inspect other revisions |
| D10 / SS | Unused | Dragino v1.4 selects D10 through the R9 position. Confirm the fitted link. Hardware SS must remain an output even if CS is moved |
| D11 / MOSI | Unused | Hardware SPI MOSI |
| D12 / MISO | Unused | Hardware SPI MISO |
| D13 / SCK | Unused | Hardware SPI clock. The built-in LED shares this pin |
| A0–A5 | Unused | Optional digital control pins 14–19 |
| SPI/ICSP header | Unused | Same hardware SPI signals as D11–D13 |
| 5 V / IOREF | Shield logic from Uno | Dragino shield is specified for 5 V/3.3 V Arduino I/O. Verify the input power routing and IOREF on your revision |
| 3.3 V | Unused | Use a separate regulator for a bare module. Uno's 3.3 V pin is rated 50 mA |
| GND | Common reference with SEN0604 supply | Common with radio supply and level shifters |
| Uno RESET | Pass-through when present | Keep the Uno programming reset separate from radio RESET |
| A/B screw terminal | Differential bus | No connection |
| SEN0604 supply | Separate DC 5–30 V at probe | No connection |

Configure DFR0259 in **AUTO** before enabling a stacked radio. D2 has a
physical connection on both boards on some revisions. A software setting
of DIO0 = −1 does not physically disconnect it. Before stacking, check board
revisions, the direction switch, connector clearance, continuity and unused
Dragino DIO jumpers. Keep the two boards from driving the same pin. If
continuity or the AUTO isolation is uncertain, route the Dragino via a
header adapter/jumpers with D2 (and unused DIOs) left physically disconnected,
or use a 3.3 V breakout with level shifters on the same Uno. A DIO0 connection
offers no feature in this polling implementation.

The DFR0259 uses D0/D1 also used by the Uno USB serial bridge and bootloader.
Switch to **PROG/OFF** to upload and **RUN/ON** to operate. Avoid opening a
serial monitor or sending USB serial traffic to the Modbus Uno in RUN.
The central LoRa-only Uno may use serial output. Both reference circuits
require bench verification under transmit load before stacking in service.

[Uno R3 specifications](https://docs.arduino.cc/hardware/uno-rev3/) ·
[DFR0259 AUTO](https://wiki.dfrobot.com/dfr0259/docs/18193) ·
[DFR0259 MANUAL and D2](https://wiki.dfrobot.com/dfr0259/docs/18192) ·
[Dragino shield datasheet](https://www.dragino.com/downloads/downloads/LoraShield/Datasheet_LoraShield.pdf) ·
[Dragino v1.4 schematic](https://github.com/dragino/Lora/blob/master/Lora%20Shield/hardware/v1.4/Lora%20Shield%20v1.4.sch.pdf)
