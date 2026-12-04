# mBlock 5 MEXT format and offline packaging

## Reference exports

Makeblock's [Upload Mode Broadcast example](https://support.makeblock.com/hc/en-us/articles/15264543414935)
provides `arduino_broadcast.rar`. It is a RAR v4 wrapper containing
`arduino_broadcast.mext` (extension version 0.0.9). Extract the single member with
`bsdtar -xOf arduino_broadcast.rar arduino_broadcast.mext`, then use `file`,
`xxd -l 16`, `unzip -lv` and `unzip -p arduino_broadcast.mext manifest.json`.
The extracted MEXT SHA-256 is
`f5e03092ba857e64da30d30f48b498a355aef03235c39581177199aeb2d3c90f`.

The [community mirror](https://github.com/The-Best-Codes/upload-mode-broadcast-mblock)
has a later export of the same ID (0.1.15, SHA-256
`ad7ec346242339ea96e5cc542e1ef1c11d59f94741889c56e8a2cff9158c2921`).
The [Multi Function Arduino Shield export](https://github.com/bitkeeper/mfshieldext)
provides additional examples of numeric parameters and Boolean and numeric
reporters. The samples were inspected as data. The reference downloads, extracted
content, JavaScript and artwork are kept outside the project deliverables.
[Makeblock's terms](https://www.makeblock.com/pages/terms-of-service) limit use of
its proprietary service materials. The generator uses project code and assets
and the separately licensed LoRa driver.

## Observed layout

| Area | Evidence |
|---|---|
| Container | Binary ZIP starting with `50 4b 03 04`. Both broadcast exports use ZIP Stored entries with per-member CRC-32. No signature member, archive comment, or manifest checksum/signature field was found in either sample. This observation covers the samples and does not establish client policy. |
| Manifest | Root `manifest.json` includes the extension ID (`arduino_broadcast`), version, API versions, localized name/description, icon paths, platform, code types and entry path `<id>/index.js`. The ID is the installed namespace. The ZIP entry is `index.js` at the root. |
| Uno association | `device: false`, target `arduino_uno`, platform `mblockpc` and code type `arduinoc`. The runtime target has Arduino middleware in its `options.upload`. |
| Runtime | Root `index.js` contains a bundled AMD/CommonJS/browser module exporting a class. `getInfo()` supplies categories, translations, upload source and block metadata. `getHandler()` supplies lifecycle hooks. `src/` in the samples contains the modular JavaScript used to build that runtime. |
| Categories and opcodes | The broadcast category is `cate_d9ae47fa`. Blocks have opcodes such as `BLOCK_1546412605792`. Workspace mode controls use `<extension-id>.<opcode>`. Backup category/block records also have separate Builder row IDs and foreign keys. |
| Block shapes and arguments | Runtime `blockType` is lower-case `command`, `number`, `boolean` or `string` for the project shapes. Runtime `arguments` maps input names to `type` and `defaultValue`. Numeric arguments use numbers in the shield example. Broadcast contains a plain string default and a string input with `checkNumber`. |
| ArduinoC | Block source and extra sections are in `codes.arduinoc.code` and `codes.arduinoc.sections`. Text uses `[ARG]` in translations and `/*{ARG}*/` in ArduinoC. The compiled export supplies Arduino middleware sources as objects with `filename` and `code`. Its sample sources are named `src/OfflineBroadcast.h` and `src/OfflineBroadcast.cpp`. |
| Translations | `i18n/<lang>.json` and the runtime translation map use the extension ID, `extensionName`, `extensionDescription`, category key and opcodes. |
| Images | Broadcast uses a local PNG manifest icon and a local SVG block icon. At runtime the SVG is resolved with `MbApi.getExtResPath`. Backup records can also contain hosted URLs used during authoring. |
| Builder backup | `data.bak/` contains `ext.json`, `categroy.json` (observed spelling), `block.json`, `translate.json` and `facepanel.json`. These contain authoring records including server-side IDs, timestamps, transcode settings and, in the sample, user identifiers. |
| Services | Makeblock documents authenticated [Builder import](https://support.makeblock.com/hc/en-us/articles/15233301107991) and [Download](https://support.makeblock.com/hc/en-us/articles/15236012027287). It also documents [desktop drag-to-import](https://support.makeblock.com/hc/en-us/articles/15233242848279). Offline generation uses no service endpoints. |

## Local implementation and validation boundary

`scripts/mext.py` combines the checked-in definition and locale JSON with
the same staged sources used for AVR fixtures. It emits an original runtime
module, a manifest, locale files, local SVGs and licenses, using fixed ZIP
timestamps and entry ordering. Raw sources are included for inspection.
The runtime uses the embedded Arduino middleware sources. It delegates the top-level
sketch template and event hat to the existing Uno device. It omits Builder
authoring records, service URLs and reference code. The required runtime-only
member set, SVG manifest icons and Uno template inheritance still need desktop
validation.

Generate the three-block probe with `python3 scripts/mext.py probe dist`.
The packaging suite exercises the generated class through AMD, CommonJS and
browser export paths using a test host, verifies the runtime fields and file
contents against the definitions and checks byte-for-byte reproducibility.
Arduino fixtures compile with the pinned Uno toolchain. These checks cover
structure, JavaScript and local AVR compilation.

On Ubuntu in Paseo, Playwright reached the official Builder and was redirected
to the mBlock Passport sign-in screen. An authenticated export and import/export
round trip remain pending. The [official desktop download page](https://www.mblock.cc/en-us/download)
lists Windows and macOS clients. Desktop import, generated sketch inspection and
hardware checks remain pending. See the [probe procedure](prototype/README.md)
and [desktop acceptance checklist](mblock-extension-builder.md#client-acceptance).
