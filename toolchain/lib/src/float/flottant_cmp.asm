; flottant_cmp.asm - comparaisons des flottants, sur les bits bruts en signe-grandeur
; (-0 < +0, comme le kit d'origine). Bibliothèque NgpCraft, écrite de zéro.
; ._fcmp_T : XWA = a, XBC = b, DE = code ; ._fcmp_zT : XWA = a, BC = code (b = +0).
; Codes du compilateur : 0 <=, 1 <, 2 >=, 3 >, 4 ==, 5 != ; résultat 0 / 1 dans HL.
; Signes différents : le négatif est le plus petit. Tous deux négatifs : on compare b à
; a (l'ordre des grandeurs s'inverse).

        $MAXIMUM
        module  flottant_cmp
        public  ._fcmp_f, ._fcmp_d, ._fcmp_x, ._fcmp_zf, ._fcmp_zd, ._fcmp_zx

f_code  section code large align=2,2

._fcmp_zf:                              ; a comparé à +0
        ld      DE,BC
        ld      XHL,(XWA)
        or      XHL,XHL
        j       z,_fc_eq
        j       mi,_fc_lt
        j       _fc_gt
._fcmp_f:
        ld      XHL,(XWA)
        ld      XWA,(XBC)
_fc_f:
        ld      XBC,XHL
        xor     XBC,XWA
        j       mi,_fc_sd32
        or      XHL,XHL
        j       mi,_fc_fneg
        cp      XHL,XWA
        j       z,_fc_eq
        j       lt,_fc_lt
        j       _fc_gt
_fc_fneg:
        cp      XWA,XHL
        j       z,_fc_eq
        j       lt,_fc_lt
        j       _fc_gt
_fc_sd32:
        or      XHL,XHL
        j       mi,_fc_lt
        j       _fc_gt

._fcmp_zd:                              ; a comparé à +0
        ld      DE,BC
        ld      XHL,(XWA+0x4)
        or      XHL,XHL
        j       mi,_fc_lt
        j       nz,_fc_gt
        ld      XHL,(XWA)
        or      XHL,XHL
        j       z,_fc_eq
        j       _fc_gt
._fcmp_d:
        ld      XHL,(XWA+0x4)
        or      XHL,XHL
        j       mi,_fc_dneg
        bit     7,(XBC+0x7)
        j       nz,_fc_gt               ; a >= +0, b < 0
        cp      XHL,(XBC+0x4)
        j       nz,_fc_ru
        ld      XHL,(XWA)
        cp      XHL,(XBC)
        j       _fc_ru
_fc_dneg:
        bit     7,(XBC+0x7)
        j       z,_fc_lt                ; a < 0, b >= +0
        ld      XHL,(XBC+0x4)           ; tous deux négatifs : b comparé à a
        cp      XHL,(XWA+0x4)
        j       nz,_fc_ru
        ld      XHL,(XBC)
        cp      XHL,(XWA)
_fc_ru:
        j       z,_fc_eq
        j       ult,_fc_lt
        j       _fc_gt

._fcmp_zx:                              ; a comparé à +0
        ld      DE,BC
        ld      HL,(XWA+0x8)
        or      HL,HL
        j       mi,_fc_lt
        j       nz,_fc_gt
        ld      XHL,(XWA+0x4)
        or      XHL,(XWA)
        j       z,_fc_eq
        j       _fc_gt
._fcmp_x:
        push    DE
        push    XIX
        ld      XIX,XWA
        ld      HL,(XIX+0x8)
        ld      WA,(XBC+0x8)
        ld      DE,HL
        xor     DE,WA
        j       mi,_fc_xsd
        or      HL,HL
        j       mi,_fc_xneg
        cp      HL,WA
        j       nz,_fc_ress
        ld      XHL,(XIX+0x4)
        ld      XWA,(XBC+0x4)
        cp      XHL,XWA
        j       nz,_fc_resu
        ld      XHL,(XIX)
        ld      XWA,(XBC)
        cp      XHL,XWA
        j       _fc_resu
_fc_xneg:
        cp      WA,HL
        j       nz,_fc_ress
        ld      XHL,(XIX+0x4)
        ld      XWA,(XBC+0x4)
        cp      XWA,XHL
        j       nz,_fc_resu
        ld      XHL,(XIX)
        ld      XWA,(XBC)
        cp      XWA,XHL
        j       _fc_resu
_fc_xsd:
        or      HL,HL
        pop     XIX
        pop     DE
        j       mi,_fc_lt
        j       _fc_gt

_fc_ress:
        pop     XIX
        pop     DE
_fc_res_s:
        j       z,_fc_eq
        j       lt,_fc_lt
        j       _fc_gt
_fc_resu:
        pop     XIX
        pop     DE
        j       z,_fc_eq
        j       ult,_fc_lt
_fc_gt:                                 ; vrai pour 2 (>=), 3 (>), 5 (!=)
        ld      HL,0
        cp      E,2
        ret     ult
        cp      E,4
        ret     z
        inc     1,HL
        ret
_fc_lt:                                 ; vrai pour 0 (<=), 1 (<), 5 (!=)
        ld      HL,1
        cp      E,2
        ret     ult
        cp      E,5
        ret     z
        dec     1,HL
        ret
_fc_eq:                                 ; vrai pour 0 (<=), 2 (>=), 4 (==) : code pair
        ld      HL,0
        bit     0,E
        ret     nz
        inc     1,HL
        ret

        end
