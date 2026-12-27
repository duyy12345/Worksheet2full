# Part 1 · Task 3 — Framebuffer Driver (2D API)

**Code folder:** `part1/task3/`

## Goal
Build a VGA text-mode framebuffer driver with a 2D cursor API, colours, number printing, clearing, backspace, and scrolling, then test it with a demo screen.

## Files in this Task
- `drivers/frame_buffer.h` / `drivers/frame_buffer.c` — Full framebuffer driver.
- `source/io.s` / `source/io.h` — Provides `outb` for hardware cursor control.
- `source/kmain.c` — Runs a 30-line scrolling test, then draws a test screen showing colours, numbers, Task 2 functions, and a box drawn with `fb_write_at`.
- `source/functions.c` / `source/functions.h` — Reused from Task 2 to display results on screen.
- `drivers/type.h` — Colour constants (`FB_BLACK`..`FB_WHITE`) and integer types.

## How It Works
1. **Memory-mapped I/O (`0x000B8000`)**:
   - The VGA text screen is `80` columns by `25` rows.
   - Each cell is 2 bytes (`u16int`): the low byte is the ASCII character, and the high byte is the colour attribute `(background << 4) | foreground`.
   - Cell index for `(x, y)` is simply `y * 80 + x`.
2. **Hardware cursor via I/O ports (`0x3D4` / `0x3D5`)**:
   - Moving the blinking cursor uses two `outb` writes: command `14` + high byte of `pos`, then command `15` + low byte of `pos`.
3. **Scrolling (`fb_scroll`)**:
   - When `cursor_y` hits `25`, rows `1..24` are copied up to rows `0..23`, row `24` is filled with spaces, and `cursor_y` is clamped to `24`.
4. **Number formatting**:
   - `fb_write_dec` extracts digits via `% 10` and `/ 10`, reverses them with a small buffer, and handles `-2147483648` safely without signed overflow.
   - `fb_write_hex` shifts 4 bits at a time from bit 28 down to bit 0 using `"0123456789ABCDEF"`.
5. **QEMU curses mode**: Runs inside the terminal. To exit, run `telnet localhost 45454` in another terminal and type `quit`.

## Main API Functions
- `fb_set_color(fg, bg)` — changes text and background colour for subsequent writes.
- `fb_clear()` — fills all cells with spaces and resets cursor to `(0, 0)`.
- `fb_move(x, y)` — clamps to screen bounds and updates the hardware cursor.
- `fb_write_char(c)` / `fb_write(s)` / `fb_write_at(x, y, s)` — prints characters/strings with `
`, ``, ``, `	`, wrapping, and scrolling.
- `fb_write_dec(n)` / `fb_write_hex(n)` — prints signed decimal and 32-bit hex values.

## Screenshot Checklist
- Capture the QEMU curses screen after `cd part1/task3 && make run` finishes drawing the coloured test screen and box.
