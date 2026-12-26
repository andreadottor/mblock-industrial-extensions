# Build and export the device extensions

The target is the existing **Arduino Uno** device in **mBlock 5 desktop, Upload
mode**. These are independent Device Extensions. The JSON files are project
inputs for generating offline MEXT candidates, worksheets and compile fixtures.
Use this guide to create official exports through Makeblock's authenticated
Extension Builder and verify them in the desktop client.

## Prepare the inputs

From the repository, run `bash scripts/setup.sh` and `bash scripts/package.sh`.
Unpack each `*-builder.tar.gz` into a separate directory. Each contains
`BLOCKS.md` with metadata, opcodes, shapes, bilingual strings, input defaults
and a ready-to-copy ArduinoC expression or statement for every block. It also
contains source files and the category icon. The LoRa bundle includes the pinned
driver sources under distinctive filenames and their upstream MIT license.

## Export in Extension Builder

1. Sign in at [Extension Builder](https://ext.mblock.cc/). If this is the first
   export, complete the [three-block prototype](prototype/README.md) first.
2. Open **My Plugin → My Extension → Add extension**. Select **Default Arduino
   template**, Arduino Uno as the supported device, and PC as the platform.
   If your Builder exposes target selection only in the Universal template, use
   Universal, explicitly configure the same device/platform and enable
   **ArduinoC** in **Transcode settings**. Use **Device Extension** throughout.
3. Enter the ID, version and English name from the worksheet. Enter the
   corresponding one-line description: “Read Modbus RTU registers over
   RS485 in Upload mode” “Send and receive LoRa text in Upload mode”, or “Send and receive
   2.4 GHz text in Upload mode”. For OLED use “Draw text, symbols and charts
   on a 128×64 I2C OLED in Upload mode”.
4. Upload all the files *inside* the bundle's `src/` via **Add source file**
   (default template) or **Transcode settings → Source file** (Universal).
   Check each appears as `src/<filename>`. SPI is the Arduino core library.
5. Under **Blocks settings**, create the worksheet's category with the
   specified ID, color and SVG category icon. Remove any tutorial block
   prefilled in the template. The standard Uno device supplies the event hat,
   control, variables and operators used by the lessons.
6. For every worksheet row, add the opcode, choose its exact **Command**,
   **Number**, **Boolean** or **String** shape, and enter the English label.
   Use the Builder's parameter control (space plus `@`) and enter the exact
   uppercase input name, type and default from the worksheet. Keep Number
   inputs numeric and String inputs with numeric priority off.
   Keep the reading checkbox and default transcoding event option off.
7. For each block, open **Upload transcode**. Paste the quoted header
   from the worksheet into **include**. Paste the example verbatim into
   **code**, including `/*{INPUT}*/` placeholders. Leave **declare**,
   **setup**, **_loop** and Live handlers empty. Each header declares one
   global instance defined in its own C++ translation unit. Initialization
   commands emit code at their call site so their position and nesting matter.
8. In **Translation settings**, add Italian, translate the name and all block
   labels from the worksheet, and keep the same parameter references and
   order. English is the source language. Save and preview both languages.
9. In **My Extension**, use **Download** and **Download now**. Save the original
   exports under their bundle names with the `.mext` suffix. The external
   filename can change while the stable ID stays embedded. Public
   publication is outside the private export workflow.

## nRF24 export

Use `dist/nrf24-builder.tar.gz` for the official export. Upload all the files
from its `src/` directory, including the four prefixed RF24 files. Keep
`LICENSE-RF24` with the source distribution. The expected extension ID is
`industrial_nrf24_p2p` and the official export filename is `nrf24.mext`.

`scripts/package.sh` also writes `dist/nrf24.mext` as a local desktop test
candidate. Drag it into mBlock desktop to attempt the same checks before
official export. Record the client and Arduino Uno extension versions,
import, block shapes and labels in both languages, generated code, compile,
upload and project reopen. Check both a literal and a joined string in the
send block and use the [classroom bench checks](nrf24-teacher.md#collaudo-prima-della-lezione)
for the radio-only and Modbus + radio projects. Compare code with
`.toolchain/build/fixtures/builder_nrf24/` and
`.toolchain/build/fixtures/builder_modbus_nrf24/`. Save the three classroom
projects through mBlock desktop. Keep the candidate in test artifacts until
the official export and client checks are available.

## OLED export

Use `dist/oled-builder.tar.gz` for `industrial_oled_sh1106`. Upload all three
files in `src/`. Check that the generated sketch links Arduino AVR Wire
with `setWireTimeout` support. Use `oled.mext` as the export filename.
The offline candidate of the same name is a separate desktop test artifact.

Check all 17 blocks in Italian and English. Compare the code with
`.toolchain/build/fixtures/builder_oled/` and
`.toolchain/build/fixtures/builder_modbus_oled/`. Test a text literal with
Italian accents, a joined string, and a numeric reporter. Check that the
eight repetitions include the drawing blocks and end with `sendPage()`.
Compile, upload, save and reopen the two [OLED lessons](oled-teacher.md#attività-e-collaudo).
Record the desktop and Uno device versions, generated code, memory usage
and [bench results](hardware-test-plan.md). Keep the candidate in test
artifacts until the official export and client checks are available.

## Modbus and LoRa client acceptance

1. Drag both official exports into the desktop client and select **Devices →
   Arduino Uno → Extensions → Device Extensions**. Add both categories to the
   single Uno, switch to **Upload**, and start a script with the Uno upload
   event hat.
2. In English and Italian, check both categories, every shape, argument default,
   and argument ordering. In the Arduino code view use two reads targeting
   different IDs, an if with a Boolean reporter, nested numeric reporters,
   and both a string literal and a joined string in LoRa send blocks. Check
   include handling, source paths, quoted/escaped text and expected call order.
   Compare with the local fixtures in `.toolchain/build/fixtures/`.
3. With the shield in program position, compile and upload single-extension
   and combined projects. Move the shield to run and use the physical test
   plan to check behavior. Record desktop and Uno device extension versions,
   generated source, Flash/SRAM and upload result.
4. Save the five lesson projects in the desktop client and reopen them across
   a client restart using the installed private extensions. There are two
   projects for lesson 05, one per node.

## Prepare a GitHub Release

Use a regular Chrome window on a trusted workstation to sign in to Extension
Builder and download all four private exports. Complete the desktop checklist and
record the app and device versions, language checks, generated code and
compilation in the release notes. Keep the original files under their
release names. On subsequent exports edit the existing private entries by
their stable ID and increment their versions.

Push a version tag (`vX.Y.Z`) that matches all extension definitions. After
verification, CI creates a GitHub Release draft with generated notes, MEXT
candidates, checksums and the Arduino memory report. In the draft, replace the
MEXT candidates with the verified `modbus-rtu.mext`, `lora.mext`, `nrf24.mext`
and `oled.mext` exports.
Run **Prepare MEXT release** from Actions for the same tag. It checks the ZIPs and
extension identities, refreshes `SHA256SUMS` and attaches the installation
guide and the nRF24 and OLED teacher guides.
Record the desktop and hardware results in the draft before publishing.

The [format analysis](mext-format.md) documents the offline candidates and
the observed difference between runtime and Builder authoring data.

[Arduino template](https://support.makeblock.com/hc/en-us/articles/15235345872023) ·
[Device extension configuration](https://support.makeblock.com/hc/en-us/articles/15236012027287) ·
[Block types and parameters](https://support.makeblock.com/hc/en-us/articles/15235802242199) ·
[Third-party files](https://support.makeblock.com/hc/en-us/articles/15264543414935) ·
[Import and modify an export](https://support.makeblock.com/hc/en-us/articles/15233301107991)
