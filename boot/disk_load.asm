disk_load:
    pusha
    push dx
    mov ah, 0x02
    mov al, dh
    mov ch, 0x00
    mov dh, 0x00
    mov cl, 0x02    ; 2. sektörden başla
    int 0x13
    jc disk_error   ; Carry flag varsa hata vardır!
    pop dx
    popa
    ret

disk_error:
    ; Eğer buraya düşerse ekran karıncalanır, çünkü disk okunmamıştır.
    ; Basitçe sistemi kilitleyelim ki hatayı anlayalım.
    mov ah, 0x0e
    mov al, 'E'     ; Error'ın E'si
    int 0x10
    jmp $