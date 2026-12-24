# Worksheet 2 — Tiny OS (UFCFWK-15-2 Operating Systems)

**Student:** Nguyễn Danh Bảo Duy  
**Repo:** https://github.com/duyy12345/Worksheet2part1and2

Each task is in its own self-contained folder so it can be built, tested, and explained independently. Detailed write-ups are kept separately in `explanations/`.

## Repository Layout

| Folder | Part / Task | Description | Explanation File |
|---|---|---|---|
| `part1/task1/` | Part 1 · Task 1 | Boot with GRUB, write `0xCAFEBABE` to `eax` | `explanations/part1_task1_explanation.md` |
| `part1/task2/` | Part 1 · Task 2 | Call C functions from assembly (`sum_of_three`, `factorial`, `gcd`) | `explanations/part1_task2_explanation.md` |
| `part1/task3/` | Part 1 · Task 3 | 2D VGA framebuffer driver + test screen | `explanations/part1_task3_explanation.md` |
| `part2/task1/` | Part 2 · Task 1 | Keyboard input via PIC/IDT interrupts (echo mode) | `explanations/part2_task1_explanation.md` |
| `part2/task2/` | Part 2 · Task 2 | Circular input buffer (`getc()`, `getc_nowait()`, `readline()`) | `explanations/part2_task2_explanation.md` |
| `part2/task3/` | Part 2 · Task 3 | `myos>` terminal (`help`, `echo`, `clear`, `version`, `color`, `shutdown`) | `explanations/part2_task3_explanation.md` |

Viva notes and fixes are in `explanations/viva_qa.md`.

## Requirements (WSL Ubuntu)

```bash
sudo apt install nasm gcc-multilib binutils genisoimage qemu-system-x86 telnet make
```

If `/opt/os/stage2_eltorito` exists on your machine, `make run` copies it automatically and builds `os.iso`. If not, pass `BOOT=direct` (e.g. `make run BOOT=direct`) to boot `kernel.elf` straight into QEMU.

## How to Run Each Task

Move into the task folder and run `make run`:

```bash
cd part1/task1 && make run    # stops after 3s, searches logQ.txt for cafebabe
cd part1/task2 && make run    # prints C results via serial, checks EAX=00006000
cd part1/task3 && make run    # curses window: scrolling + framebuffer test screen

cd part2/task1 && make run    # type characters; Backspace, Enter, ESC clear
cd part2/task2 && make run    # press 3 keys (getc), then test 16-byte readline buffer
cd part2/task3 && make run    # myos> shell
```

## Quitting QEMU (curses mode)

Ctrl-C does not close QEMU in curses mode. Open a second terminal and run:

```bash
telnet localhost 45454
quit
```

In `part2/task3/`, you can also type `shutdown` inside `myos>`. If a previous QEMU session is stuck holding port `45454`, run `pkill qemu-system-i386`.
# FinalWorksheet2
