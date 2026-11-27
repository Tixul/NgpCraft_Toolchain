; clr_flash_ram.asm - CLR_FLASH_RAM : efface un bloc de la flash d'une cartouche.
; Bibliothèque NgpCraft, écrite de zéro d'après SysLib.txt / SysCall.txt /
; FlashMem.txt (SNK) et la séquence d'effacement de secteur standard des puces
; flash AMD/JEDEC.
;
; Entrée : RA3 = puce (0 : 0x200000, 1 : 0x800000), RB3 = numéro de bloc.
; Sortie : RA3 = 0 (SYS_SUCCESS), 0xFF si échec (bloc hors puce, puce absente,
;          effacement en dépassement de temps).
; Contrairement à VECT_FLASHERS, efface AUSSI les blocs 32..34 d'une 16 Mbit.
; Carte des blocs (FlashMem.txt) : puce de n x 64 Ko (n = 8/16/32) ; blocs 0..n-2
; de 64 Ko ; puis n-1 = 32 Ko, n = 8 Ko, n+1 = 8 Ko, n+2 = 16 Ko (fin de puce).
; La taille vient du type de carte relevé par le programme système (0x6C58 + puce :
; 1 = 4 Mbit, 2 = 8 Mbit, 3 = 16 Mbit).
; Pendant l'effacement la puce ne répond plus comme mémoire : la séquence est
; exécutée depuis une copie sur la PILE, interruptions masquées ; le chien de garde
; est rafraîchi à chaque tour d'attente (jamais arrêté).
; Registres de la banque courante rendus intacts.

        $MAXIMUM
        module  clr_flash_ram
        public  CLR_FLASH_RAM

TAILLE  equ     0x50                    ; >= taille de _clr_code (0x49)

f_code  section code large align=2,2

; --- copié sur la pile puis exécuté : XIX = base de la puce, XDE = adresse du bloc.
;     Sortie A = 0 (effacé) ou 0xFF. Uniquement des sauts relatifs.
_clr_code:
        ld      A,0xAA
        ld      (XIX+0x5555),A
        ld      A,0x55
        ld      (XIX+0x2AAA),A
        ld      A,0x80
        ld      (XIX+0x5555),A
        ld      A,0xAA
        ld      (XIX+0x5555),A
        ld      A,0x55
        ld      (XIX+0x2AAA),A
        ld      A,0x30
        ld      (XDE),A
_clr_attente:
        ld      A,0x4E
        ld      (0x6F),A
        ld      A,(XDE)
        cp      A,0xFF
        jr      z,_clr_efface
        bit     5,A                     ; DQ5 : temps dépassé
        jr      z,_clr_attente
        ld      A,(XDE)
        cp      A,0xFF
        jr      z,_clr_efface
        ld      A,0xF0
        ld      (XIX),A                 ; retour en lecture
        ld      A,0xFF
        ret
_clr_efface:
        ld      A,0
        ret

CLR_FLASH_RAM:
        push    XWA
        push    XBC
        push    XDE
        push    XHL
        push    XIX
        push    XIY
        ld      A,RA3
        ld      C,RB3
        ld      XIX,0x200000
        cp      A,0
        j       z,_clr_base
        ld      XIX,0x800000
_clr_base:
        ld      XHL,0x6C58
        add     L,A
        ld      B,(XHL)                 ; type de carte
        ld      E,8
        cp      B,1
        j       z,_clr_n
        ld      E,16
        cp      B,2
        j       z,_clr_n
        ld      E,32
        cp      B,3
        j       nz,_clr_erreur
_clr_n:                                 ; E = n (blocs de 64 Ko de la puce)
        ld      A,E
        dec     1,A                     ; n - 1
        cp      C,A
        j       uge,_clr_fin_puce
        ld      E,C                     ; bloc de 64 Ko : décalage = bloc << 16
        ld      D,0
        extz    XDE
        ex      DE,QDE
        j       _clr_adresse
_clr_fin_puce:
        ld      B,C
        sub     B,A                     ; 0..3 au-delà de n - 1
        cp      B,3
        j       ugt,_clr_erreur
        ld      D,0
        extz    XDE
        ex      DE,QDE                  ; XDE = n << 16 = taille de la puce
        ld      HL,0x1000
        cp      B,0
        j       z,_clr_moins
        ld      HL,0x0800
        cp      B,1
        j       z,_clr_moins
        ld      HL,0x0600
        cp      B,2
        j       z,_clr_moins
        ld      HL,0x0400
_clr_moins:                             ; XDE -= HL * 16
        extz    XHL
        sll     4,XHL
        sub     XDE,XHL
_clr_adresse:
        add     XDE,XIX                 ; adresse absolue du bloc
        lda     XSP,XSP-TAILLE
        push    XDE
        lda     XDE,XSP+4
        lda     XHL,_clr_code
        ld      BC,TAILLE
        ldir    (XDE+),(XHL+)
        pop     XDE
        ld      XIY,XSP
        push    SR
        di
        call    XIY
        pop     SR
        lda     XSP,XSP+TAILLE
        j       _clr_rendre
_clr_erreur:
        ld      A,0xFF
_clr_rendre:
        ld      RA3,A
        pop     XIY
        pop     XIX
        pop     XHL
        pop     XDE
        pop     XBC
        pop     XWA
        ret

        end