# nRF24L01+ point-to-point contract

The nRF24L01+ Device Extension targets the Arduino Uno R3 in mBlock 5 desktop
Upload mode. It uses RF24 1.4.11, hardware SPI on D11–D13 at 4 MHz, CE on D9,
CSN on D10 and polling. Leave IRQ physically disconnected. Use either nRF24
or the reference LoRa hardware on a given Uno because both use D9 and D10.
Modbus RTU with the DFR0259 in AUTO can use the same Uno as nRF24. Check
wiring and supply under load before classroom use.

| Block | Behavior |
|---|---|
| Start nRF24 group | Select an integer from 1 to 16. Both nodes use the same group. A valid start attempt resets cached RX and the last TX result. An invalid group leaves the current configuration and results intact. |
| nRF24 ready? | Reports the outcome of the last valid start attempt. |
| Send nRF24 message | Sends one text payload of 1–32 bytes. Rejects empty text, embedded NUL or oversize text as a whole. Returns the radio to listening after an attempted transmission. |
| Last nRF24 send acknowledged? | True when the sending radio received a hardware ACK. The receiving sketch may still need to process the packet. |
| Check nRF24 reception | Polls at most one packet and clears the freshness flag before polling. A valid packet replaces cached text and sets the flag. |
| New nRF24 message received? | Read after each reception check. Reading the flag or the cached text does not consume them. |
| Last nRF24 message received | Last valid text, initially empty. A missing or malformed packet leaves the previous text intact. |
| Last nRF24 error code | Result of the latest start, send or reception that encountered a packet or occurred before initialization. An idle poll preserves the error. |

| Code | Meaning |
|---|---|
| 0 | Success |
| 1 | Radio has not been initialized |
| 2 | Invalid group |
| 3 | Radio initialization failed |
| 4 | Invalid outgoing text |
| 5 | No acknowledgement received |
| 6 | Invalid incoming payload |

UTF-8 characters may occupy multiple bytes. The extension forwards text
bytes without validating UTF-8. Invalid RX widths flush the hardware receive
FIFO because the next payload boundary cannot be trusted. Poll frequently
and use one talking node at a time. A lost ACK can leave the sender reporting
failure even though the receiver got the message.

Groups use RF channel 5 + 4 × (group − 1), with address bytes
`{'m', 'B', '2', '4', group}`. The group changes channel and address.
All pairs use 1 Mbps, minimum RF24 PA setting, dynamic payloads, CRC-16 and
hardware auto-ACK with up to five retries. The group is a classroom pairing
setting. Overlapping traffic, 2.4 GHz interference and poor power can still
cause losses.

RF24 is distributed under GPL-2.0. The source bundle and desktop candidate
include its AVR sources and license. The separate project sources retain
their MIT license. The staged RF24 filenames are prefixed to avoid discovery
of a second copy from the Arduino library installation.

[RF24 1.4.11 API](https://rf24.readthedocs.io/en/v1.4.11/classRF24.html) ·
[RF24 power and signal notes](https://nrf24.github.io/RF24/md_COMMON__ISSUES.html)
