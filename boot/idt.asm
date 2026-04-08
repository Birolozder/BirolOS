global idt_load

idt_load:
    mov eax, [esp+4]  ; C kodundan gelen IDT adresini al
    lidt [eax]        ; İşlemciye yeni acil durum panosunu yükle (Load IDT)
    ret