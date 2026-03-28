# Derleyici ayarları (Ubuntu'daki standart araçlar)
CC = gcc
LD = ld
AS = nasm

# Bayraklar
CFLAGS = -ffreestanding -m32 -g -fno-pie -fno-stack-protector -nostdlib -I. -Ikernel -Ikernel/cpu -Idrivers
LDFLAGS = -m elf_i386 -T linker.ld --oformat binary

# Dosya Yolları (Tam olarak senin klasör yapına göre)
BOOT_DIR = boot
KERNEL_DIR = kernel
DRIVERS_DIR = drivers

# Nesne dosyaları
# Nesne dosyaları - BURAYI GÜNCELLE
OBJ = ${KERNEL_DIR}/kernel.o \
      ${KERNEL_DIR}/cpu/ports.o \
      ${DRIVERS_DIR}/screen.o \
      ${DRIVERS_DIR}/pci_net.o \
      ${DRIVERS_DIR}/keyboard.o  # <--- BU SATIRI EKLE
	  
# Varsayılan hedef
all: charaos-image.bin

# QEMU Çalıştırma
run: charaos-image.bin
	qemu-system-i386 -drive format=raw,file=charaos-image.bin

# İmaj birleştirme (Yollara dikkat!)
charaos-image.bin: ${BOOT_DIR}/boot.bin kernel.bin
# 1. Bootloader ve Kernel'ı birleştir
	cat ${BOOT_DIR}/boot.bin kernel.bin > charaos-image.bin
# 2. Dosyayı standart bir 1.44MB disket boyutuna tamamla (Padding)
	truncate -s 1440k charaos-image.bin
# Kernel binary oluşturma
# Kernel binary oluştururken kernel_entry.o'yu en başa koy!
kernel.bin: ${BOOT_DIR}/kernel_entry.o ${OBJ}
	${LD} -o $@ ${LDFLAGS} $^
# Derleme kuralları
%.o: %.c
	${CC} ${CFLAGS} -c $< -o $@

${BOOT_DIR}/%.o: ${BOOT_DIR}/%.asm
	${AS} $< -f elf -o $@

${BOOT_DIR}/%.bin: ${BOOT_DIR}/%.asm
	${AS} -i ${BOOT_DIR}/ $< -f bin -o $@

clean:
	rm -rf *.bin *.o ${KERNEL_DIR}/*.o ${DRIVERS_DIR}/*.o ${KERNEL_DIR}/cpu/*.o ${BOOT_DIR}/*.bin ${BOOT_DIR}/*.o