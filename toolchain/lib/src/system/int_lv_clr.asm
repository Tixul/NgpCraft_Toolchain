; int_lv_clr.asm - INT_LV_CLR : remet les niveaux d'interruption par défaut
; (Z80 = 5 et V-blank = 4, requêtes gardées ; timers 0..3 et micro-DMA 0..3 = 0,
; requêtes effacées ; l'alarme RTC n'est pas touchée). Registres de niveau ET
; copie RAM du programme système. Bibliothèque NgpCraft, écrite de zéro d'après
; SysLib.txt (SNK) et le comportement observé. Registres rendus intacts.

        $MAXIMUM
        module  int_lv_clr
        public  INT_LV_CLR

f_code  section code large align=2,2

INT_LV_CLR:
        push    XWA
        ld      A,0xDC
        ld      (0x71),A
        ld      A,0
        ld      (0x73),A
        ld      (0x74),A
        ld      (0x79),A
        ld      (0x7A),A
        ld      A,0xDC
        ld      (0x6C25),A
        ld      A,0
        ld      (0x6C27),A
        ld      (0x6C28),A
        ld      (0x6C2A),A
        ld      (0x6C2B),A
        pop     XWA
        ret

        end