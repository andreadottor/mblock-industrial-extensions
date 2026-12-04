# Builder smoke test

Create a private Device Extension with the default Arduino template, targeting Arduino Uno.
Use a scratch ID such as `industrial_probe_scratch`. Upload `IndustrialProbe.h` as a source file.
Create these two blocks in Upload mode. For each, enter `"src/IndustrialProbe.h"` in **include**.

| ID | Shape | Text and argument | Upload code |
|---|---|---|---|
| `probe_set` | Command | set probe LED [VALUE], number 1 | `industrialProbeSet((/*{VALUE}*/) != 0);` |
| `probe_is_on` | Boolean | probe LED on? | `(industrialProbeIsOn())` |

Save, download the private export, and drag it into the desktop client. Add the extension to
Arduino Uno, switch to Upload, and create two consecutive set blocks with values 0 and 1
followed by an if using the boolean. Inspect Arduino code, ensuring the include appears once,
both commands are emitted at their call sites, and the boolean expands in the condition.
Upload and check the LED. This is the minimal authentication/client-dependent validation.
