; strspn.asm - size_t strspn(const char *s, const char *ens).
; Bibliothèque C NgpCraft, écrite de zéro. Premier caractère : ensemble parcouru une fois ;
; dès le deuxième, longueur de l'ensemble puis recherche par cpir (6 cycles par élément).
; XIX / XIY : libres (convention C du kit, seul XIZ est gardé).

        $MAXIMUM
        module  strspn_asm
        public  _strspn

f_code  section code large align=2,2

_strspn:
        ld      XDE,(XSP+0x4)
        ld      A,(XDE)
        ld      HL,0
        or      A,A
        ret     z                       ; chaîne vide
        ld      XIX,(XSP+0x8)
        ld      XHL,XIX
_ssp_p:
        ld      C,(XHL+)
        cp      C,0
        j       z,_ssp_pabs
        cp      A,C
        j       nz,_ssp_p
        inc     1,XDE                   ; le premier en fait partie
        ld      A,(XDE)
        or      A,A
        j       z,_ssp_un
        ld      XHL,XIX                 ; le deuxième aussi par la boucle simple
_ssp_p2:
        ld      C,(XHL+)
        cp      C,0
        j       z,_ssp_un
        cp      A,C
        j       nz,_ssp_p2
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       z,_ssp_deux
        ld      XHL,XIX                 ; longueur de l'ensemble (une fois)
        ld      A,0
        ld      BC,0xFFFF
        cpir    A,(XHL+)
        ld      XBC,XHL
        sub     XBC,XIX
        dec     1,BC
        ld      IY,BC
        ld      A,(XDE)                 ; (A écrasé par la mesure)
_ssp_l:
        ld      XHL,XIX
        ld      BC,IY
        cpir    A,(XHL+)
        j       nz,_ssp_fin
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       nz,_ssp_l
_ssp_fin:
        ld      XHL,XDE
        sub     XHL,(XSP+0x4)
        ret
_ssp_pabs:
        ld      HL,0
        ret
_ssp_un:
        ld      HL,1
        ret
_ssp_deux:
        ld      HL,2
        ret

        end
