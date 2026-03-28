ENTRY(_start)
SECTIONS
{
    . = 0x1000;    /* Bootloader'ın kernel'i yüklediği tam adres */

    .text : {
        *(.text)
    }
    .data : {
        *(.data)
    }
    .bss : {
        *(.bss)
    }
}