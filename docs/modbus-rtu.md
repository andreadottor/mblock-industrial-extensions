# Modbus RTU contract

The Uno is the only Modbus client. Use 8N1 with a matching device baud rate in
the range 1200–115200. The sensor reference uses 9600. The API supports FC03
holding registers and FC04 input registers, addresses 1–247 and PDU register
addresses 0–65535. One transaction can request 1–16 consecutive registers.
The first returned value is always index 0, even when the start register is
elsewhere in the device map. Check **last Modbus read succeeded?** before
using cached data. A failed read clears both the count and the previous
exception. Reporters never transmit. An unavailable index returns 0. With
a valid cache an invalid index records error 10 while preserving read success.
With no cache, an invalid index leaves the original error intact.

The timeout defaults to 500 ms and accepts 20–5000 ms. It starts before bus
quieting and includes UART send time, receive time and the frame-closing
silence. At low baud a very short timeout may expire before transmission.
Up to 19,200 baud the receive timing uses 1.5 character times for an
in-frame gap and four character times to delimit frames, accommodating
the 8N1 SEN0604. Above 19,200 the reference gap values are 750 µs and
1,750 µs. A character time allowance accounts for UART read timestamps
observed at byte completion. The AVR implementation reads from the hardware
UART queue, so exact inter-byte timing cannot be reconstructed if other
code stalls interrupts or leaves multiple bytes queued. The baud timing
and shield turnaround need physical verification. The serial line
specification recommends parity or two stop bits for interoperable
networks. This version targets devices configured for 8N1.

| Code | Meaning |
|---:|---|
| 0 | No error |
| 1 | Client not initialized |
| 2 | Device address outside 1–247 or non-integer |
| 3 | Invalid baud, timeout, register start, count or span |
| 4 | Bus quiet/deadline failure or no response bytes |
| 5 | CRC mismatch on a structurally plausible frame |
| 6 | CRC-valid response for the wrong device |
| 7 | CRC-valid response with wrong function |
| 8 | Incomplete, malformed, or interrupted response |
| 9 | Valid Modbus exception. Read its numeric code separately |
| 10 | Invalid index into an existing result |
| 11 | Valid Modbus quantity exceeds the local 16-register capacity, or incoming frame overflows its buffer |

The last exception is zero unless the last transaction returned a
CRC-valid exception. An expected exception function with a zero exception code
yield a malformed-frame error. A timeout does not diagnose the underlying
wiring problem. The protocol cannot uniquely correlate an extremely late
reply to a later identical request on the same line.

## SEN0604 map

Defaults are address 1, 9600, 8N1, FC03. Send one read starting at zero
with quantity four. The table applies only to the SEN0604 example.

| Device register | Cached index | Measurement | Block arithmetic |
|---|---:|---|---|
| 0x0000 | 0 | Moisture, % | unsigned ÷ 10 |
| 0x0001 | 1 | Temperature, °C | signed ÷ 10 |
| 0x0002 | 2 | Conductivity, µS/cm | unsigned |
| 0x0003 | 3 | pH | unsigned ÷ 10 |

The published reference response includes temperature word `FF9B`, or −101
as a signed integer, meaning −10.1 °C. With the other three values it
represents 65.8%, 1000 µS/cm and pH 5.6. DFRobot lists addresses 248–254
in its device address register. The extension supports only 1–247.

### Commission a second probe

Use an external USB–RS485 adapter and a Modbus RTU commissioning tool
with FC06 Write Single Register. The DFRobot protocol reference defines
FC06 and the writable device address register at PDU offset `0x07D0`
(decimal 2000, labeled 42001 in one-based register notation).

1. Disconnect every other sensor and the Arduino client. Connect the
   adapter's A, B and reference GND and power the single probe.
2. With 9600/8N1, read FC03 from known address 1 to confirm the connection.
   Send FC06 to address 1, register offset 2000, value 2. A raw RTU tool
   can send the hex frame `01 06 07 D0 00 02 08 86` including wire-order CRC.
3. Query FC03 at address 2 and repeat after power cycling to confirm
   persistence on the actual revision. Label the probe. Reconnect address 1
   only after both sensors respond independently. Keep the two probes at
   the same baud rate. All student scripts use read blocks only.

[DFRobot protocol and register map](https://wiki.dfrobot.com/sen0604/docs/20297) ·
[Modbus Organization specifications](https://www.modbus.org/modbus-specifications)
