global loader

MAGIC_NUMBER equ 0x1BADB002     ; Multiboot magic number
FLAGS        equ 0x0            ; Multiboot flags
CHECKSUM     equ -(MAGIC_NUMBER + FLAGS)

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    mov eax, 0xCAFEBABE         ; Task 1 check value in EAX
.loop:
    jmp .loop                   ; stay here forever
