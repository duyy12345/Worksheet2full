# UFCFWK-15-2 Operating Systems — Worksheet 2: Tiny OS

**Student:** Nguyễn Danh Bảo Duy  
**Module:** UFCFWK-15-2 Operating Systems  
**Repository:** https://github.com/duyy12345/FinalWorksheet2

This repository contains my complete implementation of **Worksheet 2 (Part 1 & Part 2)**—building a minimal 32-bit x86 operating system from scratch using NASM, freestanding C, GNU LD, GRUB Legacy, and QEMU. Each task lives in its own self-contained directory so it can be built, run, verified, and demonstrated independently.

---

## Marking Scheme Coverage

| Section | Weight | Implementation Folder | Documentation |
|---|---|---|---|
| Part 1 · Task 1 — Boot with GRUB (`0xCAFEBABE`) | 20% | `part1/task1/` | [Task 1 Details](#task-1-booting-with-grub-0xcafebabe) |
| Part 1 · Task 2 — Calling C from Assembly | 20% | `part1/task2/` | [Task 2 Details](#task-2-calling-c-functions-from-assembly) |
| Part 1 · Task 3 — 2D VGA Framebuffer Driver | 40% | `part1/task3/` | [Task 3 Details](#task-3-framebuffer-driver-2d-api) |
| Part 1 · Task 4 — README Documentation | 20% | `README.md` | This document |
| Part 2 · Task 1 — Display Keyboard Input (Interrupts) | 20% | `part2/task1/` | [Task 1 Details](#task-1-keyboard-input-via-interrupts) |
| Part 2 · Task 2 — Input Buffer API (`getc` / `readline`) | 20% | `part2/task2/` | [Task 2 Details](#task-2-circular-input-buffer-getc--readline) |
| Part 2 · Task 3 — `myos>` Terminal Shell | 40% | `part2/task3/` | [Task 3 Details](#task-3-myos-terminal-shell) |
| Part 2 · README Documentation | 20% | `README.md` | This document |

Detailed per-task write-ups and viva notes are also kept in `explanations/`.

---

## Repository Structure

```text
FinalWorksheet2/
├── README.md
├── explanations/
│   ├── part1_task1_explanation.md
│   ├── part1_task2_explanation.md
│   ├── part1_task3_explanation.md
│   ├── part2_task1_explanation.md
│   ├── part2_task2_explanation.md
│   ├── part2_task3_explanation.md
│   └── viva_qa.md
├── part1/
│   ├── task1/   # Multiboot loader, link.ld, GRUB ISO, EAX=0xCAFEBABE check
│   ├── task2/   # 4 KB stack, C functions, COM1 serial driver, type.h
│   └── task3/   # 80x25 VGA framebuffer driver (2D API, colours, scrolling)
└── part2/
    ├── task1/   # Own GDT, IDT, CPU exceptions, PIC remap, keyboard IRQ1 echo
    ├── task2/   # 256-byte circular buffer, atomic getc(), safe readline()
    └── task3/   # myos> shell (help, echo, clear, version, color, shutdown)
```

---

## Environment & Prerequisites (WSL Ubuntu)

Install the required toolchain:

```bash
sudo apt update
sudo apt install nasm gcc-multilib binutils genisoimage qemu-system-x86 telnet make
```

- **GRUB Legacy (`stage2_eltorito`):** Each task's `Makefile` builds a bootable `os.iso` using `iso/boot/grub/stage2_eltorito` (or copies it from `/opt/os/stage2_eltorito` when available).
- **Direct boot fallback:** If `stage2_eltorito` is not present on your machine, pass `BOOT=direct` (e.g., `make run BOOT=direct`) to boot `kernel.elf` straight into QEMU.

---

## Quick Build & Run Guide

Move into any task directory and run `make run` (`make` only builds `os.iso`; `make run` builds if needed and launches QEMU):

```bash
# Part 1
cd part1/task1 && make run    # headless (5s): checks /tmp/logQ.txt for EAX=cafebabe
cd part1/task2 && make run    # headless (5s): COM1 serial output + checks EAX=00006000
cd part1/task3 && make run    # curses mode: scrolling test + 2D framebuffer test screen

# Part 2
cd part2/task1 && make run    # curses mode: keyboard echo (Shift/Caps, Backspace, Enter, ESC)
cd part2/task2 && make run    # curses mode: 3-key getc() test + 16-byte readline() test
cd part2/task3 && make run    # curses mode: interactive myos> shell
```

### Exiting QEMU (Curses Mode)

In curses mode, `Ctrl+C` is captured inside the emulated machine. Open a second terminal and run:

```bash
telnet localhost 45454
quit
```

- In `part2/task3/`, you can also type `shutdown` directly inside `myos>`.
- If a previous QEMU session is still holding port `45454` (`Address already in use`), run `pkill -9 qemu-system-i386`.
- If the terminal display looks shifted after exiting curses or GRUB, run `reset`.

---

## Part 1 — Starting a Tiny OS

### Task 1: Booting with GRUB (`0xCAFEBABE`)

- **Folder:** `part1/task1/`
- **Key files:** `source/loader.s`, `source/link.ld`, `iso/boot/grub/menu.lst`, `Makefile`

#### How It Works
1. **Multiboot header:** Before transferring control to the kernel, GRUB Legacy scans the start of the binary for three 4-byte-aligned constants whose sum equals `0`: `MAGIC_NUMBER` (`0x1BADB002`), `FLAGS` (`0x0`), and `CHECKSUM` (`-(MAGIC_NUMBER + FLAGS)`).
2. **Entry point:** Because there is no stack or C runtime yet, `loader` simply places `0xCAFEBABE` into `EAX` and loops forever so the CPU does not execute random memory:
   ```nasm
   loader:
       mov eax, 0xCAFEBABE         ; Task 1 verification value in EAX
   .loop:
       jmp .loop                   ; halt execution in place
   ```
3. **Memory placement (`source/link.ld`):** Sets `. = 0x00100000;` (1 MB) to avoid overwriting BIOS, GRUB itself, or memory-mapped hardware below 1 MB, aligning `.text`, `.rodata`, `.data`, and `.bss` to 4 KB (`0x1000`).
4. **Bootable ISO:** `genisoimage` bundles `kernel.elf`, `stage2_eltorito`, and `menu.lst` (`default=0`, `timeout=0`, `kernel /boot/kernel.elf`) into `os.iso`.

#### Verification
QEMU runs headless with `-d cpu -D /tmp/logQ.txt` for 5 seconds, then checks for `cafebabe`:

```text
--- checking logQ.txt for 0xCAFEBABE ---
EAX=cafebabe ...
```

![Part 1 Task 1 Output](screenshots/part1_task1.png)

---

### Task 2: Calling C Functions from Assembly

- **Folder:** `part1/task2/`
- **Key files:** `source/loader.s`, `source/kmain.c`, `source/functions.c/.h`, `source/io.s/.h`, `drivers/serial.c/.h`, `drivers/type.h`

#### How It Works
1. **Stack setup:** C requires a stack for local variables, arguments, and return addresses. `loader.s` reserves 4 KB (`4096` bytes) in `.bss` and points `esp` to the **top** (`kernel_stack + KERNEL_STACK_SIZE`) because x86 stacks grow downward:
   ```nasm
   loader:
       mov esp, kernel_stack + KERNEL_STACK_SIZE
       call kmain                  ; return value is placed in EAX
   .loop:
       jmp .loop
   ```
2. **Freestanding build & `type.h`:** Compiled with `-m32 -ffreestanding -nostdlib -nostdinc -fno-builtin -fno-stack-protector`. Because standard headers (`<stdint.h>`, `<stddef.h>`) do not exist on bare metal, `drivers/type.h` defines fixed-width types (`u32int`, `s32int`, `u16int`, `u8int`, `size_t`, `NULL`) and VGA colour constants.
3. **COM1 Serial Driver (`drivers/serial.c`):** Before building the framebuffer in Task 3, COM1 (`0x3F8`, 38400 baud, 8N1) prints C results straight to the terminal when running QEMU with `-nographic`.
4. **C Functions (`source/functions.c`):**
   - `sum_of_three(a, b, c)` — returns `a + b + c`
   - `factorial(n)` — iterative factorial
   - `gcd(a, b)` — Euclidean greatest common divisor

#### Verification
Under `cd part1/task2 && make run`, serial output confirms all three C functions and `kmain()` returns `sum_of_three(0x1000, 0x2000, 0x3000)` in `EAX`:

```text
== Part 1 Task 2: calling C from assembler ==
sum_of_three(1, 2, 3) = 6
factorial(5) = 120
gcd(48, 18) = 6
sum_of_three(0x1000, 0x2000, 0x3000) -> EAX = 0x6000
--- checking logQ.txt for EAX=00006000 ---
EAX=00006000 ...
```

![Part 1 Task 2 Output](screenshots/part1_task2.png)

---

### Task 3: Framebuffer Driver (2D API)

- **Folder:** `part1/task3/`
- **Key files:** `drivers/frame_buffer.c/.h`, `source/io.s/.h`, `source/kmain.c`, `drivers/type.h`

#### How It Works
1. **Memory-mapped VGA (`0x000B8000`):** The 80×25 text display is an array of 2-byte cells (`u16int`), where the low byte holds the ASCII character and the high byte holds `(background << 4) | foreground`:
   ```c
   static u16int make_cell(char c) {
       return (u16int)(((u16int)current_color << 8) | (u8int)c);
   }
   ```
   Position `(x, y)` maps to index `y * 80 + x`.
2. **Hardware cursor (I/O ports `0x3D4` / `0x3D5`):** Updated via `outb` by writing the high byte (command `14`) and low byte (command `15`) of the linear cursor offset.
3. **2D API (`drivers/frame_buffer.h`):**

| Function | Purpose |
|---|---|
| `fb_set_color(fg, bg)` | Sets foreground and background colours for subsequent writes |
| `fb_clear()` | Fills all 80×25 cells with spaces and resets cursor to `(0, 0)` |
| `fb_move(x, y)` / `fb_get_x()` / `fb_get_y()` | Clamps and moves/reads the 2D cursor position |
| `fb_write_char(c)` / `fb_write(s)` / `fb_write_at(x, y, s)` | Prints characters/strings with `\n`, `\r`, `\b`, `\t`, wrapping, and scrolling |
| `fb_write_dec(n)` / `fb_write_hex(n)` | Formats signed decimal (safe for `-2147483648`) and 32-bit hex |
| `fb_newline()` / `fb_backspace()` / `fb_scroll()` | Line feed, backspace, and shifting rows `1..24` up to `0..23` |

#### Verification
`kmain.c` first runs a 30-line magenta scrolling test, then clears the screen and displays:
- Blue top banner (`Tiny OS - Worksheet 2 Part 1 - Task 3: framebuffer driver`)
- 15 colour swatches (`fb_set_color`)
- Decimal (`-12345`) and hexadecimal (`0xCAFEBABE`) output
- Task 2 function results (`sum_of_three`, `factorial`, `gcd`)
- A light-cyan 2D ASCII box drawn at `(36, 12)` using `fb_move` / `fb_write_at`
- Green completion bar with the blinking hardware cursor at the end

![Part 1 Task 3 Output](screenshots/part1_task3.png)

---

## Part 2 — Inputs & Interrupts

### Task 1: Keyboard Input via Interrupts

- **Folder:** `part2/task1/`
- **Key files:** `source/loader.s`, `drivers/pic.c/.h`, `drivers/interrupts.c/.h`, `drivers/interrupt_asm.s`, `drivers/interrupt_handlers.s`, `drivers/hardware_interrupt_enabler.s/.h`, `drivers/keyboard.c/.h`

#### How It Works
1. **Own flat GDT (`source/loader.s`):** Loads a 3-entry GDT (`0x00` null, `0x08` ring-0 code, `0x10` ring-0 data) and reloads segment registers before calling `kmain()`, guaranteeing IDT selector `0x08` is valid regardless of bootloader state.
2. **Remapping the PIC (`drivers/pic.c`):** Moves hardware IRQs from `8..15` (which collide with CPU exceptions) to `32..47` (`PIC_1_OFFSET = 0x20`, `PIC_2_OFFSET = 0x28`), placing PS/2 keyboard IRQ1 at interrupt **`33`**.
3. **IDT & IRQ masking (`drivers/interrupts.c`):** Registers all 32 CPU exception handlers (`0..31`, displaying exception number, `EIP`, and error code on a red bar if a fault occurs) plus `interrupt_handler_33`. Writes `0xFD` (`1111 1101`) to `PIC_1_DATA` so **only IRQ1** is unmasked—preventing unimplemented IRQ0 timer interrupts from crashing the CPU.
4. **Interrupt flow:**
   - Key pressed → CPU invokes `interrupt_handler_33` in `interrupt_asm.s`.
   - Stub pushes dummy error code `0`, interrupt number `33`, and registers `eax..edi`, then calls `interrupt_handler()`.
   - C handler checks `inb(0x64) & 1`, reads the scan code from port `0x60`, translates it to ASCII, and calls `pic_acknowledge(33)` (`0x20` EOI) so future keys can fire.
   - Stub restores registers, runs `add esp, 8`, and executes `iret`.
5. **Keyboard translation (`drivers/keyboard.c`):** Uses US QWERTY normal and shifted lookup tables, tracks `Shift` (`0x2A`/`0x36` press, `0xAA`/`0xB6` release) and `Caps Lock` (`0x3A`), skips `0xE0` extended prefixes and key releases (bit 7 set), and handles `Backspace`, `Enter`, and `ESC` (clear screen).

![Part 2 Task 1 Output](screenshots/part2_task1.png)

---

### Task 2: Circular Input Buffer (`getc()` & `readline()`)

- **Folder:** `part2/task2/`
- **Key files:** `drivers/keyboard.c/.h`, `source/kmain.c`

#### How It Works
1. **Single-producer / single-consumer ring buffer (`INPUT_BUFFER_SIZE = 256`):**
   - Only the interrupt handler writes at `buffer_head` (`buffer_push`).
   - Only `getc_nowait()` reads at `buffer_tail`.
   - One slot is kept empty so **full** (`(head + 1) % size == tail`) is distinct from **empty** (`head == tail`), storing up to 255 unread characters and dropping extra keys safely on overflow.
   - `input_buffer`, `buffer_head`, and `buffer_tail` are marked `volatile` so GCC always reads fresh values from memory.
2. **Race-free `getc()`:** Disables interrupts (`cli`) before checking the buffer; if empty, executes `sti; hlt` atomically so the CPU sleeps without burning 100% CPU and cannot miss a keystroke right before halting:
   ```c
   int getc(void) {
       for (;;) {
           __asm__ volatile ("cli");
           int c = getc_nowait();
           if (c >= 0) {
               __asm__ volatile ("sti");
               return c;
           }
           __asm__ volatile ("sti; hlt");
       }
   }
   ```
3. **Safe `readline(char *buf, u32int size)`:**
   - Reads characters using `getc()`.
   - On `'\n'`: prints a newline, null-terminates `buf`, and returns `length`.
   - On `'\b'`: only deletes when `length > 0`, preventing the user from erasing the prompt.
   - On printable ASCII (`32..126`): only stores and echoes if `length < size - 1`, always reserving the last byte for `'\0'`.

#### Verification
`kmain.c` first reads 3 keys with `getc()` and displays the exact remaining unread count (`keyboard_chars_available()`), then loops `line> ` with a 16-byte buffer (`SMALL_BUFFER`). Typing 20 characters safely stores and displays only **15 characters** plus `'\0'`.

![Part 2 Task 2 Output](screenshots/part2_task2.png)

---

### Task 3: `myos>` Terminal Shell

- **Folder:** `part2/task3/`
- **Key files:** `drivers/terminal.c/.h`, `source/kstring.c/.h`, `source/io.s/.h`, `source/kmain.c`

#### How It Works
1. **Command dispatch table (`drivers/terminal.c`):** Each entry maps a command string to a help description and a function pointer:
   ```c
   struct command {
       const char *name;
       const char *help;
       void (*function)(char *args);
   };
   ```
2. **Parsing (`terminal_execute`):** Skips leading spaces, ignores empty lines, null-terminates the first word as `name`, skips spaces before `args`, trims trailing spaces using freestanding `strlen`, and looks up `name` with freestanding `strcmp` (`source/kstring.c`).
3. **Main loop (`terminal_run`):** Displays `myos> ` in cyan, switches to the current `text_colour`, calls `readline(line, 128)`, and dispatches `terminal_execute(line)`.

#### Supported Commands

| Command | Behaviour |
|---|---|
| `help` | Lists all available commands and descriptions |
| `echo [text]` | Prints the provided argument text to the screen |
| `clear` | Clears the framebuffer and resets the cursor |
| `version` | Displays `myos 0.2 (UFCFWK-15-2 Worksheet 2)` |
| `color [name]` | Changes text colour (`white`, `grey`, `red`, `green`, `blue`, `cyan`, `magenta`, `yellow`) |
| `shutdown` | Disables interrupts and sends `0x2000` via 16-bit `outw` to QEMU ACPI ports `0x604` / `0xB004` |

Unknown commands print `Unknown command: <name>` and direct the user to `help`.

![Part 2 Task 3 Output](screenshots/part2_task3.png)

---

## Notable Bugs Fixed & Engineering Decisions

- **Own flat GDT in Part 2 (`loader.s`):** Avoids relying on GRUB's temporary GDT so code selector `0x08` in IDT entries is guaranteed valid.
- **Masking unused PIC IRQs (`0xFD` on `PIC_1_DATA`):** Prevents unimplemented IRQ0 timer interrupts from crashing QEMU immediately after `sti`.
- **Corrected `struct cpu_state` order (`edi..eax`):** Matches x86 downward stack growth against the push order (`eax..edi`) in `interrupt_asm.s`.
- **Atomic `getc()` & exact buffer count:** Uses `cli` before checking `getc_nowait()` alongside `sti; hlt`, and computes `(buffer_head - buffer_tail + INPUT_BUFFER_SIZE) % INPUT_BUFFER_SIZE` in `keyboard_chars_available()`.
- **Clean 8-bit `inb` return (`xor eax, eax`):** Zero-extends `eax` before `in al, dx` in `source/io.s`.
- **Valid telnet port (`45454`):** Fixes the `75454` typo in the worksheet PDF (above maximum TCP port `65535`).
- **Modern Ubuntu GCC/LD flags:** Uses `-fno-pie -fno-pic -fcf-protection=none -fno-asynchronous-unwind-tables` and `-z noexecstack`.
- **Reliable headless `Makefile` runs:** Adds `iso/boot/grub/menu.lst` as a dependency of `os.iso`, uses `timeout -k 1 5`, detaches `stdin` (`</dev/null`), and writes CPU logs to `/tmp/logQ.txt` to avoid slow writes over WSL `/mnt/d/`.# Worksheet2full
# Worksheet2full
