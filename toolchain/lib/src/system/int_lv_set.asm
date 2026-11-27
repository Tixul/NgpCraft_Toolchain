; int_lv_set.asm - INT_LV_SET : niveau d'une interruption ouverte à l'utilisateur.
; Bibliothèque NgpCraft, écrite de zéro d'après SysLib.txt / SysCall.txt (SNK) et le
; comportement observé.
;
; Entrée : RB3 = niveau (0..5), OU 0x80 (_INT_CLR_BIT) pour effacer une requête en
;               attente ; RC3 = numéro d'interruption (0..9, voir VECT_INTLVSET).
; Comme VECT_INTLVSET, le niveau est écrit dans le quartet de l'interruption, dans
; son registre de niveau (0x70..0x7A) ET dans la copie que le programme système en
; garde en RAM (0x6C24..0x6C2B) ; l'autre quartet du registre vient de la copie.
; Quartet = niveau (3 bits) + bit 3 « garder la requête » (1), sauf avec 0x80 (0).
; Interruption impaire = quartet haut. Tous les registres sont rendus intacts.

        $MAXIMUM
        module  int_lv_set
        public  INT_LV_SET

f_const section romdata large align=2,2

_ilv_registre:
        db      0x00,0x01,0x03,0x03,0x04,0x04,0x09,0x09,0x0A,0x0A
_ilv_copie:
        db      0x00,0x01,0x03,0x03,0x04,0x04,0x06,0x06,0x07,0x07

f_code  section code large align=2,2

INT_LV_SET:
        push    XWA
        push    XBC
        push    XDE
        push    XHL
        ld      C,RC3
        cp      C,9
        j       ugt,fin
        ld      B,RB3
        ld      A,B
        and     A,7
        bit     7,B
        j       nz,quartet
        or      A,8
quartet:
        lda     XHL,_ilv_registre
        ld      E,(XHL+C)               ; registre de niveau : 0x70 + E
        lda     XHL,_ilv_copie
        ld      D,(XHL+C)               ; copie : 0x6C24 + D
        ld      XHL,0x6C24
        add     L,D
        ld      B,(XHL)
        bit     0,C
        j       nz,haut
        and     B,0xF0
        j       poser
haut:
        and     B,0x0F
        rlc     4,A
poser:
        or      B,A
        ld      D,0
        ld      XWA,0x70
        add     A,E
        ld      (XWA),B
        ld      (XHL),B
fin:
        pop     XHL
        pop     XDE
        pop     XBC
        pop     XWA
        ret

        end