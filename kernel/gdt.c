#include "../include/gdt.h"

// GDT'deki tek bir kuralın yapısı (İşlemci bu karışık yapıyı ister)
struct gdt_entry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_middle;
    uint8_t  access;
    uint8_t  granularity;
    uint8_t  base_high;
} __attribute__((packed));

// İşlemciye GDT'nin nerede olduğunu söyleyeceğimiz işaretçi
struct gdt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

struct gdt_entry gdt[3]; // 3 adet kuralımız var
struct gdt_ptr gp;

// Assembly dosyasında yazacağımız, kuralları işlemciye zorla okutan fonksiyon
extern void gdt_flush(uint32_t);

// Kural ekleme fonksiyonu
void gdt_set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt[num].base_low = (base & 0xFFFF);
    gdt[num].base_middle = (base >> 16) & 0xFF;
    gdt[num].base_high = (base >> 24) & 0xFF;
    gdt[num].limit_low = (limit & 0xFFFF);
    gdt[num].granularity = ((limit >> 16) & 0x0F);
    gdt[num].granularity |= (gran & 0xF0);
    gdt[num].access = access;
}

void init_gdt(void) {
    gp.limit = (sizeof(struct gdt_entry) * 3) - 1;
    gp.base = (uint32_t)&gdt;

    // 1. İşlemcinin istediği boş (null) kural
    gdt_set_gate(0, 0, 0, 0, 0);                
    // 2. Çekirdek Kod (Code Segment) - Tüm hafızaya erişim izni
    gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF); 
    // 3. Çekirdek Veri (Data Segment) - Tüm hafızaya erişim izni
    gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF); 

    // Kuralları işlemciye yükle
    gdt_flush((uint32_t)&gp);
}