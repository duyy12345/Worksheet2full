# Part 2 - Task 3: Basic terminal shell ("myos>")
# Run: make run   (type 'shutdown' or use telnet localhost 45454 -> quit)

BOOT ?= iso

CC      = gcc
AS      = nasm
LD      = ld
CFLAGS  = -m32 -ffreestanding -fno-pie -fno-pic -fno-stack-protector -fcf-protection=none \
          -fno-asynchronous-unwind-tables -nostdlib -nostdinc -fno-builtin -nostartfiles \
          -nodefaultlibs -Wall -Wextra -Werror -I. -Idrivers -Isource -c
ASFLAGS = -f elf
LDFLAGS = -T ./source/link.ld -melf_i386 -z noexecstack

OBJECTS = source/loader.o \
          source/kmain.o \
          source/io.o \
          source/kstring.o \
          drivers/frame_buffer.o \
          drivers/hardware_interrupt_enabler.o \
          drivers/interrupt_asm.o \
          drivers/interrupt_handlers.o \
          drivers/interrupts.o \
          drivers/keyboard.o \
          drivers/pic.o \
          drivers/terminal.o

STAGE2 = iso/boot/grub/stage2_eltorito

ifeq ($(BOOT),direct)
IMAGE     = kernel.elf
QEMU_BOOT = -kernel kernel.elf
else
IMAGE     = os.iso
QEMU_BOOT = -boot d -cdrom os.iso
endif

all: $(IMAGE)

kernel.elf: $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o kernel.elf

$(STAGE2):
	@test -f /opt/os/stage2_eltorito || (echo "ERROR: /opt/os/stage2_eltorito not found (try: make run BOOT=direct)"; exit 1)
	cp /opt/os/stage2_eltorito $(STAGE2)

os.iso: kernel.elf $(STAGE2) iso/boot/grub/menu.lst
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o os.iso \
		iso

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

run: $(IMAGE)
	qemu-system-i386 -display curses -monitor telnet:127.0.0.1:45454,server,nowait $(QEMU_BOOT) -m 32 -no-reboot

clean:
	rm -f $(OBJECTS) kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run clean
