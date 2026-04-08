#include "../include/idt.h"

// Tek bir zilin (kesmenin) yapısı
struct idt_entry {
    uint16_t base_low;
    uint16_t sel;
    uint8_t  always0;
    uint8_t  flags;
    uint16_t base_high;
} __attribute__((packed));

// İşlemciye zil panosunun nerede olduğunu söyleyeceğimiz işaretçi
struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

// 256 adet zilimiz var
struct idt_entry idt[256];
struct idt_ptr idtp;

// Assembly dosyasında yazacağımız, zilleri işlemciye bağlayan fonksiyon
extern void idt_load(uint32_t);

// Yeni bir zil tanımlama fonksiyonu
void idt_set_gate(unsigned char num, uint32_t base, uint16_t sel, uint8_t flags) {
    idt[num].base_low = (base & 0xFFFF);
    idt[num].base_high = (base >> 16) & 0xFFFF;
    idt[num].sel = sel;
    idt[num].always0 = 0;
    // flags: Bu zili kimler çalabilir? (Genelde 0x8E = Sadece müdür çalabilir)
    idt[num].flags = flags;
}

void init_idt(void) {
    // Panonun boyutu ve hafızadaki yeri
    idtp.limit = (sizeof(struct idt_entry) * 256) - 1;
    idtp.base = (uint32_t)&idt;

    // Şimdilik 256 zilin de içini temizliyoruz (Henüz görev atamadık)
    for(int i = 0; i < 256; i++) {
        idt_set_gate(i, 0, 0, 0);
    }

    // Panoyu işlemciye yükle!
    idt_load((uint32_t)&idtp);
}