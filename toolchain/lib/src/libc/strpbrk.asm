; strpbrk.asm - char *strpbrk(const char *s, const char *ens).
; Bibliothèque C NgpCraft, écrite de zéro. Premier caractère : ensemble parcouru une fois ;
; dès le deuxième, longueur de l'ensemble puis recherche par cpir (6 cycles par élément).
; XIX / XIY : libres (convention C du kit, seul XIZ est gardé).

        $MAXIMUM
        module  strpbrk_asm
        public  _strpbrk

f_code  section code large align=2,2

_strpbrk:
        ld      XDE,(XSP+0x4)
        ld      A,(XDE)
        or      A,A
        j       z,_spb_null             ; chaîne vide
        ld      XIX,(XSP+0x8)
        ld      XHL,XIX
_spb_p:
        ld      C,(XHL+)
        cp      C,0
        j       z,_spb_pabs
        cp      A,C
        j       nz,_spb_p
        ld      XHL,XDE                 ; le premier est dans l'ensemble
        ret
_spb_pabs:
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       z,_spb_null
        ld      XHL,XIX                 ; longueur de l'ensemble (une fois)
        ld      A,0
        ld      BC,0xFFFF
        cpir    A,(XHL+)
        ld      XBC,XHL
        sub     XBC,XIX
        dec     1,BC
        ld      IY,BC
        cp      BC,0
        j       z,_spb_null             ; ensemble vide
_spb_l:
        ld      A,(XDE)
        or      A,A
        j       z,_spb_null
        ld      XHL,XIX
        ld      BC,IY
        cpir    A,(XHL+)
        j       z,_spb_oui
        inc     1,XDE
        j       _spb_l
_spb_oui:
        ld      XHL,XDE
        ret
_spb_null:
        ld      XHL,0
        ret

        end
