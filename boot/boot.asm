[org 0x7c00]
KERNEL_OFFSET equ 0x1000 
CODE_SEG      equ 0x08
DATA_SEG      equ 0x10

mov [BOOT_DRIVE], dl
mov bp, 0x9000
mov sp, bp

; Kernel'ı oku (DH = 50 sektör)
mov bx, KERNEL_OFFSET 
mov dh, 50              
mov dl, [BOOT_DRIVE]  
call disk_load

; VBE 800x600 32-bit Moduna Geç
mov ax, 0x4F02
mov bx, 0x4115          
int 0x10

; LFB Adresini Al ve 0x7000'e yaz
mov di, 0x8000
mov cx, 0x4115
mov ax, 0x4F01
int 0x10
mov eax, [0x8028]
mov [0x7000], eax

; 32-bit Korumalı Moda Geçiş
cli
lgdt [gdt_descriptor]
mov eax, cr0
or eax, 0x1
mov cr0, eax
jmp CODE_SEG:init_pm

%include "boot/disk_load.asm"
%include "boot/gdt.asm"


; BURASI ÇOK KRİTİK: LFB adresi bazen 0x8028'dedir, bazen değildir.
; Kernel'a geçerken yığını (stack) 0x90000 yerine 0x7C00'ün altına çekelim.
[bits 32]
init_pm:
    mov ax, DATA_SEG
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    
    mov ebp, 0x7000     ; Stack'i kernel'dan (0x1000) aşağıya çek
    mov esp, ebp

    ; Adresi 0x8028'den çekip pushla
    mov eax, [0x8028]
    push dword 2560     ; 640x480 için Pitch (640*4)
    push eax            ; LFB
    call KERNEL_OFFSET
    jmp $

; --- KRİTİK ALAN: BUNLAR EN SONDA OLMALI ---
BOOT_DRIVE db 0
times 510-($-$$) db 0
dw 0xaa55