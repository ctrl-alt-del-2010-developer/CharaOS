#!/bin/bash
set -e

# 1. Temizlik
rm -f boot/*.bin boot/*.o kernel/*.o kernel/cpu/*.o drivers/*.o kernel.bin charaos.img

echo "--- CharaOS Derleme Islemi Basladi ---"

# 2. Derleme (Bootloader & Entry)
nasm -f bin boot/boot.asm -o boot/boot.bin
nasm -f elf boot/kernel_entry.asm -o boot/kernel_entry.o

# 3. Derleme Parametreleri
PARAMS="-m32 -c -std=gnu99 -ffreestanding -O2 -Wall -fno-stack-protector -fno-pic -fno-pie -Iinclude -Ikernel/cpu -Idrivers -I."

echo "C dosyalari derleniyor..."
gcc $PARAMS kernel/kernel.c -o kernel/kernel.o
gcc $PARAMS kernel/cpu/ports.c -o kernel/cpu/ports.o
gcc $PARAMS drivers/screen.c -o drivers/screen.o
gcc $PARAMS drivers/ata.c -o drivers/ata.o
gcc $PARAMS drivers/keyboard.c -o drivers/keyboard.o
gcc $PARAMS drivers/pci_net.c -o drivers/pci_net.o


# ... derleme kısımları aynı ...

# Linkleme: kernel_entry.o MUTLAKA İLK SIRADA OLMALI!
ld -m elf_i386 -Ttext 0x1000 --oformat binary -o kernel.bin \
    boot/kernel_entry.o \
    kernel/kernel.o \
    kernel/cpu/ports.o \
    drivers/screen.o \
    drivers/ata.o \
    drivers/keyboard.o

# Sektörleri 512'nin katına tamamla (En önemli kısım!)
# Eğer 50 sektör okuyorsak dosya tam 25600 byte olmalı.
truncate -s 25600 kernel.bin

cat boot/boot.bin kernel.bin > charaos.img
# Birleştir


if [ ! -f charafs.img ]; then
    echo "UYARI: charafs.img bulunamadi! Bos bir dosya olusturuluyor..."
    truncate -s 10M charafs.img
fi

echo "--- DERLEME BASARILI! ---"

# 7. QEMU (İki diski de bağlıyoruz)
# index=0: CharaOS (Sistem)
# index=1: CharaFS (Dosya Sistemi)
qemu-system-i386 -m 256M \
    -drive format=raw,file=charaos.img,index=0,if=ide \
    -drive format=raw,file=charafs.img,index=1,if=ide \
    -vga std \
    -display sdl,window-close=on || qemu-system-i386 -drive format=raw,file=charaos.img -vga std