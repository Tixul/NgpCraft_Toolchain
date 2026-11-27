; atol.asm - long atol(const char *s) ; décimal, sans contrôle de dépassement (valeur modulo
; 2^32, errno intact) comme le kit d'origine.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  atol_asm
        public  _atol

f_code  section code large align=2,2

_atol:
        ld      XDE,(XSP+0x4)
        ld      XHL,0
        ld      W,0
_atl_blanc:
        ld      A,(XDE)
        cp      A,0x20
        j       z,_atl_saute
        ld      C,A
        sub     C,9
        cp      C,5
        j       uge,_atl_signe
_atl_saute:
        inc     1,XDE
        j       _atl_blanc
_atl_signe:
        cp      A,0x2D
        j       nz,_atl_plus
        ld      W,1
        inc     1,XDE
        j       _atl_chiffre
_atl_plus:
        cp      A,0x2B
        j       nz,_atl_chiffre
        inc     1,XDE
_atl_chiffre:
        ld      A,(XDE+)
        sub     A,0x30
        cp      A,10
        j       uge,_atl_fin
        sll     1,XHL                   ; x2
        ld      XBC,XHL
        sll     2,XHL                   ; x8
        add     XHL,XBC                 ; x10
        ld      C,A
        ld      B,0
        extz    XBC
        add     XHL,XBC
        j       _atl_chiffre
_atl_fin:
        cp      W,0
        ret     z
        ld      XBC,XHL
        ld      XHL,0
        sub     XHL,XBC
        ret

        end
