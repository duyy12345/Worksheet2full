#ifndef INCLUDE_SERIAL_H
#define INCLUDE_SERIAL_H

#include "type.h"

/* COM1 serial port helpers (visible in terminal with QEMU -nographic) */
void serial_init(void);
void serial_write_char(char c);
void serial_write(const char *s);
void serial_write_dec(s32int n);

#endif /* INCLUDE_SERIAL_H */
