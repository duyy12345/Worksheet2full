# Part 2 · Task 1 — Keyboard Input via Interrupts

**Code folder:** `part2/task1/`

## Goal
Set up a GDT, IDT, and remapped PIC so pressing a key triggers interrupt 33 (IRQ1), converts the PS/2 scan code into ASCII, and prints it straight to the screen.

## Files in this Task
- `source/loader.s` — Loads our own 3-entry flat GDT (`0x00` null, `0x08` code, `0x10` data) before jumping to `kmain`.
- `drivers/pic.h` / `drivers/pic.c` — Remaps master/slave PICs and sends End-of-Interrupt (`pic_acknowledge`).
- `drivers/interrupts.h` / `drivers/interrupts.c` — Builds the 256-entry IDT, installs exception handlers (`0..31`) + keyboard handler (`33`), and dispatches interrupts.
- `drivers/interrupt_asm.s` — Assembly stubs that save registers, call C `interrupt_handler`, restore registers, and execute `iret`.
- `drivers/interrupt_handlers.s` — `load_idt` wrapper around `lidt`.
- `drivers/hardware_interrupt_enabler.s/.h` — Wrappers for `sti` and `cli`.
- `drivers/keyboard.h` / `drivers/keyboard.c` — Reads scan codes from port `0x60`, tracks Shift/Caps Lock, maps scan codes to ASCII, and displays keys directly on screen.

## How It Works
1. **Own GDT (`loader.s`)**: IDT entries point to code segment selector `0x08`. Setting up our own flat GDT guarantees selector `0x08` is a valid 32-bit ring-0 code segment regardless of bootloader.
2. **Remapping the PIC (`pic.c`)**: By default, hardware IRQs overlap CPU exceptions `0..15`. `pic_remap(0x20, 0x28)` moves IRQ0..7 to interrupts `32..39` and IRQ8..15 to `40..47`, so the keyboard (IRQ1) arrives at interrupt `33`.
3. **Masking unused IRQs (`interrupts.c`)**: Writing `0xFD` (`1111 1101`) to `PIC_1_DATA` unmasks only bit 1 (IRQ1 keyboard). Keeping IRQ0 (timer) masked stops unimplemented timer interrupts from firing and crashing the CPU.
4. **Interrupt flow**:
   - Key pressed -> CPU jumps to `interrupt_handler_33` in `interrupt_asm.s`.
   - Stub pushes dummy error code `0`, interrupt number `33`, and general-purpose registers, then calls `interrupt_handler`.
   - C handler checks `inb(0x64) & 1`, reads scan code with `inb(0x60)`, calls `keyboard_handle_scan_code`, then sends `pic_acknowledge(33)` so future keys can fire.
   - Assembly stub pops registers, adds `8` to `esp`, and runs `iret`.
5. **Scan code handling (`keyboard.c`)**:
   - Extended keys prefixed with `0xE0` (like arrow keys) are skipped cleanly.
   - Shift press (`0x2A`/`0x36`), Shift release (`0xAA`/`0xB6`), and Caps Lock (`0x3A`) toggle character casing/symbols using `scan_code_normal` and `scan_code_shifted`.
   - Key releases (bit 7 set) are ignored.
   - Backspace calls `fb_backspace()`, Enter calls `fb_newline()`, ESC (`27`) calls `fb_clear()`.

## Screenshot Checklist
- Capture QEMU screen after typing lowercase, UPPERCASE/shifted symbols, pressing Enter, and using Backspace.
