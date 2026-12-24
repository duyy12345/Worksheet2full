#include "frame_buffer.h"
#include "interrupts.h"
#include "hardware_interrupt_enabler.h"
#include "terminal.h"

int kmain(void) {
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_clear();

    interrupts_install_idt();
    enable_hardware_interrupts();

    terminal_run();
    return 0;
}
