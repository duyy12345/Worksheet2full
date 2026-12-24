#include "frame_buffer.h"
#include "interrupts.h"
#include "hardware_interrupt_enabler.h"

int kmain(void) {
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_clear();

    fb_set_color(FB_WHITE, FB_BLUE);
    fb_write(" Part 2 / Task 1: keyboard input via interrupts ");
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write("\n\nType something. Backspace deletes, Enter = new line, ESC clears screen.\n\n");

    interrupts_install_idt();
    enable_hardware_interrupts();

    for (;;) {
        __asm__ volatile ("hlt");   /* sleep until the next key interrupt */
    }
    return 0;
}
