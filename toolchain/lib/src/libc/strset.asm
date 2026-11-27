; strset.asm - char *strset(char *s, int c).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strset_asm
        public  _strset

f_code  section code large align=2,2

_strset:                                ; 4 octets un à un, puis longueur par cpir et remplissage par mots
        ld      XHL,(XSP+0x4)
        ld      A,(XHL)
        or      A,A
        ret     z                       ; chaîne vide
        ld      C,(XSP+0x8)
        ld      (XHL+),C
        ld      A,(XHL)
        or      A,A
        j       z,_sst_court
        ld      (XHL+),C
        ld      A,(XHL)
        or      A,A
        j       z,_sst_court
        ld      (XHL+),C
        ld      A,(XHL)
        or      A,A
        j       z,_sst_court
        ld      (XHL+),C
        ld      A,(XHL)
        or      A,A
        j       z,_sst_court
        ld      (XHL+),C
        ld      XIX,XHL                 ; reste de la chaîne
        ld      BC,0xFFFF
        ld      A,0
        cpir    A,(XHL+)
        dec     1,XHL
        ld      XBC,XHL
        sub     XBC,XIX                 ; longueur du reste
        j       z,_sst_court
        ; XIX = début, BC = nombre d'octets (>= 1) : remplissage par c (comme memset)
        ld      XDE,XIX
        ld      A,(XSP+0x8)
        ld      W,A
        srl     1,BC
        j       nc,_sst_mots
        ld      (XDE+),A
        j       z,_sst_fin
_sst_mots:
        ld      (XDE),WA
        dec     1,BC
        cp      BC,0
        j       z,_sst_fin
        ld      XHL,XDE
        inc     2,XDE
        ldirw   (XDE+),(XHL+)
_sst_fin:
_sst_court:
        ld      XHL,(XSP+0x4)
        ret

        end
