#include "serial.h"
#include "io.h"

#define SERIAL_COM1_BASE     0x3F8
#define SERIAL_DATA_PORT     (SERIAL_COM1_BASE + 0)
#define SERIAL_INT_ENABLE    (SERIAL_COM1_BASE + 1)
#define SERIAL_FIFO_COMMAND  (SERIAL_COM1_BASE + 2)
#define SERIAL_LINE_COMMAND  (SERIAL_COM1_BASE + 3)
#define SERIAL_MODEM_COMMAND (SERIAL_COM1_BASE + 4)
#define SERIAL_LINE_STATUS   (SERIAL_COM1_BASE + 5)

void serial_init(void) {
    outb(SERIAL_INT_ENABLE, 0x00);      /* disable serial interrupts */
    outb(SERIAL_LINE_COMMAND, 0x80);    /* enable divisor latch */
    outb(SERIAL_DATA_PORT, 0x03);       /* 38400 baud (divisor = 3) */
    outb(SERIAL_INT_ENABLE, 0x00);
    outb(SERIAL_LINE_COMMAND, 0x03);    /* 8 data bits, no parity, 1 stop bit */
    outb(SERIAL_FIFO_COMMAND, 0xC7);    /* enable and clear FIFO buffers */
    outb(SERIAL_MODEM_COMMAND, 0x0B);
}

void serial_write_char(char c) {
    if (c == '\n') {
        serial_write_char('\r');
    }
    /* Wait until bit 5 (transmit buffer empty) is set */
    while ((inb(SERIAL_LINE_STATUS) & 0x20) == 0) {
    }
    outb(SERIAL_DATA_PORT, (unsigned char)c);
}

void serial_write(const char *s) {
    while (*s != '\0') {
        serial_write_char(*s);
        s++;
    }
}

void serial_write_dec(s32int n) {
    char digits[12];
    u32int value;
    int i = 0;

    if (n < 0) {
        serial_write_char('-');
        /* Avoid signed overflow when n is -2147483648 */
        value = (u32int)(-(n + 1)) + 1u;
    } else {
        value = (u32int)n;
    }

    if (value == 0) {
        serial_write_char('0');
        return;
    }

    while (value > 0) {
        digits[i++] = (char)('0' + (value % 10));
        value /= 10;
    }

    while (i > 0) {
        serial_write_char(digits[--i]);
    }
}
