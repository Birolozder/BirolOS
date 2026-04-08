#include "../include/vga.h"

// Ekranın hafızadaki sihirli başlangıç adresi (0xB8000)
volatile unsigned short* vga_buffer = (unsigned short*)0xB8000;
int vga_index = 0; // Ekranda nerede kaldığımızı takip eden parmak

void vga_init(void) {
    vga_index = 0;
    // Ekran 80 kolon ve 25 satırdan oluşur. Tüm ekranı boşlukla temizle.
    for (int i = 0; i < 80 * 25; i++) {
        // 0x0F siyah arkaplan üzerine beyaz yazı demek, 0x20 ise boşluk karakteri
        vga_buffer[i] = (unsigned short)0x0F20; 
    }
}

void vga_print(const char* str) {
    int i = 0;
    // Yazı bitene kadar (sıfır karakterini görene kadar) harfleri ekrana bas
    while (str[i] != '\0') {
        // Harfi al, siyah-beyaz renk (0x0F00) koduyla birleştirip tahtaya yaz
        vga_buffer[vga_index] = (unsigned short)str[i] | (unsigned short)0x0F00;
        i++;
        vga_index++;
    }
}