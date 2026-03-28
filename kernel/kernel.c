#include <stdint.h>

// 1. Küresel Değişkenler (Burada tanımlanmalı)
uint32_t GLOBAL_LFB = 0;
uint32_t GLOBAL_PITCH = 0;
int gfx_cursor_x = 50;
int gfx_cursor_y = 50;

// 2. Fonksiyon Prototipleri (Derleyiciye haber veriyoruz)
void clear_screen_gfx(uint32_t color);
void kprint(char* message, uint32_t color);
void newline();
void draw_char(int x, int y, char c, uint32_t color, uint32_t lfb, uint32_t pitch);
int compare_string(char s1[], char s2[]);
void execute_command(char *input);

// 3. Ana Giriş Fonksiyonu
void kernel_main(uint32_t lfb, uint32_t pitch) {
    // Eğer gelen lfb adresi mantıksızsa QEMU standart adresini zorla
    if (lfb < 0x01000000) {
        lfb = 0xFD000000; 
    }

    uint32_t* fb = (uint32_t*)lfb;

    // EKRANI TERTEMİZ KIRMIZI YAP
    // (Cızırtı varsa bu renk her şeyi ezer geçer)
    for (int i = 0; i < 640 * 480; i++) {
        fb[i] = 0xFF0000; 
    }

    while(1);
}
// 4. Komut İşleme Fonksiyonu
void execute_command(char *input) {
    if (input[0] == '\0') return;

    if (compare_string(input, "yardim") == 0) {
        kprint("Komutlar: yardim, temizle, kapat\n", 0x00FFFF);
    } else {
        kprint("Hata: Bilinmeyen komut!\n", 0xFF0000);
    }
    newline();
    kprint("[root@charaOS]# ", 0xFFFFFF);
}

// 5. String Karşılaştırma (Hata veren yer burasıydı, artık burada!)
int compare_string(char s1[], char s2[]) {
    int i;
    for (i = 0; s1[i] == s2[i]; i++) {
        if (s1[i] == '\0') return 0;
    }
    return s1[i] - s2[i];
}