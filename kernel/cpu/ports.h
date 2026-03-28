#ifndef PORTS_H
#define PORTS_H

#include <stdint.h> // uint16_t ve uint32_t tipleri için ŞART kanka!

unsigned char inb(unsigned short port);
void outb(unsigned short port, unsigned char data);

// 16-bit (Word) İşlemleri - Disk için en kritiği bu!
unsigned short inw(unsigned short port);
void outw(unsigned short port, unsigned short data);

// 32-bit (Long) İşlemleri
unsigned int inl(unsigned short port);
void outl(unsigned short port, unsigned int data);

#define port_byte_in inb
#define port_byte_out outb

#endif