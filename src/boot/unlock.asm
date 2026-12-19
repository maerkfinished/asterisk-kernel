bits 16
org 0x7c00

jmp _start

boot_disk db 0
bdisk_max db 0

DISK_PACKET:
    db 0x10          ; packet size
    db 0             ; always 0
    dw 32            ; sectors
    dw 0x7E00        ; transfer buffer part 1
    dw 0x0000        ; transfer buffer part 2
    dq 1

print_char:
    mov ah, 0x0e
    int 10h
    ret
print_string:
.print_loop:
    lodsb
    cmp al, 0
    je .done
    call print_char
    jmp .print_loop
.done:
    ret

disk_fail:
    mov si, read_error_msg
    call print_string
    mov si, ax
    call print_string
    jmp $
disk_no_lba:
    mov si, nolba_msg
    call print_string
    jmp $

reading_msg    db "Loading sectors..", 0
read_error_msg db "Disk Read Error", 0
nolba_msg      db "LBA not supported!", 0

_start:

    mov [boot_disk], dl

    cli
    xor ax, ax
    mov ss, ax
    mov ds, ax
    mov es, ax
    mov sp, 0x7c00
    sti

    xor ax, ax
    xor di, di
    mov es, di

    cmp [boot_disk], 0x80
    jb .floppy
    jle .disk
    .floppy:
        mov [bdisk_max], 18
        jmp .check_pass
    .disk:
        mov [bdisk_max], 63
        jmp .check_pass
    .check_pass:

    mov si, reading_msg
    call print_string


    clc
    mov ah, 0x41
    mov dl, [boot_disk]
    mov bx, 0x55AA
    int 0x13
    jc disk_no_lba


    clc
    xor ax, ax
    mov si, DISK_PACKET
    mov ah, 0x42
    mov dl, [boot_disk]
    int 0x13
    jc disk_fail 
    jmp 0x7E00

    ; xor dh, dh
    ; mov cx, 0x0002
    ; mov ax, 0x0000
    ; mov es, ax          ; Destination Segment ES=0x0000
    ; mov bx, 0x7e00      ; Destination Offset BX=0x7E0
    ; mov di, 64

; .disk_read_loop:
;     push di
;     mov ah, 0x02
;     mov al, 1
;     int 0x13
;     jc disk_fail
;     pop di

;     add bx, 512
;     dec di
;     jz .disk_read_done

;     inc cl
;     cmp cl, [bdisk_max]
;     jle .disk_read_loop

;     mov cl, 1
;     inc dh
;     cmp dh, 2
;     jl .disk_read_loop

;     mov dh, 0
;     inc ch
;     jmp .disk_read_loop
.disk_read_done:
    jmp 0x7e00

times 510-($-$$) db 0
dw 0xAA55