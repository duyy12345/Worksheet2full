#ifndef INCLUDE_KEYBOARD_H
#define INCLUDE_KEYBOARD_H

#include "type.h"

#define KEYBOARD_MAX_ASCII 83
#define INPUT_BUFFER_SIZE  256

u8int keyboard_read_scan_code(void);
u8int keyboard_scan_code_to_ascii(u8int scan_code);
void  keyboard_handle_scan_code(u8int scan_code);

/* Circular input buffer API */
int keyboard_chars_available(void);
int getc_nowait(void);              /* returns -1 if empty */
int getc(void);                     /* waits until a key is pressed */
int readline(char *buf, u32int size);

#endif /* INCLUDE_KEYBOARD_H */
