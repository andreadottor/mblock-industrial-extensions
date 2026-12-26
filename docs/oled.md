# SH1106 OLED contract

`industrial_oled_sh1106` targets the existing Arduino Uno R3 in mBlock 5
desktop Upload mode. The extension exposes `industrialOled` through
`IndustrialOled.h`. It uses Wire from Arduino AVR core 1.8.6. The only
application state is the current drawing page and the previous curve point.
The [Italian guide](oled-teacher.md) covers wiring and block examples.

## Transport

- `begin(address)` accepts the seven-bit addresses 60 (0x3C) and 61 (0x3D).
  It starts Wire, sets a 25 ms timeout with peripheral reset, and waits
  100 ms for startup. It configures 64 COM lines, internal DC/DC, segment
  remap and reversed COM scan. It clears all eight pages before display on.
- `ready()` reports successful initialization and writes. A failed
  transmission latches false and stops further transfers until the next
  `begin`. An I²C acknowledgement alone cannot identify the controller.
- `contrast(level)` clamps to 0–255. `power(0)` turns the panel off and
  `power(1)` turns it on. The drawing state and panel RAM are retained.
- Each page starts with command control byte 0x00, page command 0xB0–0xB7
  and column commands 0x02, 0x10. The visible window starts at column 2
  of the 132-column RAM. Eight transactions carry control byte 0x40 and
  16 data bytes each. The low bit represents the top pixel in a page.
  The [SH1106 datasheet](https://files.waveshare.com/upload/0/08/SH1106_V2.3.pdf)
  specifies page addressing, control bytes and display commands.

## Frame lifecycle

`startFrame()` selects page 0 and clears its 128-byte buffer. Draw the same
scene eight times, ending each pass with `sendPage()`. Each send transfers
the current page, advances and clears the buffer and curve state. After
page 7, further sends have no effect until the next frame. The panel updates
one page at a time. A partial frame leaves the remaining pages visible.

Keep sensor reads, radio traffic and changes to application state outside
the page loop. Use consistent values for all eight passes. The page buffer
saves 896 bytes compared with a 1024-byte framebuffer. Wire buffers, stack
and application variables still consume SRAM. See [measurements](verification.md).

## Drawing

Coordinates are integer pixels with the origin at the top left. The visible
range is x 0–127, y 0–63. Shapes are clipped to the panel. Geometry inputs
are bounded to ±256 and rectangle dimensions to 512 to keep AVR arithmetic
bounded. The drawing operations set pixels, except `pixel(x, y, 0)` which
clears a pixel. A later drawing operation can set it again.

| Operation | Behavior |
|---|---|
| `text(x, y, width, scale, value)` | Accepts a C string or Arduino String. The origin must be on screen. Wrap at spaces within the smaller of the requested width and the remaining screen. Split long words at cell boundaries. Ignore CR and start a line on LF. |
| `number(x, y, scale, value, decimals)` | Format with 0–3 decimal places and a decimal point. Values outside (−10¹⁰, 10¹⁰) and nonfinite values display `?`. |
| `line`, `rectangle`, `circle` | Inclusive endpoints, dimensions in pixels, radius 0–127. Rectangles and circles accept a nonzero fill flag. |
| `battery(x, y, percent)` | 22×10 pixels. Clamp to 0–100 and round to the nearest of 16 interior columns. |
| `icon(x, y, symbol)` | 1 check, 2 warning, 3 droplet. Other IDs draw nothing. |
| `bar(x, baseline, width, height)` | Filled rectangle growing up from the inclusive baseline. Height is clamped to 0–64. |
| `plot(x, y)`, `resetCurve()` | First point sets a pixel. Later points connect to the preceding point. Reset before each independent series. |

The 5×7 font resides in AVR program memory. Cell dimensions are 6×8
multiplied by scale 1–3. The renderer supports printable ASCII, UTF-8
à è é ì ò ù and °. Uppercase accented vowels use the corresponding lowercase
glyph. Other unsupported characters use `?`. Text stops at the bottom edge.
The lesson chooses the graph function, data scaling, labels and update interval.
