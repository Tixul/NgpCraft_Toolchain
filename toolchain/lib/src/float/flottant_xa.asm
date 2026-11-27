; flottant_xa.asm - long double en registres : add, sub, mul, div.
; Bibliothèque NgpCraft, écrite de zéro. Mêmes règles que le noyau générique
; (flottant_noyau.asm) : exposant nul = zéro, résultat trop grand = +/-MAX, trop petit
; = +0, arrondi au plus proche, égalité AU PAIR. Les opérandes non normalisés (bit entier à
; 0) et ceux d'exposant maximal (0x7FFF) passent par le noyau générique.
;
; Convention du compilateur : XWA = destination, XBC = a, XDE = b (pointeurs).
; Calcul : a = XDE:XIX, b = XBC:XIZ, XHL = garde (bit 31 = arrondi, bits 30..0 collants),
; IY = exposant biaisé, bit 31 de XIY = signe, W bit 7 = soustraction effective.

        $MAXIMUM
        module  flottant_xa
        public  ._fadd_x, ._fsub_x, ._fmul_x, ._fdiv_x
        extern  large __ngf_binop

f_code  section code large align=2,2

._fsub_x:
        push    XIZ
        ld      IX,0x8000               ; inverse le signe de b
        j       _ax
._fadd_x:
        push    XIZ
        ld      IX,0
_ax:
        ld      HL,(XBC+0x8)
        and     HL,0x7FFF
        j       z,_ax_az
        cp      HL,0x7FFF
        j       z,_ax_gen
        bit     7,(XBC+0x7)
        j       z,_ax_gen
        ld      HL,(XDE+0x8)
        and     HL,0x7FFF
        j       z,_ax_bz
        cp      HL,0x7FFF
        j       z,_ax_gen
        bit     7,(XDE+0x7)
        j       z,_ax_gen
        push    XWA
        ld      WA,(XBC+0x8)            ; signe + exposant de a
        ld      HL,(XDE+0x8)
        xor     HL,IX
        ld      QWA,HL                  ; signe + exposant de b
        ld      XIX,(XBC)
        ld      XIZ,(XDE)
        ld      XHL,(XDE+0x4)
        ld      XDE,(XBC+0x4)
        ld      XBC,XHL
        ld      HL,WA
        and     HL,0x7FFF               ; ea
        ld      IY,QWA
        and     IY,0x7FFF               ; eb
        cp      HL,IY
        j       ugt,_ax_ordre
        j       ult,_ax_ech
        cp      XDE,XBC
        j       ugt,_ax_ordre
        j       ult,_ax_ech
        cp      XIX,XIZ
        j       uge,_ax_ordre
_ax_ech:
        push    XDE
        ld      XDE,XBC
        pop     XBC
        push    XIX
        ld      XIX,XIZ
        pop     XIZ
        rlc     16,XWA                  ; échange les deux mots signe + exposant
        ld      HL,WA
        and     HL,0x7FFF
        ld      IY,QWA
        and     IY,0x7FFF
_ax_ordre:                              ; |a| >= |b|
        sub     HL,IY                   ; d = ea - eb
        cp      HL,66
        j       uge,_ax_a               ; b sous la demi-unité : résultat = a
        ld      IY,QWA
        xor     IY,WA                   ; bit 15 : soustraction effective
        ld      QIY,WA                  ; bit 31 de XIY : signe de a
        ld      A,L                     ; d
        ld      W,0
        bit     15,IY
        j       z,_ax_add
        ld      W,0x80
_ax_add:
        ld      IY,QIY
        and     IY,0x7FFF               ; exposant de a
        ld      XHL,0                   ; garde
_ax_32:
        cp      A,32
        j       ult,_ax_16
        cp      XHL,0
        ld      XHL,XIZ
        j       z,_ax_32b
        set     0,L
_ax_32b:
        ld      XIZ,XBC
        ld      XBC,0
        sub     A,32
        j       _ax_32
_ax_16:
        cp      A,16
        j       ult,_ax_bits
        cp      HL,0
        ld      HL,QHL
        j       z,_ax_16b
        set     0,L
_ax_16b:
        ld      QHL,IZ
        ld      IZ,QIZ
        ld      QIZ,BC
        ld      BC,QBC
        ld      QBC,0
        sub     A,16
_ax_bits:
        cp      A,0
        j       z,_ax_op
_ax_bit:
        srl     1,XBC
        rr      1,XIZ
        rr      1,XHL
        j       nc,_ax_b2
        set     0,L
_ax_b2:
        djnz    A,_ax_bit
