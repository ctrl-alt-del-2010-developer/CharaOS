gdt_start:
    dd 0x0          ; Boş giriş (Null Descriptor)
    dd 0x0

gdt_code:           ; Kod Segmenti
    dw 0xffff       ; Limit (0-15 bit)
    dw 0x0          ; Base (0-15 bit)
    db 0x0          ; Base (16-23 bit)
    db 10011010b    ; Flags (Present, Ring 0, vb.)
    db 11001111b    ; Flags + Limit (16-19 bit)
    db 0x0          ; Base (24-31 bit)

gdt_data:           ; Veri Segmenti
    dw 0xffff
    dw 0x0
    db 0x0
    db 10010010b
    db 11001111b
    db 0x0

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start