global outb
global outw
global inb

; outb - send a byte to an I/O port
; stack: [esp + 8] data byte
;        [esp + 4] I/O port address
outb:
    mov al, [esp + 8]
    mov dx, [esp + 4]
    out dx, al
    ret

; outw - send a 16-bit word to an I/O port
; stack: [esp + 8] data word
;        [esp + 4] I/O port address
outw:
    mov ax, [esp + 8]
    mov dx, [esp + 4]
    out dx, ax
    ret

; inb - read a byte from an I/O port
; stack: [esp + 4] I/O port address
inb:
    mov dx, [esp + 4]
    xor eax, eax
    in  al, dx
    ret