_ax_op:
        bit     7,W
        j       nz,_ax_sous
        add     XIX,XIZ
        adc     XDE,XBC
        j       nc,_ax_fin
        rr      1,XDE                   ; retenue : un rang de plus
        rr      1,XIX
        rr      1,XHL
        j       nc,_ax_c2
        set     0,L
_ax_c2:
        inc     1,IY
        j       _ax_fin
_ax_sous:
        ld      XWA,0
        sub     XWA,XHL
        ld      XHL,XWA
        sbc     XIX,XIZ
        sbc     XDE,XBC
        cp      XDE,0
        j       lt,_ax_fin
        cp      XDE,0
        j       nz,_ax_n1
        cp      XIX,0
        j       nz,_ax_n0
        cp      XHL,0
        j       z,_ax_zero
_ax_n0:
        ld      XDE,XIX
        ld      XIX,XHL
        ld      XHL,0
        sub     IY,32
        cp      XDE,0
        j       z,_ax_n0
        j       lt,_ax_fin
_ax_n1:
        sll     1,XHL
        rl      1,XIX
        rl      1,XDE
        dec     1,IY
        cp      XDE,0
        j       ge,_ax_n1

; ----------------------------------------------------------------------- arrondi au pair
_ax_fin:
        cp      XHL,0
        j       ge,_ax_r
        and     XHL,0x7FFFFFFF
        j       nz,_ax_haut
        bit     0,IX                    ; égalité : au pair
        j       z,_ax_r
_ax_haut:
        add     XIX,1
        adc     XDE,0
        j       nc,_ax_r
        ld      XDE,0x80000000
        inc     1,IY
_ax_r:
        cp      IY,32767
        j       ge,_ax_max
        cp      IY,1
        j       lt,_ax_zero
_ax_signe:
        ld      HL,QIY
        and     HL,0x8000
        or      HL,IY
        pop     XWA
        ld      (XWA),XIX
        ld      (XWA+0x4),XDE
        ld      (XWA+0x8),HL
        pop     XIZ
        ret
_ax_max:
        ld      XIX,0xFFFFFFFF
        ld      XDE,0xFFFFFFFF
        ld      IY,0x7FFE
        j       _ax_signe
_ax_zero:
        pop     XWA
        ld      XHL,0
        ld      (XWA),XHL
        ld      (XWA+0x4),XHL
        ld      (XWA+0x8),HL
        pop     XIZ
        ret
_ax_a:                                  ; résultat = a, copié tel quel
        pop     XHL
        ld      (XHL),XIX
        ld      (XHL+0x4),XDE
        ld      (XHL+0x8),WA
        pop     XIZ
        ret

; ----------------------------------------------------------------------- un opérande nul
_ax_bz:                                 ; b nul, a normal : résultat = a
        ld      XHL,(XBC)
        ld      (XWA),XHL
        ld      XHL,(XBC+0x4)
        ld      (XWA+0x4),XHL
        ld      HL,(XBC+0x8)
        ld      (XWA+0x8),HL
        pop     XIZ
        ret
_ax_az:                                 ; a nul : résultat = +/-b si b est normal
        ld      HL,(XDE+0x8)
        and     HL,0x7FFF
        j       z,_ax_gen
        cp      HL,0x7FFF
        j       z,_ax_gen
        bit     7,(XDE+0x7)
        j       z,_ax_gen
        ld      XHL,(XDE)
        ld      (XWA),XHL
        ld      XHL,(XDE+0x4)
        ld      (XWA+0x4),XHL
        ld      HL,(XDE+0x8)
        xor     HL,IX
        ld      (XWA+0x8),HL
        pop     XIZ
        ret
_ax_gen:
        ld      HL,0x0002
        cp      IX,0
        j       z,_ax_g2
        ld      H,1
_ax_g2:
        pop     XIZ
        jp      __ngf_binop


