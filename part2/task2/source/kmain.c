#include "frame_buffer.h"
#include "interrupts.h"
#include "keyboard.h"
#include "hardware_interrupt_enabler.h"

#define SMALL_BUFFER 16   /* stores up to 15 chars + '\0' to test the limit */

int kmain(void) {
    char line[SMALL_BUFFER];

    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_clear();
    fb_set_color(FB_WHITE, FB_BLUE);
    fb_write(" Part 2 / Task 2: getc() and readline() ");
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write("\n\n");

    interrupts_install_idt();
    enable_hardware_interrupts();

    /* 1) Test getc() */
    fb_write("1) getc(): press 3 keys: ");
    for (int i = 0; i < 3; i++) {
        int c = getc();
        fb_write_char((char)c);
    }
    fb_write("\n   Done. Characters left in buffer: ");
    fb_write_dec(keyboard_chars_available());
    fb_write("\n\n");

    /* 2) Test readline() */
    fb_write("2) readline() with a 16-byte buffer (max 15 chars stored).\n");
    fb_write("   Type lines (Backspace works, Enter finishes):\n\n");

    for (;;) {
        fb_set_color(FB_LIGHT_CYAN, FB_BLACK);
        fb_write("line> ");
        fb_set_color(FB_LIGHT_GREY, FB_BLACK);

        int length = readline(line, SMALL_BUFFER);
        fb_write("   -> ");
        fb_write_dec(length);
        fb_write(" chars stored: [");
        fb_write(line);
        fb_write("]\n");
    }
    return 0;
}
