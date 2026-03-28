#include "screen.h"
#include "../kernel/cpu/ports.h" 
#include <stdint.h>
#include "fonts.h"

extern uint32_t GLOBAL_LFB;
extern uint32_t GLOBAL_PITCH;
extern int gfx_cursor_x;
extern int gfx_cursor_y;

void draw_char(int x, int y, char c, uint32_t color, uint32_t lfb, uint32_t pitch) {
    uint32_t* fb = (uint32_t*)lfb;
    
    // TEST: Eğer karakter '!' ise ekranın o bölgesine 8x8 beyaz bir kare çiz
    // Eğer bunu görürsen, fonksiyon çalışıyor ama fontun içi boş demektir!
    if (c == '!') {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                fb[(y + i) * (pitch / 4) + (x + j)] = 0xFFFFFF;
            }
        }
        return;
    }

    // Normal font çizme kodun buranın altında kalsın...
}

void kprint(char* message, uint32_t color) {
    if (GLOBAL_LFB == 0) return;

    for (int i = 0; message[i] != '\0'; i++) {
        if (message[i] == '\n') {
            gfx_cursor_x = 10;
            gfx_cursor_y += 12;
            continue;
        }
        
        draw_char(gfx_cursor_x, gfx_cursor_y, message[i], color, GLOBAL_LFB, GLOBAL_PITCH);
        gfx_cursor_x += 8;
        
        if (gfx_cursor_x > 750) { // Ekran sonu kontrolü
            gfx_cursor_x = 10;
            gfx_cursor_y += 12;
        }
    }
}

void kprint_hex(uint32_t n) {
    char sz[] = "0x00000000";
    char hex[] = "0123456789ABCDEF";
    for (int i = 7; i >= 0; i--) {
        sz[i + 2] = hex[n & 0xF];
        n >>= 4;
    }
    kprint(sz, 0xFFFF00); // Sarı renkte basar
}

void clear_screen_gfx(uint32_t color) {
    if (GLOBAL_LFB == 0) return;
    for (int y = 0; y < 768; y++) {
        for (int x = 0; x < 1024; x++) {
            uint32_t* pixel = (uint32_t*)(GLOBAL_LFB + (y * GLOBAL_PITCH) + (x * 4));
            *pixel = color;
        }
    }
}

void newline() {
    gfx_cursor_x = 10;
    gfx_cursor_y += 12;
}

void update_cursor(int x, int y) {} // Grafik modunda boş kalabilir