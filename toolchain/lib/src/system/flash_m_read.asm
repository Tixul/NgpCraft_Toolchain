; flash_m_read.asm - FLASH_M_READ : capacité de la puce flash d'une cartouche.
; Bibliothèque NgpCraft, écrite de zéro d'après SysLib.txt (SNK) et la séquence
; d'identification standard des puces flash AMD/JEDEC (autoselect).
;
; Entrée : RA3 = puce (0 : 0x200000, 1 : 0x800000).
; Sortie : RA3 = 0x04 (4 Mbit), 0x08 (8 Mbit), 0x10 (16 Mbit), 0x00 (pas une flash).
; Routine de MISE AU POINT selon SNK : à ne pas appeler dans un jeu fini.
; Pendant l'identification, la puce ne répond plus comme mémoire : la séquence est
; exécutée depuis une copie sur la PILE, interruptions masquées.
; Registres de la banque courante rendus intacts.

        $MAXIMUM
        module  flash_m_read
        public  FLASH_M_READ

TAILLE  equ     0x20                    ; >= taille de _fmr_code (0x1F)

f_code  section code large align=2,2

; --- copié sur la pile puis exécuté : XIX = base de la puce ; sortie B = fabricant,
;     C = composant. Uniquement des sauts relatifs.
_fmr_code:
        ld      A,0xAA
        ld      (XIX+0x5555),A
        ld      A,0x55
        ld      (XIX+0x2AAA),A
        ld      A,0x90
        ld      (XIX+0x5555),A
        ld      B,(XIX)
        ld      C,(XIX+1)
        ld      A,0xF0
        ld      (XIX),A
        ret

FLASH_M_READ:
        push    XWA
        push    XBC
        push    XDE
        push    XHL
        push    XIX
        push    XIY
        ld      XIX,0x200000
        ld      A,RA3
        cp      A,0
        j       z,_fmr_base
        ld      XIX,0x800000
_fmr_base:
        lda     XSP,XSP-TAILLE
        ld      XDE,XSP
        lda     XHL,_fmr_code
        ld      BC,TAILLE
        ldir    (XDE+),(XHL+)
        ld      XIY,XSP
        push    SR
        di
        call    XIY
        pop     SR
        lda     XSP,XSP+TAILLE
        ld      A,0
        cp      B,0x98                  ; Toshiba
        j       z,_fmr_fab
        cp      B,0xEC                  ; Samsung
        j       z,_fmr_fab
        cp      B,0xB0                  ; Sharp
        j       nz,_fmr_fin
_fmr_fab:
        ld      A,0x04
        cp      C,0xAB
        j       z,_fmr_fin
        ld      A,0x08
        cp      C,0x2C
        j       z,_fmr_fin
        ld      A,0x10
        cp      C,0x2F
        j       z,_fmr_fin
        ld      A,0
_fmr_fin:
        ld      RA3,A
        pop     XIY
        pop     XIX
        pop     XHL
        pop     XDE
        pop     XBC
        pop     XWA
        ret

        end