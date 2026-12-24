#ifndef INCLUDE_INTERRUPTS_H
#define INCLUDE_INTERRUPTS_H

#include "type.h"

struct IDT {
    u16int size;
    u32int address;
} __attribute__((packed));

struct IDTDescriptor {
    u16int offset_low;         /* handler address bits 0..15 */
    u16int segment_selector;   /* GDT code segment selector (0x08) */
    u8int  reserved;           /* always 0 */
    u8int  type_and_attr;      /* present, privilege level, gate type */
    u16int offset_high;        /* handler address bits 16..31 */
} __attribute__((packed));

/* Reverse order of the pushes in interrupt_asm.s */
struct cpu_state {
    u32int edi;
    u32int esi;
    u32int ebp;
    u32int edx;
    u32int ecx;
    u32int ebx;
    u32int eax;
} __attribute__((packed));

struct stack_state {
    u32int error_code;
    u32int eip;
    u32int cs;
    u32int eflags;
} __attribute__((packed));

void interrupts_install_idt(void);
void interrupt_handler(struct cpu_state cpu, u32int interrupt, struct stack_state stack);

extern void load_idt(u32int idt_address);
extern void interrupt_handler_33(void);
extern u32int exception_handler_table[32];

#endif /* INCLUDE_INTERRUPTS_H */
