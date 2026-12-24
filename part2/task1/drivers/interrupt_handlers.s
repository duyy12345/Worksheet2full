global load_idt

; load_idt - load the Interrupt Descriptor Table register (IDTR)
; stack: [esp + 4] address of struct IDT
load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret
