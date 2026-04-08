; GRUB'ın bizi tanıması için gereken "Sihirli" Multiboot şifreleri
MBALIGN  equ  1 << 0
MEMINFO  equ  1 << 1
FLAGS    equ  MBALIGN | MEMINFO
MAGIC    equ  0x1BADB002
CHECKSUM equ -(MAGIC + FLAGS)

; Multiboot başlığını dosyanın en başına koyuyoruz
section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM

; C kodumuzun çalışabilmesi için geçici bir "çalışma masası" (Stack) ayırıyoruz
section .bss
align 16
stack_bottom:
resb 16384 ; 16 KB'lık alan
stack_top:

; Asıl programın başladığı yer
section .text
global _start
extern kernel_main ; Birazdan C dosyasında yazacağımız asıl beyin

_start:
    ; Çalışma masasını (stack) işlemciye tanıtıyoruz
    mov esp, stack_top
    
    ; C ile yazacağımız asıl işletim sistemi koduna zıpla!
    call kernel_main

    ; Eğer C kodundan geri dönülürse sistemi dondur (güvenlik için)
    cli
.hang:
    hlt
    jmp .hang