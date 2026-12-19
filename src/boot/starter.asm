bits 16
org 0x7C00
jmp _START


_START:

    mov [MEDIA], dl

    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    sti

    clc
    mov ah, 0x41
    mov bx, 0x55AA
    mov dl, [MEDIA]
    int 13h
    jc NOLBA

    call LOAD_SECTORS

    jmp $


    
_DATA:

    MEDIA db 0
    NOLBA_MSG     db "LBA not supported! HALT.", 0
    LOAD_MSG      db "Loading sectors, please wait..", 0
    DISK_ERR_MSG  db "Failed to read boot sectors. Please consult with a technician for advice.", 0
    ERR_CODE_MSG  db "Error code: ", 0
    align 4
    DISK_PACKET:
        db 0x10
        db 0
        dw 64
        dw 0x7E00
        dw 0x0000
        dq 1


    %include "src/boot/print.asm"

    NOLBA:
        mov si, NOLBA_MSG
        call PRINTSTRING
        jmp $

    DISK_ERROR:
        push ax

        mov si, DISK_ERR_MSG
        call PRINTSTRING

        jmp $
    
    LOAD_SECTORS:
        mov si, LOAD_MSG
        call PRINTSTRING

        clc
        mov si, DISK_PACKET
        mov ax, 0x4200
        mov dl, [MEDIA]
        int 13h
        jc DISK_ERROR
        jmp 0x7E00
        


times 510-($-$$) db 0
dw 0xAA55
