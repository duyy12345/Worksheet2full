# Part 1 · Task 1 — Booting with GRUB (`0xCAFEBABE`)

**Code folder:** `part1/task1/`

## Goal
Build the smallest possible 32-bit x86 OS kernel that GRUB Legacy can boot and prove it ran by placing `0xCAFEBABE` into the `EAX` register.

## Files in this Task
- `source/loader.s` — Multiboot header and entry point (`loader`).
- `source/link.ld` — Linker script placing the kernel at 1 MB (`0x00100000`).
- `iso/boot/grub/menu.lst` — Tells GRUB where `/boot/kernel.elf` is located.
- `Makefile` — Assembles, links, builds `os.iso`, and runs QEMU with CPU logging.

## How It Works
1. **Multiboot header (`loader.s`)**: Before jumping to our kernel, GRUB scans the start of the binary for three 4-byte-aligned numbers: `MAGIC_NUMBER` (`0x1BADB002`), `FLAGS` (`0x0`), and `CHECKSUM` (`-(MAGIC_NUMBER + FLAGS)`). Their sum equals `0`, confirming this is a valid OS kernel.
2. **Writing `0xCAFEBABE` (`loader.s`)**:
   ```nasm
   loader:
       mov eax, 0xCAFEBABE
   .loop:
       jmp .loop
   ```
   There is no C library or stack yet, so we stay in assembly and loop forever so the CPU does not wander into random memory.
3. **Why link at 1 MB (`link.ld`)**: Memory below `0x00100000` is reserved for BIOS, GRUB, and hardware-mapped devices like VGA memory. Setting `. = 0x00100000;` puts our code safely in free RAM, with sections aligned on 4 KB (`0x1000`) boundaries.
4. **Bootable ISO (`Makefile` + `menu.lst`)**: `genisoimage` packs `kernel.elf`, `stage2_eltorito`, and `menu.lst` into `os.iso`. `timeout=0` and `default=0` tell GRUB to boot immediately.
5. **Checking the result**: QEMU runs with `-d cpu -D logQ.txt` for 3 seconds. `grep -i -m 3 cafebabe logQ.txt` confirms `EAX=cafebabe`.

## Screenshot Checklist
- Capture terminal output of `cd part1/task1 && make run` showing `EAX=cafebabe` lines from `logQ.txt`.
