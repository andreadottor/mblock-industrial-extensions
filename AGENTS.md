# Working on mBlock Industrial Extensions

- Target Arduino Uno R3, `arduino:avr:uno`, and the existing Arduino Uno
  device in mBlock 5 desktop Upload mode.
- Keep the libraries independent and pinned. Modbus owns hardware Serial
  with the DFR0259 in AUTO. LoRa owns hardware SPI and polls with no DIO
  interrupts. Check the physical D2 route before assuming stacking works.
- Keep application logic in visual blocks. Sensor conversions, thresholds,
  scheduling and packet formats belong to lessons, outside generic libraries.
- Keep block opcodes stable. Update `blocks/definition.json`, both locale
  files and the affected lesson or technical contract together. Re-run
  Builder fixture compilation whenever a template changes.
- Use `scripts/setup.sh`, `scripts/test.sh`, `scripts/build.sh`, and
  `scripts/package.sh`. Keep toolchain/output files out of Git. The compiler
  fixtures stage the same source layout that is uploaded to Builder.
- Treat the Builder bundles and client exports as different deliverables.
  Publish an actual .mext or .mblock only after creating it through the
  official tools and recording the exact client checks that passed.
- Refresh the measured memory table when AVR code changes. Keep hardware
  observations and software evidence separate. Follow the bench test plan.
- Write code and technical material in English and classroom guides in Italian.
