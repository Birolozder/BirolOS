#include "../include/vga.h"
#include "../include/gdt.h"
#include "../include/io.h"

extern void mm_init();
extern void fs_init();
extern void scheduler_init();

const char test_harita[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b', 
  '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, 
  '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' '
};

void kernel_main(void) {
    vga_init();
    init_gdt();
    
    // Raporundaki modülleri sırayla başlatıyoruz
    mm_init(); 
    scheduler_init();
    fs_init();
    
    vga_print("\n\nBirolOS v1.0 - Sistem Basariyla Yuklendi!\n");
    vga_print("Yazi Yazmaya Baslayabilirsiniz: ");

    while(1) {
        if (inb(0x64) & 1) { 
            uint8_t keycode = inb(0x60);
            if(keycode < 128) {
                char str[2];
                str[0] = test_harita[keycode];
                str[1] = '\0';
                
                if(str[0] != 0) {
                    vga_print(str);
                }
            }
        }
    }
}