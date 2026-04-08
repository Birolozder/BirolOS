#ifndef GDT_H
#define GDT_H

#include <stdint.h> // Standart sayı tipleri için (uint32_t vb.)

// Güvenlik kurallarını başlatacak fonksiyonumuz
void init_gdt(void);

#endif