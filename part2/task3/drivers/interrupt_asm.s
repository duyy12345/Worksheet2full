extern interrupt_handler

section .text

%macro no_error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword 0                    ; fake error code so the stack layout matches
    push dword %1                   ; interrupt number
    jmp common_interrupt_handler
%endmacro

%macro error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword %1                   ; CPU already pushed the real error code
    jmp common_interrupt_handler
%endmacro

common_interrupt_handler:
    push eax
    push ebx
    push ecx
    push edx
    push ebp
    push esi
    push edi

    call interrupt_handler

    pop edi
    pop esi
    pop ebp
    pop edx
    pop ecx
    pop ebx
    pop eax

    add esp, 8                      ; remove interrupt number and error code
    iret

; CPU exceptions 0..31 (prints a message on screen instead of rebooting)
no_error_code_interrupt_handler 0
no_error_code_interrupt_handler 1
no_error_code_interrupt_handler 2
no_error_code_interrupt_handler 3
no_error_code_interrupt_handler 4
no_error_code_interrupt_handler 5
no_error_code_interrupt_handler 6
no_error_code_interrupt_handler 7
error_code_interrupt_handler 8
no_error_code_interrupt_handler 9
error_code_interrupt_handler 10
error_code_interrupt_handler 11
error_code_interrupt_handler 12
error_code_interrupt_handler 13
error_code_interrupt_handler 14
no_error_code_interrupt_handler 15
no_error_code_interrupt_handler 16
error_code_interrupt_handler 17
no_error_code_interrupt_handler 18
no_error_code_interrupt_handler 19
no_error_code_interrupt_handler 20
error_code_interrupt_handler 21
no_error_code_interrupt_handler 22
no_error_code_interrupt_handler 23
no_error_code_interrupt_handler 24
no_error_code_interrupt_handler 25
no_error_code_interrupt_handler 26
no_error_code_interrupt_handler 27
no_error_code_interrupt_handler 28
error_code_interrupt_handler 29
error_code_interrupt_handler 30
no_error_code_interrupt_handler 31

; IRQ1 (PS/2 keyboard) remapped to interrupt 33
no_error_code_interrupt_handler 33

global exception_handler_table
section .data
exception_handler_table:
    dd interrupt_handler_0
    dd interrupt_handler_1
    dd interrupt_handler_2
    dd interrupt_handler_3
    dd interrupt_handler_4
    dd interrupt_handler_5
    dd interrupt_handler_6
    dd interrupt_handler_7
    dd interrupt_handler_8
    dd interrupt_handler_9
    dd interrupt_handler_10
    dd interrupt_handler_11
    dd interrupt_handler_12
    dd interrupt_handler_13
    dd interrupt_handler_14
    dd interrupt_handler_15
    dd interrupt_handler_16
    dd interrupt_handler_17
    dd interrupt_handler_18
    dd interrupt_handler_19
    dd interrupt_handler_20
    dd interrupt_handler_21
    dd interrupt_handler_22
    dd interrupt_handler_23
    dd interrupt_handler_24
    dd interrupt_handler_25
    dd interrupt_handler_26
    dd interrupt_handler_27
    dd interrupt_handler_28
    dd interrupt_handler_29
    dd interrupt_handler_30
    dd interrupt_handler_31
