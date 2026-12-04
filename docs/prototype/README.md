# MEXT smoke test

Run `python3 scripts/mext.py probe dist` to build the local
`dist/industrial-probe.mext` candidate. It contains a command with a numeric
default, numeric and Boolean reporters, Italian and English labels, an SVG
category icon and a sketch-local Arduino library. Its definitions and sources
are in this directory.

On a supported mBlock 5 desktop host, add Arduino Uno, drag the candidate into
the client, add its device extension and select Upload. Create an Arduino start
script that sets the LED to 0 and then 1, uses the numeric reporter as an input,
and reads the Boolean reporter in an if. Check the three shapes, numeric default,
labels in both languages and the generated Arduino code. Check that the header
appears once, both commands appear at their call sites and both reporters are
expanded. Compile, upload and check the LED.

For an official round trip, create the same private probe in Extension Builder
using the definition and locale files here. Upload `src/IndustrialProbe.h` and
use the quoted header from the definition for each block. Download the private
export, re-import it with **Import data** in a test account or under a disposable
probe ID, then download it again. Repeat the desktop checks on the round-trip
export and record the client, Uno device and Builder export versions. The local
candidate omits the Builder authoring backup and targets the desktop importer.
