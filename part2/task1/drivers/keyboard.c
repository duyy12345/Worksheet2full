#include "keyboard.h"
#include "io.h"
#include "frame_buffer.h"

#define KEYBOARD_DATA_PORT 0x60

/* US QWERTY scan code set 1 (index = scan code 0x00..0x53, 0 = no character) */
static const u8int scan_code_normal[KEYBOARD_MAX_ASCII + 1] = {
     0,   27,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
    '-',  '=', '\b',  0,  'q', 'w', 'e', 'r', 't', 'y', 'u', 'i',
    'o',  'p', '[', ']', '\n',  0,  'a', 's', 'd', 'f', 'g', 'h',
    'j',  'k', 'l', ';', '\'','`',  0,  '\\','z', 'x', 'c', 'v',
    'b',  'n', 'm', ',', '.', '/',  0,  '*',  0,  ' ',  0,   0,
     0,    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  '7',
    '8',  '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.'
};

static const u8int scan_code_shifted[KEYBOARD_MAX_ASCII + 1] = {
     0,   27,  '!', '@', '#', '$', '%', '^', '&', '*', '(', ')',
    '_',  '+', '\b',  0,  'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I',
    'O',  'P', '{', '}', '\n',  0,  'A', 'S', 'D', 'F', 'G', 'H',
    'J',  'K', 'L', ':', '"', '~',  0,  '|', 'Z', 'X', 'C', 'V',
    'B',  'N', 'M', '<', '>', '?',  0,  '*',  0,  ' ',  0,   0,
     0,    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  '7',
    '8',  '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.'
};

static int shift_down = 0;
static int caps_lock = 0;
static int extended_prefix = 0;   /* set when previous byte was 0xE0 (arrow keys etc.) */

u8int keyboard_read_scan_code(void) {
    return inb(KEYBOARD_DATA_PORT);
}

u8int keyboard_scan_code_to_ascii(u8int scan_code) {
    /* Ignore key releases (bit 7 set) and unknown codes */
    if ((scan_code & 0x80) != 0 || scan_code > KEYBOARD_MAX_ASCII) {
        return 0;
    }
    return scan_code_normal[scan_code];
}

static u8int translate_scan_code(u8int scan_code) {
    if (scan_code == 0xE0) {
        extended_prefix = 1;
        return 0;
    }
    if (extended_prefix) {
        extended_prefix = 0;
        return 0;
    }

    if (scan_code == 0x2A || scan_code == 0x36) { shift_down = 1; return 0; } /* shift press */
    if (scan_code == 0xAA || scan_code == 0xB6) { shift_down = 0; return 0; } /* shift release */
    if ((scan_code & 0x80) != 0) { return 0; }                                /* key release */
    if (scan_code == 0x3A) { caps_lock = !caps_lock; return 0; }              /* caps lock */
    if (scan_code > KEYBOARD_MAX_ASCII) { return 0; }

    u8int ascii = scan_code_normal[scan_code];
    if (ascii >= 'a' && ascii <= 'z') {
        if (shift_down != caps_lock) {
            ascii = (u8int)(ascii - 'a' + 'A');
        }
    } else if (shift_down) {
        ascii = scan_code_shifted[scan_code];
    }
    return ascii;
}

void keyboard_handle_scan_code(u8int scan_code) {
    u8int ascii = translate_scan_code(scan_code);
    if (ascii == 0) {
        return;
    }

    if (ascii == '\b') {
        fb_backspace();
    } else if (ascii == '\n') {
        fb_newline();
    } else if (ascii == 27) {
        fb_clear();
    } else {
        fb_write_char((char)ascii);
    }
}
