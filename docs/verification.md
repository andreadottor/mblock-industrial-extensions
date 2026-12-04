# Verification record

Measured on Linux x86_64 with Arduino CLI 1.3.1, Arduino AVR core 1.8.6,
and patched arduino-LoRa 0.8.0. All rows use `arduino:avr:uno` and clean
builds. Flash excludes the stock bootloader reservation. Available SRAM
includes the stack, heap and any application changes. It is an upper
bound, rather than a runtime high-water measurement.

| Sketch | Flash (B / 32256) | Static SRAM (B / 2048) | SRAM remaining (B) | Warnings |
|---|---:|---:|---:|---:|
| builder_combined | 9958 | 433 | 1615 | 4 |
| builder_lora | 7290 | 215 | 1833 | 4 |
| builder_modbus | 3682 | 229 | 1819 | 4 |
| builder_probe | 860 | 11 | 2037 | 4 |
| 01-soil-sensor | 4164 | 231 | 1817 | 4 |
| 02-multiple-sensors | 4402 | 261 | 1787 | 4 |
| 03-lora-transmitter | 4014 | 195 | 1853 | 4 |
| 04-lora-receiver | 6550 | 380 | 1668 | 4 |
| central_soil | 6586 | 388 | 1660 | 4 |
| remote_soil | 10446 | 421 | 1627 | 4 |

Each row's four warnings are the AVR core's unused `tag` parameters in
`cores/arduino/new.cpp`. No project or LoRa driver warnings were emitted.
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

`scripts/test.sh` uses UBSan for the native tests, checks all 28 block
definitions against both locales, and runs an SPI register fake against
the wrapper and actual patched driver. It also checks the generated MEXT
runtime, member allowlist, source and license bytes, and reproducibility.
`scripts/build.sh` compiles four local fixtures and all six lesson sketches.
`scripts/package.sh` produces the offline MEXT candidates and the manual
Builder bundles. See the [format analysis](mext-format.md) for client checks.
GitHub Actions syntax was checked with actionlint 1.7.7.

No mBlock desktop import, export, transcode comparison or upload has
been performed. Physical RS485 and radio behavior, shield coexistence,
electrical conditions, emitted signal and runtime memory remain in the
[bench checklist](hardware-test-plan.md).
