; strcspn.asm - size_t strcspn(const char *s, const char *ens).
; Bibliothèque C NgpCraft, écrite de zéro. Premier caractère : ensemble parcouru une fois ;
; dès le deuxième, longueur de l'ensemble puis recherche par cpir (6 cycles par élément).
; XIX / XIY : libres (convention C du kit, seul XIZ est gardé).

        $MAXIMUM
        module  strcspn_asm
        public  _strcspn

f_code  section code large align=2,2

_strcspn:
        ld      XDE,(XSP+0x4)
        ld      A,(XDE)
        ld      HL,0
        or      A,A
        ret     z                       ; chaîne vide
        ld      XIX,(XSP+0x8)
        ld      XHL,XIX
_scs_p:
        ld      C,(XHL+)
        cp      C,0
        j       z,_scs_pabs
        cp      A,C
        j       nz,_scs_p
        ld      HL,0                    ; le premier est dans l'ensemble
        ret
_scs_pabs:
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       z,_scs_fin
        ld      XHL,XIX                 ; longueur de l'ensemble (une fois)
        ld      A,0
        ld      BC,0xFFFF
        cpir    A,(XHL+)
        ld      XBC,XHL
        sub     XBC,XIX
        dec     1,BC
        ld      IY,BC
        cp      BC,0
        j       z,_scs_vide             ; ensemble vide : toute la chaîne
_scs_l:
        ld      A,(XDE)
        or      A,A
        j       z,_scs_fin
        ld      XHL,XIX
        ld      BC,IY
        cpir    A,(XHL+)
        j       z,_scs_fin
        inc     1,XDE
        j       _scs_l
_scs_vide:
        ld      XHL,XDE
        ld      A,0
        ld      BC,0xFFFF
        cpir    A,(XHL+)
        dec     1,XHL
        ld      XDE,XHL
_scs_fin:
        ld      XHL,XDE
        sub     XHL,(XSP+0x4)
        ret

        end