; ----------------------------------------------------------------------- multiplication
; Produit 64 x 64 -> 128 bits par lignes dans un tampon de 16 octets (P0..P7, mots de 16
; bits) ; garde = bit sous la mantisse, collant = tout le reste (arrondi au pair exact).
; Pile : XIZ, destination, signe (2), exposant (2), P (16) : 28 octets.
._fmul_x:
        push    XIZ
        ld      HL,(XBC+0x8)
        and     HL,0x7FFF
        j       z,_mx_zero
        cp      HL,0x7FFF
        j       z,_mx_gen
        bit     7,(XBC+0x7)
        j       z,_mx_gen
        ld      HL,(XDE+0x8)
        and     HL,0x7FFF
        j       z,_mx_b_zero
        cp      HL,0x7FFF
        j       z,_mx_b_gen
        bit     7,(XDE+0x7)
        j       z,_mx_b_gen
        push    XWA                     ; destination
        ld      XIX,XBC                 ; a
        ld      XIY,XDE                 ; b
        ld      BC,(XIX+0x8)
        and     BC,0x7FFF
        ld      DE,(XIY+0x8)
        and     DE,0x7FFF
        add     BC,DE                   ; ea + eb (<= 65532)
        cp      BC,49150
        j       uge,_mx_max             ; au-delà du plus grand exposant
        sub     BC,16383                ; exposant biaisé (mot signé)
        ld      HL,(XIX+0x8)
        xor     HL,(XIY+0x8)            ; bit 15 : signe
        push    HL
        push    BC
        lda     XSP,XSP-0x10
        ld      XHL,0
        ld      (XSP),XHL
        ld      (XSP+0x4),XHL
        ld      (XSP+0x8),XHL
        ld      (XSP+0xC),XHL
        lda     XIZ,XSP+0x0
        ld      DE,(XIX+0x0)           ; a0
        ld      BC,0                    ; retenue
        ld      HL,(XIY+0x0)
        mul     XHL,DE                  ; a0 * b0
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x2)
        mul     XHL,DE                  ; a0 * b1
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x4)
        mul     XHL,DE                  ; a0 * b2
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x6)
        mul     XHL,DE                  ; a0 * b3
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      (XIZ),BC                ; mot de tête de la ligne
        lda     XIZ,XSP+0x2
        ld      DE,(XIX+0x2)           ; a1
        ld      BC,0                    ; retenue
        ld      HL,(XIY+0x0)
        mul     XHL,DE                  ; a1 * b0
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x2)
        mul     XHL,DE                  ; a1 * b1
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x4)
        mul     XHL,DE                  ; a1 * b2
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x6)
        mul     XHL,DE                  ; a1 * b3
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      (XIZ),BC                ; mot de tête de la ligne
        lda     XIZ,XSP+0x4
        ld      DE,(XIX+0x4)           ; a2
        ld      BC,0                    ; retenue
        ld      HL,(XIY+0x0)
        mul     XHL,DE                  ; a2 * b0
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x2)
        mul     XHL,DE                  ; a2 * b1
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x4)
        mul     XHL,DE                  ; a2 * b2
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x6)
        mul     XHL,DE                  ; a2 * b3
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      (XIZ),BC                ; mot de tête de la ligne
        lda     XIZ,XSP+0x6
        ld      DE,(XIX+0x6)           ; a3
        ld      BC,0                    ; retenue
        ld      HL,(XIY+0x0)
        mul     XHL,DE                  ; a3 * b0
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x2)
        mul     XHL,DE                  ; a3 * b1
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x4)
        mul     XHL,DE                  ; a3 * b2
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      HL,(XIY+0x6)
        mul     XHL,DE                  ; a3 * b3
        ld      WA,(XIZ)
        extz    XWA
        add     XHL,XWA
        ld      WA,BC
        extz    XWA
        add     XHL,XWA
        ld      (XIZ+),HL
        ld      BC,QHL
        ld      (XIZ),BC                ; mot de tête de la ligne
        ld      IY,(XSP+0x10)           ; exposant
        ld      WA,(XSP+0x12)
        ld      QIY,WA                  ; bit 31 de XIY : signe
        ld      XDE,(XSP+0xC)           ; P7 P6
        ld      XIX,(XSP+0x8)           ; P5 P4
        ld      XHL,(XSP+0x4)           ; P3 P2 : garde + collant
        ld      XBC,(XSP)               ; P1 P0
        lda     XSP,XSP+0x14
        cp      XBC,0
        j       z,_mx_n
        set     0,L                     ; collant
_mx_n:
        cp      XDE,0
        j       lt,_mx_haut
        sll     1,XHL                   ; produit < 2 : un rang vers la gauche
        rl      1,XIX
        rl      1,XDE
        j       _ax_fin
_mx_haut:
        inc     1,IY                    ; produit >= 2
        j       _ax_fin
_mx_max:
        ld      HL,(XIX+0x8)
        xor     HL,(XIY+0x8)
        ld      QIY,HL
        j       _ax_max
_mx_zero:
_mx_b_zero:
        ld      XHL,0                   ; facteur nul : +0
        ld      (XWA),XHL
        ld      (XWA+0x4),XHL
        ld      (XWA+0x8),HL
        pop     XIZ
        ret
