#include "../include/vga.h"

// Raporundaki PCB (Process Control Block) yapısı [cite: 34, 35]
typedef struct {
    int pid;
    int priority;
    char* state;
} pcb_t;

void scheduler_init() {
    vga_print("\n[PROC] Oncelik Tabanli Round Robin Zamanlayici Hazir.");
     
}