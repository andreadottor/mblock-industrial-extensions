# LoRa point-to-point contract

Configure pins before initialization. The defaults are CS D10, RESET D9
and DIO0 −1 (unconnected in software). Pin values are Arduino digital
numbers. Reserve D0–D1 and D11–D13. RESET can be −1 for hardware with a
reliable external reset. DIO0 is accepted for wiring descriptions and
forwarded to the driver, but polling never attaches an interrupt or reads
DIO0. A live pin change requires a reset of the Uno. Frequency is configured
via the initialization block. Power, SF, bandwidth and sync word can be
set before or after initialization. Change settings symmetrically at both
nodes.

| Setting | Default | Accepted values |
|---|---:|---|
| Center frequency | 868.3 MHz | 868.0–868.6 MHz, with half the nominal bandwidth plus a 10 kHz guard on each side inside the sub-band |
| Conducted TX power | 10 dBm | Integer 2–10 dBm on PA_BOOST |
| Spreading factor | 7 | Integers 7–12, explicit header |
| Bandwidth | 125 kHz | 125, 250, 500 kHz, subject to center frequency |
| Sync word | 18 (0x12) | Integer 0–255 |
| CRC | enabled | Required for transmission and reception |

Payloads are 1–64 bytes with no embedded NUL. UTF-8 characters may occupy
more than one byte. This is a byte-oriented text channel and does not
validate UTF-8. Send waits for the hardware TX_DONE flag for up to 4 s,
then rearms reception. A successful send means the local radio completed
transmission. The peer may miss it. The CRC mechanism filters corrupt
frames reported by the radio. The
patched driver also rejects explicit-header frames without a payload
CRC. Third-party senders must enable CRC. These drops appear as no
new message. The CRC provides error detection.

**Update reception** polls the radio once. On a valid packet it sets
**new message available?** to true and caches text, byte length, RSSI (dBm)
and SNR (dB). Test newness immediately after each update. Reporters may
be read repeatedly without consuming anything. The next update clears
the flag and replaces the cache only if a new valid message arrives.
A malformed or empty packet leaves the last successful cache in place.
Empty packets leave continuous reception running. Starting a transmission
discards any unread frame still in the radio's shared FIFO. Call
**Update reception** before sending if you need to save that frame. An
out-of-range byte reporter returns 0; byte indices are zero-based.
Successful initialization resets receive and transmit state. Poll often.
There is one cached message and no application-level queue. Half-duplex
operation, overlapping transmissions, interference, long student delays
and polling at a lower rate than the sender can cause losses.

| Code | Meaning |
|---:|---|
| 0 | No error for the latest operation |
| 1 | Radio not initialized |
| 2 | Unsupported parameter or conflicting pins |
| 3 | Pin change while initialized |
| 4 | SX127x initialization failed |
| 5 | Empty outgoing message |
| 6 | Outgoing or incoming message exceeds 64 bytes |
| 7 | TX busy or driver rejected the write/start |
| 8 | No TX completion within 4 s |
| 9 | Malformed payload, such as an embedded NUL or short FIFO read |

An update can replace the last operation's error. Record TX errors
immediately after the send. TX success retains the result of the most
recent send until another attempt or successful initialization.

## European reference conditions

For non-specific short-range devices in 868.0–868.6 MHz, band 48 of the
EU annex specifies 25 mW ERP (approximately 14 dBm ERP or 16.15 dBm EIRP)
and allows a duty cycle of at most 1% as an alternative to the spectrum
access and interference mitigation requirements. Check the rules in the
country of operation, the equipment's conformity, occupied spectrum and
the installation. Estimate EIRP as conducted power + antenna gain in dBi
− cable/connector losses, allowing for transmitter tolerances. The
software power cap and frequency guard do not measure actual emissions.

The examples use the default SF7 and 125 kHz, with at least 15 seconds
between transmissions per node. With explicit header, CRC, coding rate
4/5 and an eight-symbol preamble, the worst 64-byte packet is about
118 ms at that setting (about 0.79% with a 15 s interval). Track combined
airtime of all sends by each transmitter in the sub-band. Recalculate
delays for different settings; SF12/125 kHz and 64 bytes takes about
2.8 seconds per frame, so 15 seconds is unsuitable. The extension
provides neither an airtime budget nor channel access mitigation.
Use the appropriate antenna and never send sensitive data. This
point-to-point channel has no built-in encryption or authentication.

[EU Implementing Decision 2025/105, Annex band 48](https://eur-lex.europa.eu/eli/dec_impl/2025/105/oj/eng) ·
[Upstream API and radio limitations](https://github.com/sandeepmistry/arduino-LoRa/tree/0.8.0)
