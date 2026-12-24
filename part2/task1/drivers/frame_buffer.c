#include "frame_buffer.h"
#include "io.h"

/* VGA text mode memory starts at 0x000B8000 (80x25 cells, 2 bytes per cell) */
#define FB_ADDRESS 0x000B8000

/* I/O ports for the blinking hardware cursor */
#define FB_COMMAND_PORT      0x3D4
#define FB_DATA_PORT         0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15

static volatile u16int *fb = (volatile u16int *)FB_ADDRESS;
static u16int cursor_x = 0;
static u16int cursor_y = 0;
static u8int  current_color = (FB_BLACK << 4) | FB_LIGHT_GREY;

static u16int make_cell(char c) {
    /* Low byte is ASCII, high byte is (background << 4) | foreground */
    return (u16int)(((u16int)current_color << 8) | (u8int)c);
}

static void fb_update_cursor(void) {
    u16int pos = (u16int)(cursor_y * FB_COLS + cursor_x);
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (u8int)((pos >> 8) & 0xFF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, (u8int)(pos & 0xFF));
}

void fb_set_color(u8int fg, u8int bg) {
    current_color = (u8int)(((bg & 0x0F) << 4) | (fg & 0x0F));
}

void fb_clear(void) {
    for (u16int i = 0; i < FB_COLS * FB_ROWS; i++) {
        fb[i] = make_cell(' ');
    }
    cursor_x = 0;
    cursor_y = 0;
    fb_update_cursor();
}

void fb_move(u16int x, u16int y) {
    if (x >= FB_COLS) x = FB_COLS - 1;
    if (y >= FB_ROWS) y = FB_ROWS - 1;
    cursor_x = x;
    cursor_y = y;
    fb_update_cursor();
}

u16int fb_get_x(void) {
    return cursor_x;
}

u16int fb_get_y(void) {
    return cursor_y;
}

void fb_scroll(void) {
    /* Copy every row up by one */
    for (u16int row = 1; row < FB_ROWS; row++) {
        for (u16int col = 0; col < FB_COLS; col++) {
            fb[(row - 1) * FB_COLS + col] = fb[row * FB_COLS + col];
        }
    }
    /* Clear the last row */
    for (u16int col = 0; col < FB_COLS; col++) {
        fb[(FB_ROWS - 1) * FB_COLS + col] = make_cell(' ');
    }
    cursor_y = FB_ROWS - 1;
}

void fb_newline(void) {
    cursor_x = 0;
    cursor_y++;
    if (cursor_y >= FB_ROWS) {
        fb_scroll();
    }
    fb_update_cursor();
}

void fb_backspace(void) {
    if (cursor_x > 0) {
        cursor_x--;
    } else if (cursor_y > 0) {
        cursor_y--;
        cursor_x = FB_COLS - 1;
    } else {
        return;
    }
    fb[cursor_y * FB_COLS + cursor_x] = make_cell(' ');
    fb_update_cursor();
}

void fb_write_char(char c) {
    if (c == '\n') {
        fb_newline();
        return;
    }
    if (c == '\r') {
        cursor_x = 0;
        fb_update_cursor();
        return;
    }
    if (c == '\b') {
        fb_backspace();
        return;
    }
    if (c == '\t') {
        u16int spaces = (u16int)(8 - (cursor_x % 8));
        while (spaces > 0) {
            fb_write_char(' ');
            spaces--;
        }
        return;
    }

    fb[cursor_y * FB_COLS + cursor_x] = make_cell(c);
    cursor_x++;
    if (cursor_x >= FB_COLS) {
        cursor_x = 0;
        cursor_y++;
    }
    if (cursor_y >= FB_ROWS) {
        fb_scroll();
    }
    fb_update_cursor();
}

void fb_write(const char *s) {
    for (u32int i = 0; s[i] != '\0'; i++) {
        fb_write_char(s[i]);
    }
}

void fb_write_at(u16int x, u16int y, const char *s) {
    fb_move(x, y);
    fb_write(s);
}

void fb_write_dec(s32int n) {
    char digits[12];
    u32int value;
    int i = 0;

    if (n < 0) {
        fb_write_char('-');
        /* Avoid signed overflow when n is -2147483648 */
        value = (u32int)(-(n + 1)) + 1u;
    } else {
        value = (u32int)n;
    }

    if (value == 0) {
        fb_write_char('0');
        return;
    }

    while (value > 0) {
        digits[i++] = (char)('0' + (value % 10));
        value /= 10;
    }

    while (i > 0) {
        fb_write_char(digits[--i]);
    }
}

void fb_write_hex(u32int n) {
    static const char hex[] = "0123456789ABCDEF";
    fb_write("0x");
    for (int shift = 28; shift >= 0; shift -= 4) {
        fb_write_char(hex[(n >> shift) & 0xF]);
    }
}
