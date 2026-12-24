#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H

/* Send one byte to an I/O port */
void outb(unsigned short port, unsigned char data);

/* Send a 16-bit word to an I/O port (used by QEMU shutdown) */
void outw(unsigned short port, unsigned short data);

/* Read one byte from an I/O port */
unsigned char inb(unsigned short port);

#endif /* INCLUDE_IO_H */
