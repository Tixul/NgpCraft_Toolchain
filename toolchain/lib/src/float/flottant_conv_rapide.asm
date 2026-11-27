; flottant_conv_rapide.asm - conversions courantes en registres : long/unsigned long <-
; float/double, double <- float, double <- long/unsigned long. Bibliothèque NgpCraft,
; écrite de zéro ; même comportement que le noyau générique (troncature vers zéro ;
; hors de +/-2^32 : 0xFFFFFFFF ; 2^31..2^32 : modulo 2^32 ; exposant nul = 0).
; XWA = destination, XBC = source (pointeurs).

        $MAXIMUM
        module  flottant_conv_rapide
        public  ._fld_lf, ._fld_ulf, ._fld_ld, ._fld_uld, ._fld_df, ._fld_dl, ._fld_dul

f_code  section code large align=2,2

; ---- long <- float
._fld_lf:
._fld_ulf:
        ld      XDE,(XBC)
        ld      XHL,XWA
        ld      XBC,XDE
        sll     1,XBC
        ld      A,QB
        ld      W,0                     ; exposant biaisé
        sub     WA,127
        j       lt,_cr_zero
        cp      WA,32
        j       ge,_cr_max
        and     XBC,0xFFFFFE
        sll     7,XBC
        or      XBC,0x80000000          ; mantisse, bit fort en 31
        xor     A,31                    ; décalage = 31 - E
        j       z,_cr_signe_f
        cp      A,16
        j       ult,_cr_f1
        ld      BC,QBC
        extz    XBC
        sub     A,16
        j       z,_cr_signe_f
_cr_f1:
        srl     A,XBC
_cr_signe_f:
        cp      XDE,0
        j       ge,_cr_range
        ld      XWA,XBC
        ld      XBC,0
        sub     XBC,XWA
_cr_range:
        ld      (XHL),XBC
        ret
_cr_zero:
        ld      XBC,0
        ld      (XHL),XBC
        ret
_cr_max:
        ld      XBC,0xFFFFFFFF
        ld      (XHL),XBC
        ret

; ---- long <- double
._fld_ld:
._fld_uld:
        ld      XHL,XWA
        ld      XWA,(XBC+0x4)
        ld      XDE,(XBC)
        ld      XBC,XWA
        sll     1,XBC
        ld      BC,QBC
        srl     5,BC                    ; exposant biaisé
        sub     BC,1023
        j       lt,_cr_zero
        cp      BC,32
        j       ge,_cr_max
        push    XWA                     ; signe
        and     XWA,0xFFFFF
        or      XWA,0x100000
        sll     11,XWA
        srl     15,XDE
        srl     6,XDE
        or      XDE,XWA                 ; mantisse, bit fort en 31
        ld      A,C
        xor     A,31
        j       z,_cr_signe_d
        cp      A,16
        j       ult,_cr_d1
        ld      DE,QDE
        extz    XDE
        sub     A,16
        j       z,_cr_signe_d
_cr_d1:
        srl     A,XDE
_cr_signe_d:
        pop     XWA
        cp      XWA,0
        j       ge,_cr_d_range
        ld      XBC,XDE
        ld      XDE,0
        sub     XDE,XBC
_cr_d_range:
        ld      (XHL),XDE
        ret

; ---- double <- float (exact)
._fld_df:
        ld      XHL,XWA
        ld      XDE,(XBC)
        ld      XBC,XDE
        sll     1,XBC
        ld      A,QB
        ld      W,0
        cp      WA,0
        j       z,_cr_dzero
        add     WA,896                  ; 1023 - 127
        ld      XBC,XDE
        and     XBC,0x7FFFFF
        push    XBC
        sll     15,XBC
        sll     14,XBC
        ld      (XHL),XBC               ; bas = fraction << 29
        pop     XBC
        srl     3,XBC
        extz    XWA
        sll     15,XWA
        sll     5,XWA
        or      XBC,XWA
        and     XDE,0x80000000
        or      XBC,XDE
        ld      (XHL+0x4),XBC
        ret
_cr_dzero:
        ld      XBC,0
        ld      (XHL),XBC
        ld      (XHL+0x4),XBC
        ret

; ---- double <- long / unsigned long (exact)
._fld_dul:
        push    XIY
        ld      XIY,0
        ld      XHL,XWA
        ld      XDE,(XBC)
        j       _cr_dl
._fld_dl:
        push    XIY
        ld      XIY,0
        ld      XHL,XWA
        ld      XDE,(XBC)
        cp      XDE,0
        j       ge,_cr_dl
        ld      XIY,0x80000000
        ld      XBC,XDE
        ld      XDE,0
        sub     XDE,XBC
_cr_dl:
        cp      XDE,0
        j       nz,_cr_dl_nz
        pop     XIY
        j       _cr_dzero
_cr_dl_nz:
        ld      BC,1054                 ; 1023 + 31
        ld      WA,QDE
        cp      WA,0
        j       nz,_cr_dl_h
        ld      QDE,DE
        ld      DE,0
        sub     BC,16
        ld      WA,QDE
_cr_dl_h:
        bs1b    A,WA
        xor     A,15
        j       z,_cr_dl_n
        sll     A,XDE
        ld      W,0
        sub     BC,WA
_cr_dl_n:                               ; XDE : bit fort en 31 ; BC = exposant biaisé
        push    XDE
        sll     15,XDE
        sll     6,XDE
        ld      (XHL),XDE               ; bas = bits 10..0 << 21
        pop     XDE
        srl     11,XDE
        and     XDE,0xFFFFF
        ld      WA,BC
        extz    XWA
        sll     15,XWA
        sll     5,XWA
        or      XDE,XWA
        or      XDE,XIY
        ld      (XHL+0x4),XDE
        pop     XIY
        ret

        end
