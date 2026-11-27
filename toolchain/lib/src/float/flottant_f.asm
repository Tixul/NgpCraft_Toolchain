; flottant_f.asm - simple précision (float) en registres : add, sub, mul, div.
; Bibliothèque NgpCraft, écrite de zéro. Même comportement que le noyau générique
; (flottant_noyau.asm) : pas de valeurs spéciales, dénormaux = 0, dépassement = +/-MAX,
; résultat trop petit = +0, arrondi au plus proche moitié loin de zéro ; division par
; zéro : 1,0 x 2^(exposant de a), signe a xor b (0 / 0 = +0).
;
; Convention du compilateur : XWA = destination, XBC = a, XDE = b (pointeurs).
; XIX (destination) et XIY (bit 31 : signe du résultat) : libres, comme chez l'officielle.
; Sortie commune _ff_fin : XDE = mantisse, bit 31 = 1 (24 bits utiles aux bits 31..8,
; bit 7 = bit d'arrondi), BC = exposant biaisé (mot signé).

        $MAXIMUM
        module  flottant_f
        public  ._fadd_f, ._fsub_f, ._fmul_f, ._fdiv_f
        public  ._fld_fl, ._fld_ful, ._fld_fd, ._fld_fx

f_code  section code large align=2,2

; ----------------------------------------------------------------------- addition
._fsub_f:
        ld      XIX,XWA
        ld      XWA,(XBC)
        ld      XBC,(XDE)
        xor     XBC,0x80000000
        j       _fa_go
._fadd_f:
        ld      XIX,XWA
        ld      XWA,(XBC)
        ld      XBC,(XDE)
_fa_go:
        ld      XDE,XWA
        and     XDE,0x7FFFFFFF
        ld      XHL,XBC
        and     XHL,0x7FFFFFFF
        cp      XDE,XHL
        j       uge,_fa_ordre
        push    XWA
        ld      XWA,XBC
        pop     XBC
        push    XDE
        ld      XDE,XHL
        pop     XHL
_fa_ordre:                              ; XWA, XDE = le plus grand ; XBC, XHL = le plus petit
        cp      XDE,0x800000
        j       ult,_ff_zero            ; le plus grand est nul : les deux le sont
        cp      XHL,0x800000
        j       ult,_fa_grand           ; le plus petit est nul : résultat = le plus grand
        ld      XIY,XWA
        xor     XWA,XBC
        srl     1,XWA
        and     XWA,0x40000000
        and     XIY,0x80000000
        or      XIY,XWA                 ; XIY : bit 31 signe, bit 30 soustraction effective
        sll     1,XDE
        sll     1,XHL
        ld      C,QD                    ; ea
        ld      B,QH                    ; eb
        and     XDE,0xFFFFFE
        sll     6,XDE
        or      XDE,0x40000000          ; ma : 1.f aux bits 30..7
        and     XHL,0xFFFFFE
        sll     6,XHL
        or      XHL,0x40000000          ; mb
        ld      A,C
        sub     A,B                     ; décalage = ea - eb
        ld      B,0                     ; BC = ea
        j       z,_fa_op
        cp      A,31
        j       ult,_fa_dec
        ld      XHL,1                   ; tout le petit part : bit collant seul
        j       _fa_op
_fa_dec:
        cp      A,16
        j       ult,_fa_bits
        cp      HL,0
        ld      HL,QHL
        extz    XHL
        j       z,_fa_16
        set     0,L                     ; bits perdus : collant
_fa_16:
        sub     A,16
        j       z,_fa_op
_fa_bits:
        srl     1,XHL
        j       nc,_fa_b2
        set     0,L
_fa_b2:
        dec     1,A
        j       nz,_fa_bits
_fa_op:
        ld      XWA,XIY
        and     XWA,0x40000000
        j       nz,_fa_sous
        add     XDE,XHL
        cp      XDE,0
        j       ge,_fa_un
        inc     1,BC                    ; somme >= 2 : bit fort en 31
        j       _ff_fin
_fa_un:
        sll     1,XDE
        j       _ff_fin
_fa_sous:
        sub     XDE,XHL
        j       z,_ff_zero
        ld      HL,QDE
        cp      HL,0
        j       nz,_fa_ns
        ld      QDE,DE
        ld      DE,0
        sub     BC,16
        ld      HL,QDE
_fa_ns:
        bs1b    A,HL                    ; bit fort du mot haut (0..15)
        xor     A,15                    ; décalage = 15 - bit fort
        j       z,_fa_n0
        sll     A,XDE
        ld      H,0
        ld      L,A
        sub     BC,HL
_fa_n0:
        inc     1,BC                    ; bit fort amené de 30 à 31
        j       _ff_fin
_fa_grand:
        ld      (XIX),XWA
        ret

; ----------------------------------------------------------------------- multiplication
._fmul_f:
        ld      XIX,XWA
        ld      XWA,(XBC)
        ld      XBC,(XDE)
        ld      XIY,XWA
        xor     XIY,XBC                 ; bit 31 : signe
        sll     1,XWA
        sll     1,XBC
        ld      E,QW
        ld      D,0                     ; ea
        ld      L,QB
        ld      H,0                     ; eb
        cp      DE,0
        j       z,_ff_zero
        cp      HL,0
        j       z,_ff_zero
        add     DE,HL
        sub     DE,127
        push    DE                      ; exposant biaisé (sans le +1 éventuel)
        and     XWA,0xFFFFFE
        srl     1,XWA
        or      XWA,0x800000            ; ma (24 bits)
        and     XBC,0xFFFFFE
        srl     1,XBC
        or      XBC,0x800000            ; mb (24 bits)
        ld      HL,WA
        mul     XHL,BC                  ; aL * bL
        ld      DE,QHL
        extz    XDE                     ; (aL * bL) >> 16
        ld      HL,QWA
        mul     XHL,BC                  ; aH * bL
        add     XDE,XHL
        ld      HL,WA
        mul     XHL,QBC                 ; aL * bH
        add     XDE,XHL
        ld      HL,QWA
        mul     XHL,QBC                 ; aH * bH (< 2^16)
        ld      QHL,HL
        ld      HL,0
        add     XDE,XHL                 ; Q = (ma * mb) >> 16
        pop     BC
        cp      XDE,0
        j       lt,_fm_haut
        sll     1,XDE
        j       _ff_fin
_fm_haut:
        inc     1,BC
        j       _ff_fin

; ----------------------------------------------------------------------- division
._fdiv_f:
        ld      XIX,XWA
        ld      XWA,(XBC)
        ld      XBC,(XDE)
        ld      XIY,XWA
        xor     XIY,XBC                 ; bit 31 : signe
        sll     1,XWA
        sll     1,XBC
        ld      E,QW
        ld      D,0                     ; ea
        ld      L,QB
        ld      H,0                     ; eb
        cp      HL,0
        j       z,_fd_par_zero
        cp      DE,0
        j       z,_ff_zero
        sub     DE,HL
        add     DE,127
        push    DE
        and     XWA,0xFFFFFE
        srl     1,XWA
        or      XWA,0x800000            ; R = ma
        and     XBC,0xFFFFFE
        srl     1,XBC
        or      XBC,0x800000            ; D = mb
        cp      XWA,XBC
        j       uge,_fd_ok
        sll     1,XWA                   ; ma < mb : un rang de moins
        pop     DE
        dec     1,DE
        push    DE
_fd_ok:
        ld      XDE,0
        ld      HL,25                   ; 24 bits + bit d'arrondi
_fd_bit:
        sll     1,XDE
        cp      XWA,XBC
        j       ult,_fd_0
        sub     XWA,XBC
        inc     1,XDE
_fd_0:
        sll     1,XWA
        djnz    HL,_fd_bit
        sll     7,XDE                   ; bit fort en 31, bit d'arrondi en 7
        pop     BC
        j       _ff_fin
_fd_par_zero:
        cp      DE,0
        j       z,_ff_zero              ; 0 / 0 = +0
        ld      BC,DE                   ; 1,0 x 2^(exposant de a)
        ld      XDE,0x80000000
        j       _ff_fin

; ----------------------------------------------------------------------- conversions
._fld_fl:                               ; float <- long
        ld      XIX,XWA
        ld      XDE,(XBC)
        ld      XIY,XDE                 ; signe
        cp      XDE,0
        j       z,_ff_zero
        j       ge,_fl_norm
        ld      XWA,XDE
        ld      XDE,0
        sub     XDE,XWA
        j       _fl_norm
._fld_ful:                              ; float <- unsigned long
        ld      XIX,XWA
        ld      XDE,(XBC)
        ld      XIY,0
        cp      XDE,0
        j       z,_ff_zero
_fl_norm:
        ld      BC,158                  ; 127 + 31
        ld      HL,QDE
        cp      HL,0
        j       nz,_fl_h
        ld      QDE,DE
        ld      DE,0
        sub     BC,16
        ld      HL,QDE
_fl_h:
        bs1b    A,HL
        xor     A,15
        j       z,_ff_fin
        sll     A,XDE
        ld      H,0
        ld      L,A
        sub     BC,HL
        j       _ff_fin
._fld_fd:                               ; float <- double
        ld      XIX,XWA
        ld      XDE,(XBC)
        ld      XWA,(XBC+0x4)
        ld      XIY,XWA                 ; signe
        ld      XHL,XWA
        sll     1,XHL
        ld      HL,QHL
        srl     5,HL                    ; exposant (11 bits)
        cp      HL,0
        j       z,_ff_zero
        sub     HL,896                  ; 1023 - 127
        ld      BC,HL
        and     XWA,0xFFFFF
        or      XWA,0x100000
        sll     11,XWA
        srl     15,XDE
        srl     6,XDE
        or      XDE,XWA                 ; mantisse, bit fort en 31
        j       _ff_fin

._fld_fx:                               ; float <- long double
        ld      XDE,(XBC+0x4)
        cp      XDE,0
        j       lt,_fx_ok               ; bit entier présent
        j       nz,_fx_gen
        ld      XDE,(XBC)
        cp      XDE,0
        j       nz,_fx_gen
        ld      (XWA),XDE               ; mantisse nulle : +0
        ret
_fx_gen:                                ; non normalisé : normaliser sur place (sans pile)
        ld      HL,(XBC+0x8)
        ld      QIY,HL                  ; bit 31 : signe
        and     HL,0x7FFF
        j       z,_fx_nul               ; exposant nul : zéro
        ld      IY,HL
        ld      XIX,XWA
        ld      XDE,(XBC+0x4)           ; haut
        ld      XHL,(XBC)               ; bas
        cp      XDE,0
        j       nz,_fx_n1
        ld      XDE,XHL                 ; haut nul : 32 bits d'un coup
        ld      XHL,0
        sub     IY,32
_fx_n1:
        ld      BC,QDE
        cp      BC,0
        j       nz,_fx_n2
        ld      QDE,DE                 ; 16 bits d'un coup
        ld      DE,QHL
        ld      QHL,HL
        ld      HL,0
        sub     IY,16
        ld      BC,QDE
_fx_n2:
        bs1b    A,BC
        xor     A,15                    ; rang manquant (0..15)
        j       z,_fx_n3
        ld      W,A
        sll     A,XDE
        ld      BC,QHL
        sll     A,XHL
        ld      A,16
        sub     A,W
        srl     A,BC
        or      DE,BC
        ld      A,W
        extz    WA
        sub     IY,WA
_fx_n3:
        ld      BC,IY
        sub     BC,16256                ; 16383 - 127 (exposant <= 0 : _ff_fin rend +0)
        j       _ff_fin
_fx_nul:
        ld      XDE,0
        ld      (XWA),XDE
        ret
_fx_ok:
        ld      XIX,XWA
        ld      HL,(XBC+0x8)
        ld      QIY,HL                  ; bit 31 : signe
        and     HL,0x7FFF
        j       z,_ff_zero
        sub     HL,16256                ; 16383 - 127
        ld      BC,HL
        j       _ff_fin                 ; arrondi sur le bit 7 de la mantisse haute

; ----------------------------------------------------------------------- sortie commune
_ff_fin:
        add     XDE,0x80                ; moitié loin de zéro
        j       nc,_ff_1
        ld      XDE,0x80000000
        inc     1,BC
_ff_1:
        cp      BC,255
        j       ge,_ff_max
        cp      BC,1
        j       lt,_ff_zero
        srl     8,XDE
        and     XDE,0x7FFFFF
        ld      HL,BC
        extz    XHL
        sll     15,XHL
        sll     8,XHL
        or      XDE,XHL
_ff_signe:
        ld      XWA,XIY
        and     XWA,0x80000000
        or      XDE,XWA
        ld      (XIX),XDE
        ret
_ff_max:
        ld      XDE,0x7F7FFFFF
        j       _ff_signe
_ff_zero:
        ld      XDE,0
        ld      (XIX),XDE
        ret

        end
