# Part 1 - Task 2: Calling C functions from assembler
# Run: make run   (or make run BOOT=direct)

BOOT ?= iso

CC      = gcc
AS      = nasm
LD      = ld
CFLAGS  = -m32 -ffreestanding -fno-pie -fno-pic -fno-stack-protector -fcf-protection=none \
          -fno-asynchronous-unwind-tables -nostdlib -nostdinc -fno-builtin -nostartfiles \
          -nodefaultlibs -Wall -Wextra -Werror -I. -Idrivers -Isource -c
ASFLAGS = -f elf
LDFLAGS = -T ./source/link.ld -melf_i386 -z noexecstack

OBJECTS = source/loader.o source/kmain.o source/functions.o source/io.o drivers/serial.o
STAGE2  = iso/boot/grub/stage2_eltorito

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
	@rm -f /tmp/logQ.txt
	@timeout -k 1 5 qemu-system-i386 -nographic $(QEMU_BOOT) -m 32 -d cpu -D /tmp/logQ.txt </dev/null || true
	@echo ""
	@echo "--- checking logQ.txt for EAX=00006000 ---"
	@grep -i -m 3 "EAX=00006000" /tmp/logQ.txt || echo "NOT FOUND"

clean:
	rm -f $(OBJECTS) kernel.elf os.iso iso/boot/kernel.elf logQ.txt /tmp/logQ.txt

.PHONY: all run clean
