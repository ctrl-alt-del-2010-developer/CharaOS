#ifndef EXT2_H
#define EXT2_H

#include <stdint.h>

// Yapıların arasına boşluk girmemesi için "packed" kullanıyoruz
typedef struct {
    uint32_t s_inodes_count;
    uint32_t s_blocks_count;
    // ... (diğer alanlar) ...
    uint16_t s_magic;           // 0xEF53 olmalı
    // ...
} __attribute__((packed)) ext2_superblock_t;

typedef struct {
    uint32_t bg_block_bitmap;
    uint32_t bg_inode_bitmap;
    uint32_t bg_inode_table;    // Inode tablosunun başladığı blok
    uint16_t bg_free_blocks_count;
    uint16_t bg_free_inodes_count;
    uint16_t bg_used_dirs_count;
    uint16_t bg_pad;
    uint32_t bg_reserved[3];
} __attribute__((packed)) ext2_group_desc_t;

typedef struct {
    uint16_t i_mode;
    uint16_t i_uid;
    uint32_t i_size;
    // ... (diğer alanlar) ...
    uint32_t i_block[15];       // Veri bloklarının listesi
    // ...
} __attribute__((packed)) ext2_inode_t;

typedef struct {
    uint32_t inode;         // Inode numarası
    uint16_t rec_len;       // Bu girişin toplam uzunluğu
    uint8_t name_len;       // Dosya isminin uzunluğu
    uint8_t file_type;      // Dosya tipi (1: normal, 2: dizin vs.)
    char name[];            // Dosya ismi (esnek dizi)
} __attribute__((packed)) ext2_dir_entry_t;

#endif