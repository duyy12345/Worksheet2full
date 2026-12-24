global loader
extern kmain

MAGIC_NUMBER      equ 0x1BADB002
FLAGS             equ 0x0
CHECKSUM          equ -(MAGIC_NUMBER + FLAGS)
KERNEL_STACK_SIZE equ 8192      ; 8 KB stack

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    cli
    lgdt [gdt_descriptor]       ; load our own GDT so selector 0x08 is guaranteed valid
    jmp 0x08:.reload_segments   ; far jump loads CS with code segment 0x08
.reload_segments:
    mov ax, 0x10                ; data segment selector 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, kernel_stack + KERNEL_STACK_SIZE
    call kmain
.hang:
    cli
    hlt
    jmp .hang

section .data
align 8
gdt_start:
    dq 0x0000000000000000       ; 0x00: null descriptor
    dq 0x00CF9A000000FFFF       ; 0x08: 32-bit code segment (base 0, limit 4 GB, ring 0)
    dq 0x00CF92000000FFFF       ; 0x10: 32-bit data segment (base 0, limit 4 GB, ring 0)
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

section .bss
align 4
kernel_stack:
    resb KERNEL_STACK_SIZE
