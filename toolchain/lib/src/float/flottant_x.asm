; flottant_x.asm - conversions rapides vers long double (depuis float, double, long,
; unsigned long) et de long double vers long / unsigned long.
; Bibliothèque NgpCraft, écrite de zéro. Mêmes règles que le noyau générique
; (flottant_noyau.asm) : exposant nul = zéro (+0), troncature vers zéro, hors de +/-2^32 :
; 0xFFFFFFFF. Une mantisse sans bit entier (« non normalisée ») passe par le noyau.
;
; Convention du compilateur : XWA = destination, XBC = source (pointeurs).
; long double : +0 mantisse basse, +4 mantisse haute (bit 31 = bit entier),
; +8 signe (bit 15) + exposant biaisé de 16383.

        $MAXIMUM
        module  flottant_x
        public  ._fld_xf, ._fld_xd, ._fld_xl, ._fld_xul, ._fld_lx, ._fld_ulx

f_code  section code large align=2,2

; ----------------------------------------------------------------------- x <- float
._fld_xf:
        ld      XHL,(XBC)
        ld      XDE,XHL
        sll     1,XDE
        ld      E,QD
        ld      D,0                     ; exposant (8 bits)
        cp      E,0
        j       z,_xz
        add     DE,16256                ; 16383 - 127
        cp      XHL,0
        j       ge,_xf_1
        set     7,D
_xf_1:
        sll     8,XHL
        or      XHL,0x80000000
        ld      XBC,0
        ld      (XWA),XBC
        ld      (XWA+0x4),XHL
        ld      (XWA+0x8),DE
        ret
_xz:
        ld      XHL,0
        ld      (XWA),XHL
        ld      (XWA+0x4),XHL
        ld      (XWA+0x8),HL
        ret

; ----------------------------------------------------------------------- x <- double
._fld_xd:
        ld      XHL,(XBC+0x4)
        ld      XBC,(XBC)
        ld      DE,QHL
        and     DE,0x7FF0
        j       z,_xz
        srl     4,DE
        add     DE,15360                ; 16383 - 1023
        cp      XHL,0
        j       ge,_xd_1
        set     7,D
_xd_1:
        ld      (XWA+0x8),DE
        and     XHL,0xFFFFF
        or      XHL,0x100000
        sll     11,XHL
        ld      DE,QBC
        srl     5,DE
        or      HL,DE                   ; haut = (1.f haut << 11) | (bas >> 21)
        sll     11,XBC
        ld      (XWA),XBC
        ld      (XWA+0x4),XHL
        ret

; ----------------------------------------------------------------------- x <- long / ulong
._fld_xl:
        ld      XHL,(XBC)
        ld      DE,0
        cp      XHL,0
        j       z,_xz
        j       ge,_xl_n
        ld      XBC,XHL
        ld      XHL,0
        sub     XHL,XBC
        ld      DE,0x8000
        j       _xl_n
._fld_xul:
        ld      XHL,(XBC)
        ld      DE,0
        cp      XHL,0
        j       z,_xz
_xl_n:
        push    XWA
        ld      BC,16414                ; 16383 + 31
        ld      WA,QHL
        cp      WA,0
        j       nz,_xl_1
        ld      QHL,HL
        ld      HL,0
        sub     BC,16
        ld      WA,QHL
_xl_1:
        bs1b    A,WA
        xor     A,15
        j       z,_xl_2
        sll     A,XHL
        ld      W,0
        sub     BC,WA
_xl_2:
        or      BC,DE
        pop     XWA
        ld      XDE,0
        ld      (XWA),XDE
        ld      (XWA+0x4),XHL
        ld      (XWA+0x8),BC
        ret

; ----------------------------------------------------------------------- long / ulong <- x
._fld_lx:
        ld      XHL,(XBC+0x4)
        cp      XHL,0
        j       lt,_lx_ok
        j       nz,_lx_gen
        ld      XHL,(XBC)
        cp      XHL,0
        j       z,_lx_zero              ; mantisse nulle : 0
_lx_gen:
._fld_ulx:
        ld      XHL,(XBC+0x4)
        cp      XHL,0
        j       lt,_lx_ok
        j       nz,_ulx_gen
        ld      XHL,(XBC)
        cp      XHL,0
        j       z,_lx_zero
_ulx_gen:                               ; non normalisé : normaliser sur place
        ld      DE,(XBC+0x8)            ; bit 15 : signe
        ld      IY,DE
        and     IY,0x7FFF
        j       z,_lx_zero              ; exposant nul : zéro
        ld      XHL,(XBC+0x4)           ; haut
        ld      XIX,(XBC)               ; bas
        push    XWA
        cp      XHL,0
        j       nz,_lx_n1
        ld      XHL,XIX                 ; haut nul : 32 bits d'un coup
        ld      XIX,0
        sub     IY,32
_lx_n1:
        ld      BC,QHL
        cp      BC,0
        j       nz,_lx_n2
        ld      QHL,HL                 ; 16 bits d'un coup
        ld      HL,QIX
        ld      QIX,IX
        ld      IX,0
        sub     IY,16
        ld      BC,QHL
_lx_n2:
        bs1b    A,BC
        xor     A,15                    ; rang manquant (0..15)
        j       z,_lx_n3
        ld      W,A
        sll     A,XHL
        ld      BC,QIX
        sll     A,XIX
        ld      A,16
        sub     A,W
        srl     A,BC
        or      HL,BC
        ld      A,W
        extz    WA
        sub     IY,WA
_lx_n3:
        pop     XWA
        ld      BC,IY
        sub     BC,16383
        j       _lx_e
_lx_ok:
        ld      DE,(XBC+0x8)            ; bit 15 : signe
        ld      BC,DE
        and     BC,0x7FFF
        j       z,_lx_zero
        sub     BC,16383                ; exposant
_lx_e:
        j       lt,_lx_zero             ; |x| < 1
        cp      BC,32
        j       ge,_lx_max
        push    XWA
        ld      A,31
        sub     A,C                     ; décalage à droite = 31 - e
        cp      A,16
        j       ult,_lx_1
        ld      HL,QHL
        ld      QHL,0
        sub     A,16
_lx_1:
        cp      A,0
        j       z,_lx_2
        srl     A,XHL
_lx_2:
        pop     XWA
        bit     7,D
        j       z,_lx_st
        ld      XBC,XHL
        ld      XHL,0
        sub     XHL,XBC
_lx_st:
        ld      (XWA),XHL
        ret
_lx_zero:
        ld      XHL,0
        ld      (XWA),XHL
        ret
_lx_max:
        ld      XHL,0xFFFFFFFF
        ld      (XWA),XHL
        ret

        end
