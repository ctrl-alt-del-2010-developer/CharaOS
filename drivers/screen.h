
#include "../kernel/cpu/ports.h" // Eğer Makefile'da -Ikernel/cpu varsa direkt böyle yazılır

extern uint32_t GLOBAL_LFB;
extern uint32_t GLOBAL_PITCH;
extern int gfx_cursor_x;
extern int gfx_cursor_y;


#ifndef SCREEN_H
#define SCREEN_H

// Ekran Sabitleri
#define VIDEO_ADDRESS 0xb8000
#define MAX_ROWS 25
#define MAX_COLS 80
#define WHITE_ON_BLACK 0x0f

// Fonksiyon Protipleri

void clear_screen();
void kprint(char* message, uint32_t color); // <--- BU SATIRIN EKLENDİĞİNDEN EMİN OL
void newline();
void put_char(char c, char color, int r, int cl);
void clear_screen_gfx(uint32_t color);
void draw_pixel(int x, int y, uint32_t color);
void draw_char(int x, int y, char c, uint32_t color, uint32_t lfb, uint32_t pitch);
void kprint_gfx(char* message, uint32_t color, uint32_t lfb, uint32_t pitch);
void kprint_hex(unsigned int n);

#endif