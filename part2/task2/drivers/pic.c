#include "pic.h"
#include "io.h"

static void io_wait(void) {
    /* Short pause so older PIC hardware has time to process each command */
    outb(0x80, 0);
}

void pic_remap(s32int offset1, s32int offset2) {
    /* ICW1: start initialisation */
    outb(PIC_1_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);
    io_wait();
    outb(PIC_2_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);
    io_wait();

    /* ICW2: set new interrupt vector offsets */
    outb(PIC_1_DATA, (u8int)offset1);
    io_wait();
    outb(PIC_2_DATA, (u8int)offset2);
    io_wait();

    /* ICW3: tell master a slave is on IRQ2, tell slave its cascade ID */
    outb(PIC_1_DATA, 0x04);
    io_wait();
    outb(PIC_2_DATA, 0x02);
    io_wait();

    /* ICW4: 8086 mode */
    outb(PIC_1_DATA, PIC_ICW4_8086);
    io_wait();
    outb(PIC_2_DATA, PIC_ICW4_8086);
    io_wait();

    /* Mask all IRQs until interrupts_install_idt() enables the ones we handle */
    outb(PIC_1_DATA, 0xFF);
    outb(PIC_2_DATA, 0xFF);
}

void pic_acknowledge(u32int interrupt) {
    if (interrupt < PIC_1_OFFSET || interrupt > PIC_2_END) {
        return;
    }
    if (interrupt >= PIC_2_OFFSET) {
        outb(PIC_2_COMMAND, PIC_ACKNOWLEDGE);
    }
    outb(PIC_1_COMMAND, PIC_ACKNOWLEDGE);
}
