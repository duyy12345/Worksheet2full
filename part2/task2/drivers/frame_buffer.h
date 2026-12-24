#ifndef INCLUDE_FRAME_BUFFER_H
#define INCLUDE_FRAME_BUFFER_H

#include "type.h"

#define FB_COLS 80
#define FB_ROWS 25

void   fb_set_color(u8int fg, u8int bg);
void   fb_clear(void);
void   fb_move(u16int x, u16int y);
u16int fb_get_x(void);
u16int fb_get_y(void);

void   fb_write_char(char c);
void   fb_write(const char *s);
void   fb_write_at(u16int x, u16int y, const char *s);
void   fb_write_dec(s32int n);
void   fb_write_hex(u32int n);

void   fb_newline(void);
void   fb_backspace(void);
void   fb_scroll(void);

#endif /* INCLUDE_FRAME_BUFFER_H */
