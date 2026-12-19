bits 16

CURSOR_Y db 0

SET_CURSOR:
    mov ah, 0x02
    xor bx, bx
    mov dh, byte [CURSOR_Y]
    mov dl, 0
    int 10h
    ret
CURSOR_CONFIG:
    mov ah, 0x03
    mov bh, 0
    int 10h
    mov [CURSOR_Y], dh
    call SET_CURSOR
    ret
DISPLAY_CONFIG:
    mov ah, 0
    mov al, 03h
    int 10h
    mov [CURSOR_Y], 0
    call SET_CURSOR
    ret
PRINTCHAR:
    mov ah, 0Eh
    int 10h
    ret
PRINTSTRING:
    lodsb
    cmp al, 0
    je .DONE

    call PRINTCHAR
    jmp PRINTSTRING

    .DONE:
        cmp di, 1
        je return

        inc byte [CURSOR_Y]
        call SET_CURSOR

        return:
        ret