# Part 1 · Task 2 — Calling C Functions from Assembly

**Code folder:** `part1/task2/`

## Goal
Set up a stack in assembly so the kernel can transfer control to C (`kmain`), run `sum_of_three` plus two extra C functions (`factorial` and `gcd`), and verify the result.

## Files in this Task
- `source/loader.s` — Reserves a 4 KB stack, points `esp` to its top, and calls `kmain`.
- `source/functions.h` / `source/functions.c` — Implements `sum_of_three`, `factorial`, and `gcd`.
- `source/kmain.c` — Tests all three functions and returns `sum_of_three(0x1000, 0x2000, 0x3000)`.
- `source/io.s` / `source/io.h` — Assembly wrappers `outb` and `inb` for I/O ports.
- `drivers/serial.c` / `drivers/serial.h` — COM1 serial driver so output appears in the terminal before the framebuffer is built in Task 3.
- `drivers/type.h` — Fixed-width integer typedefs (`u32int`, `s32int`, etc.).

## How It Works
1. **Setting up the stack (`loader.s`)**: C functions need a stack for local variables, parameters, and return addresses. We reserve `4096` bytes in `.bss` and set `esp` to `kernel_stack + KERNEL_STACK_SIZE` because x86 stacks grow downward toward lower addresses.
2. **cdecl calling convention & return value**:
   - When C calls `sum_of_three(0x1000, 0x2000, 0x3000)`, arguments are passed on the stack and the return value is placed in `EAX`.
   - `kmain()` returns that result (`0x6000`) back to `loader.s`, which loops with `jmp .loop` so `EAX=00006000` stays intact in `logQ.txt`.
3. **Why `-ffreestanding -nostdlib -nostdinc`**: There is no OS underneath us, so GCC cannot link glibc or assume standard headers exist.
4. **Why COM1 serial (`0x3F8`)**: With QEMU `-nographic`, anything sent to serial port COM1 prints straight to your terminal—a handy way to check exact decimal output before building screen output in Task 3.

## Expected Output
- `sum_of_three(1, 2, 3) = 6`
- `factorial(5) = 120`
- `gcd(48, 18) = 6`
- `EAX=00006000` found in `logQ.txt`

## Screenshot Checklist
- Capture terminal output of `cd part1/task2 && make run` showing both the serial lines and `EAX=00006000`.
