#include "frame_buffer.h"
#include "functions.h"

static void delay(void) {
    /* Simple busy-wait loop so scrolling is visible in QEMU */
    for (volatile u32int i = 0; i < 3000000; i++) {
    }
}

static void fill_row(u16int y, u8int fg, u8int bg) {
    fb_set_color(fg, bg);
    fb_move(0, y);
    for (u16int x = 0; x < FB_COLS; x++) {
        fb_write_char(' ');
    }
}

static void draw_box(u16int x, u16int y, u16int w, u16int h, u8int fg) {
    fb_set_color(fg, FB_BLACK);
    for (u16int col = 0; col < w; col++) {
        const char *ch = (col == 0 || col == w - 1) ? "+" : "-";
        fb_write_at((u16int)(x + col), y, ch);
        fb_write_at((u16int)(x + col), (u16int)(y + h - 1), ch);
    }
    for (u16int row = 1; row < h - 1; row++) {
        fb_write_at(x, (u16int)(y + row), "|");
        fb_write_at((u16int)(x + w - 1), (u16int)(y + row), "|");
    }
}

int kmain(void) {
    /* 1. Scrolling test: print 30 lines on a 25-row screen */
    fb_set_color(FB_LIGHT_MAGENTA, FB_BLACK);
    fb_clear();
    for (int i = 1; i <= 30; i++) {
        fb_write("scrolling test, line ");
        fb_write_dec(i);
        fb_write("\n");
        delay();
    }

    /* 2. Draw main test screen */
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_clear();

    fill_row(0, FB_WHITE, FB_BLUE);
    fb_set_color(FB_WHITE, FB_BLUE);
    fb_write_at(2, 0, "Tiny OS - Worksheet 2 Part 1 - Task 3: framebuffer driver");

    /* Colour palette */
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write_at(2, 2, "1) text colours (fb_set_color):");
    fb_move(2, 3);
    for (u8int c = 1; c < 16; c++) {
        fb_set_color(c, FB_BLACK);
        fb_write("## ");
    }

    /* Decimal and hexadecimal numbers */
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write_at(2, 5, "2) numbers:  fb_write_dec(-12345) = ");
    fb_set_color(FB_YELLOW, FB_BLACK);
    fb_write_dec(-12345);
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write_at(2, 6, "             fb_write_hex(0xCAFEBABE) = ");
    fb_set_color(FB_YELLOW, FB_BLACK);
    fb_write_hex(0xCAFEBABE);

    /* Task 2 C functions */
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write_at(2, 8, "3) C functions from Task 2:");
    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_write_at(5, 9,  "sum_of_three(1, 2, 3) = ");
    fb_write_dec(sum_of_three(1, 2, 3));
    fb_write_at(5, 10, "factorial(5)          = ");
    fb_write_dec(factorial(5));
    fb_write_at(5, 11, "gcd(48, 18)           = ");
    fb_write_dec(gcd(48, 18));
    fb_write_at(5, 12, "sum_of_four(1,2,3,4) =");
    fb_write_dec(sum_of_four(1, 2, 3, 4));

    /* 2D positioning with fb_move and fb_write_at */
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write_at(2, 13, "4) 2D cursor: fb_move(x, y)");
    draw_box(36, 12, 40, 7, FB_LIGHT_CYAN);
    fb_set_color(FB_LIGHT_CYAN, FB_BLACK);
    fb_write_at(38, 14, "drawn with fb_write_at(x, y, ..)");
    fb_write_at(38, 15, "box corner at x=36, y=12");
    fb_write_at(38, 16, "cursor moved by fb_move()");

    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write_at(2, 20, "5) scrolling ran first (30 lines), then fb_clear() reset the screen");
    fb_move(2, 22);

    fb_set_color(FB_WHITE, FB_GREEN);
    fb_write(" Test finished: cursor blinks here. ");
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);

    for (;;) {
        __asm__ volatile ("hlt");
    }
    return 0;
}
