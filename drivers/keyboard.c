#include "keyboard.h"
#include "screen.h"
#include "../kernel/cpu/ports.h"

extern void execute_command(char *input);

// screen.c'deki yeni nesil değişkenlerimizi çağırıyoruz
extern int gfx_cursor_x;
extern int gfx_cursor_y;
extern uint32_t GLOBAL_LFB;
extern uint32_t GLOBAL_PITCH;

char shell_buffer[256];
int shell_idx = 0;

const char ascii_table[] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0,
    '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' '
};

void irq_handler() {
    unsigned char status = inb(0x64);
    if (!(status & 0x01)) {
        outb(0x20, 0x20);
        return;
    }

    unsigned char scancode = inb(0x60);
    if (scancode & 0x80) {
        outb(0x20, 0x20);
        return;
    }

    if (scancode > 0 && scancode < 58) {
        // --- ENTER ---
        if (scancode == 0x1C) {
            shell_buffer[shell_idx] = '\0';
            newline(); // Yeni nesil newline (gfx_cursor_y'yi artırır)
            if (shell_idx > 0) execute_command(shell_buffer);
            shell_idx = 0;
            kprint("[root@charaOS]# ", 0x00FF00); // Yeşil root yazısı
        } 
        // --- BACKSPACE (Grafik Modu Uyumu) ---
        else if (scancode == 0x0E) {
            if (shell_idx > 0) {
                shell_idx--; 
                
                // 1. İmleci bir harf genişliği (8 piksel) geri al
                if (gfx_cursor_x > 10) {
                    gfx_cursor_x -= 8;
                } else if (gfx_cursor_y > 10) {
                    gfx_cursor_y -= 12;
                    gfx_cursor_x = 780; // Satır sonuna dön
                }

                // 2. O noktaya siyah bir kare (boşluk) çizerek harfi sil
                // draw_char fonksiyonunu boşluk (' ') ve siyah (0x000000) ile çağırıyoruz
                draw_char(gfx_cursor_x, gfx_cursor_y, ' ', 0x000000, GLOBAL_LFB, GLOBAL_PITCH);
            }
        }
        // --- HARFLER ---
        else {
            char letter = ascii_table[(int)scancode];
            if (letter > 0 && shell_idx < 255) {
                shell_buffer[shell_idx++] = letter;
                char str[2] = {letter, '\0'};
                kprint(str, 0xFFFFFF); // Beyaz harf bas
            }
        }
    }

    outb(0x20, 0x20);
}