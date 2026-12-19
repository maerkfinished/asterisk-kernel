bits 16
org 0x7E00
jmp _START

_START:

    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7E00
    sti

    call CURSOR_CONFIG

    mov si, LOAD_SUCCESS
    call PRINTSTRING

    in al, 0x92
    or al, 2
    out 0x92, al

    mov [CURSOR_Y], 0
    call SET_CURSOR


    xor ax, ax
    mov es, ax
    mov di, vbe_info_block
    mov word [es:di], 0x4256 ; VB
    mov word [es:di + 2], 0x3245 ; E2
    mov ax, 0x4F00
    int 0x10

    cmp ax, 0x004F
    jne skip_vbe

    mov si, [vbe_info_block + 0x0E]
    mov ax, [vbe_info_block + 0x10]
    mov fs, ax

    xor ax, ax
    mov es, ax

    .next:
	mov cx, [fs:si]
        cmp cx, 0xFFFF
	je .nsdone

	cmp word [mode_info_block + 0x12], 1920
	ja .nsdone
	cmp word [mode_info_block + 0x14], 1080
	ja .nsdone
	

	mov ax, 0x4F01
	mov di, mode_info_block
	int 0x10
	cmp ax, 0x004F
	jne .skipns

	mov ax, [mode_info_block + 0x00]
	and ax, 0x0091
	cmp ax, 0x0091
	jne .skipns

	cmp byte [mode_info_block + 0x19], 32
	jne .skipns

	movzx eax, word [mode_info_block + 0x12]
	movzx ebx, word [mode_info_block + 0x14]
	mul ebx

	cmp eax, [best_pixels]
	jbe .skipns

	mov [best_pixels], eax
	mov [best_mode], cx
	mov eax, [mode_info_block + 0x28]
	mov [best_fb_addr], eax
	mov ax, [mode_info_block + 0x10]
	mov [best_pitch], ax
	mov ax, [mode_info_block + 0x12]
        mov [best_width], ax
        mov ax, [mode_info_block + 0x14]
        mov [best_height], ax
    .skipns:
	add si, 2
	jmp .next

    .nsdone:
	mov ax, 0x4F02
	mov bx, [best_mode]
	or bx, 0x4000
	int 0x10

	xor ax, ax
	mov ds, ax

	mov eax, [best_fb_addr]
	mov [0x0500], eax
	mov ax, [best_width]
	mov [0x0504], ax
	mov ax, [best_height]
	mov [0x0506], ax
	mov ax, [best_pitch]
	mov [0x0508], ax
	mov byte [0x050A], 32



    skip_vbe:

    ; mov ah, 0
    ; mov al, 12h
    ; mov bh, 07h
    ; int 10h

    ; Load Global Descriptor Table
    cli
    lgdt[gdt_descriptor]

    ; Switch to 32-bit mode
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp CODE_SEG:init_pm

    ; ------------- GDT DECLARATION -------------
    gdt_start:
        dq 0x0 ; Null descriptor

    gdt_code:
        dw 0xFFFF    ; Limit (bits 0-15)
        dw 0x0       ; Base  (bits 0-15)
        db 0x0       ; Base  (bits 16-23)
        db 10011010b ; Access byte: Present, Ring 0, Code, Executable, Readable
        db 11001111b ; Flags (4KB granularity, 32-bit) + Limit (bits 16-19)
        db 0x0       ; Base  (bits 24-31)

    gdt_data:
        dw 0xFFFF    ; Limit (bits 0-15)
        dw 0x0       ; Base  (bits 0-15)
        db 0x0       ; Base  (bits 16-23)
        db 10010010b ; Access byte: Present, Ring 0, Data, Writable
        db 11001111b ; Flags (4KB granurality, 32-bit) + Limit (bits 16-19)
        db 0x0       ; Base (bits 24-31)
    gdt_end:

    gdt_descriptor:
        dw gdt_end - gdt_start - 1 ; Size of GDT minus 1
        dd gdt_start               ; 32-bit linear address of GDT

    CODE_SEG equ gdt_code - gdt_start
    DATA_SEG equ gdt_data - gdt_start

    ; ------------- 32-BIT PROTECTED MODE ENTRY -------------
    bits 32
    init_pm:
        ; Update all segment registers to point to the 32-bit data selector
        mov ax, DATA_SEG
        mov ds, ax
        mov ss, ax
        mov es, ax
        mov fs, ax
        mov gs, ax
        ; Set up a new 32-bit stack pointer
        mov ebp, 0x90000
        mov esp, ebp



        mov edi, 0xB8000
        mov ecx, 80 * 25
        mov ax, 0x0F20
        rep stosw

        jmp 0x8400 ; Jump to kernel loader

_DATA:

    LOAD_SUCCESS db "Loading sectors success!", 0

    best_pixels     dd 0
    best_mode       dw 0
    best_fb_addr    dd 0
    best_pitch      dw 0
    best_width      dw 0
    best_height     dw 0
    vbe_info_block  times 512 db 0
    mode_info_block times 256 db 0


    %include "src/boot/print.asm"


times 1536-($-$$) db 0
