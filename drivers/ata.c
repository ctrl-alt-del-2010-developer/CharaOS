// 1. TEMEL TİPLER VE PORT FONKSİYONLARI
#include "../include/ext2.h"

typedef unsigned char  uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int   uint32_t;

extern void outb(uint16_t port, uint8_t val);
extern uint8_t inb(uint16_t port);
extern void outw(uint16_t port, uint16_t val);
extern uint16_t inw(uint16_t port);
extern void kprint(char* str, uint8_t color);

// 2. GÜVENLİ ATA FONKSİYONLARI (DONMAYI ÖNLER)
int wait_BSY() {
    uint32_t timeout = 1000000;
    while ((inb(0x1F7) & 0x80) && timeout > 0) timeout--;
    return timeout > 0;
}

int wait_DRQ() {
    uint32_t timeout = 1000000;
    while (!(inb(0x1F7) & 0x08) && timeout > 0) timeout--;
    return timeout > 0;
}

void ata_read_sectors(uint8_t drive, uint32_t lba, uint8_t count, uint16_t *buffer) {
    if (!wait_BSY()) return;
    outb(0x1F6, (drive == 0 ? 0xE0 : 0xF0) | ((lba >> 24) & 0x0F));
    outb(0x1F2, count);
    outb(0x1F3, (uint8_t)lba);
    outb(0x1F4, (uint8_t)(lba >> 8));
    outb(0x1F5, (uint8_t)(lba >> 16));
    outb(0x1F7, 0x20);

    for (int i = 0; i < count; i++) {
        if (!wait_DRQ()) { kprint("[HATA] Disk Okuma Dondu!\n", 0x0C); return; }
        for (int j = 0; j < 256; j++) buffer[i * 256 + j] = inw(0x1F0);
    }
}

void ata_write_sectors(uint8_t drive, uint32_t lba, uint8_t count, uint16_t *buffer) {
    if (!wait_BSY()) return;
    outb(0x1F6, (drive == 0 ? 0xE0 : 0xF0) | ((lba >> 24) & 0x0F));
    outb(0x1F2, count);
    outb(0x1F3, (uint8_t)lba);
    outb(0x1F4, (uint8_t)(lba >> 8));
    outb(0x1F5, (uint8_t)(lba >> 16));
    outb(0x1F7, 0x30);

    for (int i = 0; i < count; i++) {
        if (!wait_DRQ()) { kprint("[HATA] Disk Yazma Dondu!\n", 0x0C); return; }
        for (int j = 0; j < 256; j++) outw(0x1F0, buffer[i * 256 + j]);
    }
}

// 3. UYKU ÖNCESİ SÜPER BASİT EDİT
void run_edit(char* filename, char* content) {
    uint16_t sector_buffer[256];
    uint8_t drive = 1;
    uint32_t target_inode = 0;
    uint32_t root_dir_lba = 0;

    // 1. ADIM: Root Dizininin yerini (LBA) bul (Kernelndeki çalışan mantık)
    // Grup tanımlayıcıdan Inode tablosunu buluyoruz
    ata_read_sectors(drive, 4, 1, sector_buffer);
    ext2_group_desc_t* gd = (ext2_group_desc_t*)sector_buffer;
    uint32_t base_lba = gd->bg_inode_table * 2;

    // Root dizininin gerçek LBA'sını tarayarak bulalım
    for (int s = 0; s < 4; s++) {
        ata_read_sectors(drive, base_lba + s, 1, sector_buffer);
        for (int offset = 0; offset < 512; offset += 256) {
            uint32_t* potential_block = (uint32_t*)((uint8_t*)sector_buffer + offset + 40);
            if (*potential_block > 0 && *potential_block < 1440) {
                root_dir_lba = (*potential_block) * 2;
                break;
            }
        }
        if (root_dir_lba != 0) break;
    }

    if (root_dir_lba == 0) {
        kprint("\n[HATA] Root LBA bulunamadi!", 0x0C);
        return;
    }

    // 2. ADIM: Dosyayı (ismail.txt) bu LBA içinde ara
    ata_read_sectors(drive, root_dir_lba, 1, sector_buffer);
    uint8_t* ptr = (uint8_t*)sector_buffer;
    uint32_t current_off = 0;
    uint32_t fn_len = 0;
    while(filename[fn_len] != '\0') fn_len++;

    while (current_off < 512) {
        ext2_dir_entry_t* entry = (ext2_dir_entry_t*)ptr;
        if (entry->rec_len < 8) break;

        if (entry->inode != 0 && entry->name_len == fn_len) {
            int match = 1;
            for(int i=0; i<fn_len; i++) {
                if(entry->name[i] != filename[i]) { match = 0; break; }
            }
            if(match) {
                target_inode = entry->inode;
                break;
            }
        }
        current_off += entry->rec_len;
        ptr += entry->rec_len;
    }

    if (target_inode == 0) {
        kprint("\n[HATA] Dosya bulunamadi!", 0x0C);
        return;
    }

    // 3. ADIM: Veriyi LBA 1000'e yaz
    uint16_t data_buf[256];
    for(int i=0; i<256; i++) data_buf[i] = 0;
    uint32_t c_len = 0;
    while(content[c_len] != '\0') c_len++;
    for(int i=0; i<c_len && i<511; i++) ((char*)data_buf)[i] = content[i];
    
    ata_write_sectors(drive, 1000, 1, data_buf);

    // 4. ADIM: Inode Tablosunu Güncelle (Mühürleme)
    uint32_t inode_index = target_inode - 1;
    uint32_t s_off = (inode_index * 256) / 512;
    uint32_t b_off = (inode_index * 256) % 512;

    uint16_t inode_sector[256];
    ata_read_sectors(drive, base_lba + s_off, 1, inode_sector);
    
    // i_size (byte 4) ve i_block[0] (byte 40) güncelle
    uint8_t* in_ptr = (uint8_t*)inode_sector + b_off;
    *(uint32_t*)(in_ptr + 4) = c_len;   // Dosya boyutu
    *(uint32_t*)(in_ptr + 40) = 500;   // Veri bloğu (Blok 500 = LBA 1000)

    ata_write_sectors(drive, base_lba + s_off, 1, inode_sector);
    
    kprint("\n[TAMAM] CharaOS mühürledi! cat yap kanka.", 0x0A);
}