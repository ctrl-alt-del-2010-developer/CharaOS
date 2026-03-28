#ifndef ATA_H
#define ATA_H

#include <stdint.h>

// ATA sektör okuma fonksiyonunun prototipi
void ata_read_sectors(uint8_t drive, uint32_t lba, uint8_t count, uint16_t* buffer);
void ata_write_sectors(uint8_t drive, uint32_t lba, uint8_t count, uint16_t *buffer);

#endif