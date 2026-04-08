#include "../include/keyboard.h"
#include "../include/io.h"
#include "../include/vga.h"

extern void idt_set_gate(unsigned char num, uint32_t base, uint16_t sel, uint8_t flags);
extern void isr33(void); // Assembly'deki kancamız

// PIC (Interrupt Controller) ayarı: Donanım zillerini 32. numaradan başlatır
void remap_pic(void) {
    outb(0x20, 0x11); outb(0xA0, 0x11);
    outb(0x21, 0x20); outb(0xA1, 0x28); 
    outb(0x21, 0x04); outb(0xA1, 0x02);
    outb(0x21, 0x01); outb(0xA1, 0x01);
    outb(0x21, 0x0);  outb(0xA1, 0x0); 
}

void init_keyboard(void) {
    remap_pic(); // EKSİK OLAN SATIR BURASI! (Zil kablolarını bağla)
    
    // 33 Numaralı zili (Klavye) kancamıza bağla
    idt_set_gate(33, (uint32_t)isr33, 0x08, 0x8E);
    
    // İşlemciye "artık dışarıdan gelen zilleri dinlemeye başla" emrini ver
    asm volatile("sti");
}

// Basit QWERTY harf haritamız
const char kbd_TR[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b', 
  '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, 
  '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' '
};

void keyboard_handler(void) {
    // 0x64 kapısına bak, okunacak tuş var mı?
    if (inb(0x64) & 1) {
        // 0x60 kapısından tuşun kodunu al
        uint8_t keycode = inb(0x60);
        
        // Sadece tuşa "basılma" anlarını al (bırakılma kodları 128'den büyüktür)
        if(keycode < 128) {
            char str[2] = {kbd_TR[keycode], '\0'};
            vga_print(str); // Ekrana yazdır!
        }
    }
    // Donanıma "işimi bitirdim, sıradaki zili çalabilirsin" mesajı yolla
    outb(0x20, 0x20);
}