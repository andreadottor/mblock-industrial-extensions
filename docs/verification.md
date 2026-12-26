# Verification record

Measured on Linux x86_64 with Arduino CLI 1.3.1, Arduino AVR core 1.8.6,
patched arduino-LoRa 0.8.0 and RF24 1.4.11. All rows use `arduino:avr:uno` and clean
builds. Flash excludes the stock bootloader reservation. Available SRAM
includes the stack, heap and any application changes. It is an upper
bound, rather than a runtime high-water measurement.

| Sketch | Flash (B / 32256) | Static SRAM (B / 2048) | SRAM remaining (B) | Warnings |
|---|---:|---:|---:|---:|
| builder_combined | 9958 | 433 | 1615 | 4 |
| builder_lora | 7290 | 215 | 1833 | 4 |
| builder_modbus | 3682 | 229 | 1819 | 4 |
| builder_modbus_nrf24 | 7868 | 322 | 1726 | 4 |
| builder_modbus_oled | 12220 | 641 | 1407 | 4 |
| builder_nrf24 | 4726 | 104 | 1944 | 4 |
| builder_oled | 9086 | 423 | 1625 | 4 |
| builder_probe | 860 | 11 | 2037 | 4 |
| 01-soil-sensor | 4164 | 231 | 1817 | 4 |
| 02-multiple-sensors | 4402 | 261 | 1787 | 4 |
| 03-lora-transmitter | 4014 | 195 | 1853 | 4 |
| 04-lora-receiver | 6550 | 380 | 1668 | 4 |
| central_soil | 6586 | 388 | 1660 | 4 |
| remote_soil | 10446 | 421 | 1627 | 4 |
| nrf24_receiver | 4820 | 267 | 1781 | 4 |
| nrf24_sender | 3856 | 94 | 1954 | 4 |
| nrf24_soil | 8582 | 310 | 1738 | 4 |
| 08-oled-project | 8592 | 469 | 1579 | 4 |
| 09-oled-charts | 7048 | 399 | 1649 | 4 |

Each row's four warnings are the AVR core's unused `tag` parameters in
`cores/arduino/new.cpp`. No project or radio driver warnings were emitted.
The combined all-block fixture leaves 1,615 B and the remote example
leaves 1,627 B of SRAM before stack and heap, with over 21 KiB of remaining
sketch Flash. This is ample static headroom for the demonstrated small
lesson programs. Deep nesting, displays, large lists and repeated string
concatenation can reduce runtime margin. Measure the actual mBlock-generated
program before setting a classroom runtime limit.

## Automated behavior

| Requirement | Evidence |
|---|---|
| Modbus wire CRC and request bytes, FC03, FC04, sensor map and negative temperature, cached reporters, device switching and invalidation | `readsDocumentedSoilFrame` |
| Largest supported response and signed/unsigned endpoints | `readsMaximumWithSignedEndpoints` |
| Wrong CRC, truncated response, wrong address/function, bad length, exception, silence, invalid character gap and overflow | `distinguishesResponseFailures` |
| Initialization, address/quantity/range checks, timeout configuration and timer rollover | `validatesParametersAndDeadlineAcrossRollover` |
| LoRa configuration with 868 MHz guard band, hardware initialization failure and pre-init behavior | `validatesConfigurationAndInitializes` |
| Empty/oversize/embedded-NUL TX, busy radio, short write, failed start, timeout rollover and successful recovery | `boundsTransmissionAndRecoversAfterFailure` |
| RX freshness, stable reporters, missing/oversize/malformed payload, cache replacement and reset | `cachesMessageAndMetricsUntilNextSuccessfulUpdate` |
| Patched upstream CRC and continuous RX, disconnected radio and TX completion IRQ flag | `receivePollingRequiresCrcAndKeepsContinuousMode`, `txCompletionRequiresLiveRadioAndClearsFlag` |
| An empty frame leaves continuous RX active and the next valid packet is received | `emptyFrameKeepsContinuousReception` |
| A send discards unread RX before reusing the FIFO and preserves the last cached message | `sendDiscardsUnreadFrameBeforeReusingFifo` |
| nRF24 initialization, grouping, payload bounds, ACK failure, RX freshness and recovery | `tests/nrf24/nrf24_test.cpp` with an RF24 fake |
| SH1106 initialization, page and column addressing, Wire limits, NACK recovery, text layout, accents, clipping, indicators and curves | `tests/oled/oled_test.cpp` reconstructs the screen from fake I²C transactions |

`scripts/test.sh` uses UBSan for the native tests, checks all 53 block
definitions against both locales, and runs an SPI register fake against
the wrapper and actual patched driver. It also checks the generated MEXT
runtime, member allowlist, source and license bytes, and reproducibility.
`scripts/build.sh` compiles eight local fixtures and all eleven lesson sketches.
`scripts/package.sh` produces the offline MEXT candidates and the manual
Builder bundles. See the [format analysis](mext-format.md) for client checks.
The local actionlint 1.7.7 check skipped its unsupported diagnostic for
the pre-existing `concurrency.queue` setting. [GitHub documents the setting](https://docs.github.com/en/actions/how-tos/write-workflows/choose-when-workflows-run/control-workflow-concurrency).

The teacher reports successful Modbus operation. No desktop import, export,
transcode comparison or upload was performed for nRF24. Physical radio
behavior, shield coexistence and electrical conditions remain in the
[nRF24 bench checklist](nrf24-teacher.md#collaudo-prima-della-lezione) and
[LoRa bench checklist](hardware-test-plan.md).

OLED verification covers local compilation, native tests and offline
packaging. Desktop import, generated-code inspection, official export,
upload, panel alignment and current measurements remain pending.
