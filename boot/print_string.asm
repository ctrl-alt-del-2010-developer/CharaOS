print_string:
    pusha
.loop:
    mov al, [bx]    ; BX'teki karakteri AL'ye al
    cmp al, 0       ; String bitti mi? (null terminator)
    je .done
    mov ah, 0x0e    ; BIOS teletype fonksiyonu
    int 0x10        ; Ekrana bas
    add bx, 1       ; Sonraki karakter
    jmp .loop
.done:
    popa
    ret

print_nl:           ; Yeni satıra geçme (Newline)
    pusha
    mov ah, 0x0e
    mov al, 0x0a    ; \n
    int 0x10
    mov al, 0x0d    ; \r
    int 0x10
    popa
    ret