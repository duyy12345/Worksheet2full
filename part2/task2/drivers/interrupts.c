#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "frame_buffer.h"
#include "keyboard.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD         33
#define KEYBOARD_STATUS_PORT        0x64

static struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
static struct IDT idt;

static void interrupts_init_descriptor(s32int index, u32int address) {
    idt_descriptors[index].offset_low       = (u16int)(address & 0xFFFF);
    idt_descriptors[index].offset_high      = (u16int)((address >> 16) & 0xFFFF);
    idt_descriptors[index].segment_selector = 0x08;   /* kernel code segment in loader.s GDT */
    idt_descriptors[index].reserved         = 0x00;
    /* P=1 (present), DPL=0 (ring 0), S=0, type=0xE (32-bit interrupt gate) */
    idt_descriptors[index].type_and_attr    = 0x8E;
}

void interrupts_install_idt(void) {
    /* Register CPU exceptions 0..31 so crashes show on screen */
    for (s32int i = 0; i < 32; i++) {
        interrupts_init_descriptor(i, exception_handler_table[i]);
    }
    /* Register IRQ1 (keyboard) at interrupt 33 */
    interrupts_init_descriptor(INTERRUPTS_KEYBOARD, (u32int)interrupt_handler_33);

    idt.address = (u32int)&idt_descriptors;
    idt.size    = (u16int)(sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT - 1);
    load_idt((u32int)&idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    /* Unmask only IRQ1 (keyboard); keep other IRQs masked so IRQ0 timer won't crash */
    outb(PIC_1_DATA, 0xFD);   /* 1111 1101 -> bit 1 cleared */
    outb(PIC_2_DATA, 0xFF);
}

static void halt_forever(void) {
    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}

void interrupt_handler(__attribute__((unused)) struct cpu_state cpu,
                       u32int interrupt,
                       struct stack_state stack) {
    if (interrupt == INTERRUPTS_KEYBOARD) {
        while ((inb(KEYBOARD_STATUS_PORT) & 1) != 0) {
            u8int scan_code = keyboard_read_scan_code();
            keyboard_handle_scan_code(scan_code);
        }
        pic_acknowledge(interrupt);
        return;
    }

    if (interrupt < 32) {
        fb_set_color(FB_WHITE, FB_RED);
        fb_write("\n*** CPU EXCEPTION ");
        fb_write_dec((s32int)interrupt);
        fb_write(" at EIP=");
        fb_write_hex(stack.eip);
        fb_write(" error=");
        fb_write_hex(stack.error_code);
        fb_write(" ***");
        halt_forever();
    }
}
