; wave_out.asm - WAVE_OUT : sortie d'un son échantillonné 8 kHz, 8 bits, mono.
; Bibliothèque NgpCraft, écrite de zéro d'après MANSysLib.txt (SNK) et le
; comportement observé.
;
; Entrée : RA3 = timer 8 bits utilisé (0..3), XHL3 = adresse des données : la
;          longueur (32 bits, petit-boutiste) suivie des échantillons non signés,
;          c'est-à-dire un fichier WAV 8 kHz / 8 bits / mono dont on a retiré tout
;          ce qui précède la longueur du bloc « data ».
; Rend la main tout de suite ; la lecture se fait sous interruption du timer
; (niveau 5, 8 kHz : horloge φT1, diviseur 6 ; processeur à 6,144 MHz). Chaque
; interruption envoie un échantillon aux deux convertisseurs (0xA2, 0xA3). Fin :
; le timer est arrêté (bit de TRUN à 0) et 0xB8 = 0x55. Pendant la lecture
; 0xB8 = 0xAA (générateur de son coupé, SNK : prévenir le pilote son avant/après).
; Registres de la banque courante rendus intacts.

        $MAXIMUM
        module  wave_out
        public  WAVE_OUT

f_area  section data large align=2,2
_wo_ptr:
        dsb     4
_wo_len:
        dsb     4
_wo_bit:
        dsb     1

f_const section romdata large align=2,2
; par timer : bit de TRUN, TREG, registre de mode, masque, horloge,
;             registre de niveau, copie RAM (0x6Cxx), quartet (0 bas / 4 haut)
_wo_tab:
        db      0x01,0x22,0x24,0xFC,0x01,0x73,0x27,0
        db      0x02,0x23,0x24,0xF3,0x04,0x73,0x27,4
        db      0x04,0x26,0x28,0xFC,0x01,0x74,0x28,0
        db      0x08,0x27,0x28,0xF3,0x04,0x74,0x28,4

f_code  section code large align=2,2

; --- interruption du timer : un échantillon par appel
_wo_isr:
        push    XWA
        push    XHL
        ld      XWA,(_wo_len)
        cp      XWA,0
        j       z,_wo_stop
        dec     1,XWA
        ld      (_wo_len),XWA
        ld      XHL,(_wo_ptr)
        ld      A,(XHL)
        ld      (0xA2),A
        ld      (0xA3),A
        inc     1,XHL
        ld      (_wo_ptr),XHL
        pop     XHL
        pop     XWA
        reti
_wo_stop:
        ld      A,(_wo_bit)
        cpl     A
        and     A,(0x20)
        ld      (0x20),A
        ld      A,0x55
        ld      (0xB8),A
        pop     XHL
        pop     XWA
        reti

WAVE_OUT:
        push    XWA
        push    XBC
        push    XDE
        push    XHL
        push    XIX
        ld      A,RA3
        and     A,3
        sll     3,A
        lda     XIX,_wo_tab
        ld      E,A
        ld      D,0
        extz    XDE
        add     XIX,XDE
        ld      B,(XIX)
        ld      (_wo_bit),B
        ld      A,B
        cpl     A
        and     A,(0x20)
        ld      (0x20),A                ; timer arrêté
        ld      E,(XIX+2)               ; XDE = registre de mode
        ld      A,(XDE)
        and     A,(XIX+3)
        ld      (XDE),A
        or      A,(XIX+4)
        ld      (XDE),A
        ld      E,(XIX+1)               ; TREG
        ld      A,6
        ld      (XDE),A
        ld      A,0xAA
        ld      (0xB8),A
        ld      XHL,0x6C00
        ld      L,(XIX+6)
        ld      A,(XHL)
        ld      C,(XIX+7)
        cp      C,0
        j       nz,_wo_haut
        and     A,0xF0
        or      A,0x05
        j       _wo_niveau
_wo_haut:
        and     A,0x0F
        or      A,0x50
_wo_niveau:
        ld      E,(XIX+5)
        ld      (XDE),A                 ; niveau 5, requête effacée
        ld      (XHL),A                 ; et copie du programme système
        ld      A,0x80
        ld      (0xA2),A
        ld      (0xA3),A
        ld      XHL,XHL3
        ld      XBC,(XHL)
        ld      (_wo_len),XBC
        inc     4,XHL
        ld      (_wo_ptr),XHL
        ld      A,RA3
        and     A,3
        sll     2,A
        ld      XHL,0x6FD4
        add     L,A
        lda     XBC,_wo_isr
        ld      (XHL),XBC               ; vecteur utilisateur du timer
        ld      A,(_wo_bit)
        or      A,(0x20)
        ld      (0x20),A                ; c'est parti
        pop     XIX
        pop     XHL
        pop     XDE
        pop     XBC
        pop     XWA
        ret

        end