_mx_gen:
_mx_b_gen:
        pop     XIZ
        ld      HL,0x0202               ; non normalisé / exposant maximal : noyau générique
        jp      __ngf_binop

; ----------------------------------------------------------------------- division
; Division bit à bit : R = XDE:XIX, D = XBC:XIZ, Q = XHL:XIY ; le bit sorti à gauche de R
; est porté par la retenue. 64 bits de quotient + garde ; collant = reste non nul.
; Diviseur ou dividende nul (exposant 0) : +0 (règle du long double du kit).
; Pile : XIZ, destination, signe (2), exposant (2) : 12 octets.
._fdiv_x:
        push    XIZ
        ld      HL,(XDE+0x8)
        and     HL,0x7FFF
        j       z,_dvb_zero
        cp      HL,0x7FFF
        j       z,_dvb_gen
        bit     7,(XDE+0x7)
        j       z,_dvb_gen
        ld      HL,(XBC+0x8)
        and     HL,0x7FFF
        j       z,_dva_zero
        cp      HL,0x7FFF
        j       z,_dva_gen
        bit     7,(XBC+0x7)
        j       z,_dva_gen
        push    XWA                     ; destination
        ld      HL,(XBC+0x8)
        xor     HL,(XDE+0x8)
        ld      QIY,HL                  ; signe (pour _ax_max)
        ld      HL,(XBC+0x8)
        and     HL,0x7FFF               ; ea
        ld      WA,(XDE+0x8)
        and     WA,0x7FFF               ; eb
        push    WA
        add     WA,16385
        cp      HL,WA
        pop     WA
        j       uge,_dv_max             ; ea - eb + 16383 >= 32768 : trop grand même après R < D
        add     HL,16383
        sub     HL,WA                   ; exposant biaisé (mot signé, >= -16382)
        ld      WA,QIY
        push    WA                      ; signe
        push    HL                      ; exposant
        ld      XIX,(XBC)               ; R = ma
        ld      XHL,(XBC+0x4)
        ld      XIZ,(XDE)               ; D = mb
        ld      XBC,(XDE+0x4)
        ld      XDE,XHL
        cp      XDE,XBC
        j       ugt,_dv_ok
        j       ult,_dv_dec
        cp      XIX,XIZ
        j       uge,_dv_ok
_dv_dec:
        pop     HL
        dec     1,HL                    ; R < D : un rang de moins
        push    HL
        sll     1,XIX
        rl      1,XDE                   ; (retenue = 65e bit de R)
        j       _dv_go
_dv_ok:
        rcf
_dv_go:
        ld      XHL,0
        ld      XIY,0
        ld      A,64
_dv_bit:
        j       c,_dv_sub
        cp      XDE,XBC
        j       ugt,_dv_sub
        j       ult,_dv_0
        cp      XIX,XIZ
        j       ult,_dv_0
_dv_sub:
        sub     XIX,XIZ
        sbc     XDE,XBC
        scf
        j       _dv_q
_dv_0:
        rcf
_dv_q:
        rl      1,XIY                   ; Q = Q << 1 | bit
        rl      1,XHL
        sll     1,XIX
        rl      1,XDE                   ; R <<= 1 (retenue = bit sorti)
        djnz    A,_dv_bit
        ld      W,0                     ; bit de garde
        j       c,_dv_g1
        cp      XDE,XBC
        j       ugt,_dv_g1
        j       ult,_dv_g0
        cp      XIX,XIZ
        j       ult,_dv_g0
_dv_g1:
        sub     XIX,XIZ
        sbc     XDE,XBC
        ld      W,0x80
_dv_g0:
        or      XIX,XDE                 ; reste nul ?
        scc     nz,BC                   ; BC = 1 si collant
        ld      XDE,XHL                 ; mantisse = Q
        ld      XIX,XIY
        ld      XHL,0
        bit     7,W
        j       z,_dv_ng
        ld      XHL,0x80000000          ; garde
_dv_ng:
        or      L,C
        pop     BC
        ld      IY,BC                   ; exposant
        pop     BC
        ld      QIY,BC                  ; bit 31 : signe
        j       _ax_fin
_dv_max:
        j       _ax_max
_dvb_zero:
_dva_zero:
        ld      XHL,0                   ; +0
        ld      (XWA),XHL
        ld      (XWA+0x4),XHL
        ld      (XWA+0x8),HL
        pop     XIZ
        ret
_dvb_gen:
_dva_gen:
        pop     XIZ
        ld      HL,0x0302
        jp      __ngf_binop

        end
