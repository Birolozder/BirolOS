global gdt_flush

gdt_flush:
    mov eax, [esp+4]  ; C kodundan gelen GDT adresini al
    lgdt [eax]        ; İşlemciye yeni haritayı yükle (Load GDT)

    ; Veri bölümlerini (Data Segment) 2. kurala (0x10) göre ayarla
    mov ax, 0x10      
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; Kod bölümünü (Code Segment) 1. kurala (0x08) göre ayarlamak için uzak sıçrama yap
    jmp 0x08:.flush   
.flush:
    ret