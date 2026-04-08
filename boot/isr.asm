global isr33
extern keyboard_handler

; Klavyeden gelen sinyal (IRQ1) 33. zile bağlıdır
isr33:
    pusha       ; İşlemcinin mevcut durumunu kaydet (işi yarım kalmasın)
    call keyboard_handler ; C kodumuzdaki çevirmen fonksiyonu çağır
    popa        ; İşlemcinin eski durumunu geri yükle
    iretd       ; İşleme kaldığın yerden devam et