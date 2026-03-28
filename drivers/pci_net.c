#include "pci_net.h"
#include "../kernel/cpu/ports.h"
#include "screen.h"

net_device_t ndevs[4];
int ndev_count = 0;
unsigned int global_sata_bar = 0;

void net_init(unsigned int io_base) {
    outb(io_base + 0x52, 0x00);
    outb(io_base + 0x37, 0x10);
    while((inb(io_base + 0x37) & 0x10) != 0);
}

void cnd_init() {
    ndev_count = 0;
    for (int bus = 0; bus < 256; bus++) {
        for (int slot = 0; slot < 32; slot++) {
            unsigned int conf = (1 << 31) | (bus << 16) | (slot << 11);
            outl(0xCF8, conf);
            if ((inl(0xCFC) & 0xFFFF) != 0xFFFF) {
                outl(0xCF8, conf | 0x08);
                if (((inl(0xCFC) >> 24) & 0xFF) == 0x02) {
                    if (ndev_count < 4) {
                        outl(0xCF8, conf | 0x10);
                        ndevs[ndev_count].io_base = inl(0xCFC) & ~1;
                        for(int i=0; i<6; i++) ndevs[ndev_count].mac[i] = inb(ndevs[ndev_count].io_base + i);
                        ndevs[ndev_count].name[0] = 'e'; ndevs[ndev_count].name[1] = 't';
                        ndevs[ndev_count].name[2] = 'h'; ndevs[ndev_count].name[3] = '0' + ndev_count;
                        ndevs[ndev_count].name[4] = '\0';
                        ndevs[ndev_count].is_up = 0;
                        ndev_count++;
                    }
                }
            }
        }
    }
}

void net_scan() {
    kprint("Ag Kartlari Araniyor...\n", 0x0B);
    cnd_init(); // Kartları tara ve listele
    for(int i=0; i<ndev_count; i++) {
        kprint("Kart: ", 0x0A); kprint(ndevs[i].name, 0x07);
        kprint(" IO: ", 0x07); kprint_hex(ndevs[i].io_base); newline();
    }
}

void pci_scan() {
    kprint("PCI Taraniyor...\n", 0x0E);
    for (int bus = 0; bus < 256; bus++) {
        for (int slot = 0; slot < 32; slot++) {
            unsigned int config_addr = (1 << 31) | (bus << 16) | (slot << 11);
            outl(0xCF8, config_addr);
            unsigned int vd = inl(0xCFC);
            if ((vd & 0xFFFF) != 0xFFFF) {
                outl(0xCF8, config_addr | 0x08);
                unsigned char class_code = (inl(0xCFC) >> 24) & 0xFF;
                kprint("Aygit: ", 0x07); kprint_hex(vd);
                kprint(" Class: ", 0x07); kprint_hex(class_code); newline();
                if (class_code == 0x01) {
                    kprint("Depolama Bulundu!\n", 0x0A);
                    outl(0xCF8, config_addr | 0x24);
                    global_sata_bar = inl(0xCFC) & 0xFFFFFFF0;
                }
            }
        }
    }
}
