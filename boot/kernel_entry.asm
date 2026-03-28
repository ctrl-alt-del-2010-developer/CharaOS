[bits 32]
global _start
extern kernel_main

_start:
    ; Bootloader'dan gelen yığın (stack) yapısını koruyarak parametreleri al
    ; esp + 4 -> LFB Adresi
    ; esp + 8 -> Pitch
    push dword [esp + 8]
    push dword [esp + 4]
    
    call kernel_main
    
    ; Kernel biterse sistemi kilitle (cızırtıyı önler)
    cli
    hlt
    jmp $