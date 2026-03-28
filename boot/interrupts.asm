[bits 32]
global load_idt
global irq1
extern irq_handler ; klavye_handler değil, irq_handler'ı çağıracağız!

load_idt:
    mov edx, [esp + 4]
    lidt [edx]
    sti
    ret

irq1:
    pusha
    call irq_handler ; C'deki shell mantığını ateşle
    mov al, 0x20
    out 0x20, al     ; EOI (İşlem tamam mesajı)
    popa
    iret