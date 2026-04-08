CC = gcc
CFLAGS = -m32 -std=gnu99 -ffreestanding -O2 -Wall -Wextra
AS = nasm
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T linker.ld -nostdlib

OBJS = boot/boot.o boot/gdt.o boot/idt.o boot/isr.o drivers/vga.o drivers/keyboard.o \
       kernel/gdt.o kernel/idt.o kernel/kernel.o \
       mm/paging.o fs/fat.o proc/scheduler.o

BirolOS.bin: $(OBJS)
	ld $(LDFLAGS) -o $@ $(OBJS)

boot/%.o: boot/%.asm
	$(AS) $(ASFLAGS) $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: BirolOS.bin
	qemu-system-i386 -kernel BirolOS.bin

clean:
	rm -f $(OBJS) BirolOS.bin