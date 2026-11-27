; flottant_d.asm - double précision en registres : add, sub, mul, div.
; Bibliothèque NgpCraft, écrite de zéro. Même comportement que le noyau générique
; (flottant_noyau.asm) : pas de valeurs spéciales, dénormaux = 0, dépassement = +/-MAX,
; résultat trop petit = +0, arrondi au plus proche moitié loin de zéro.
;
; Convention du compilateur : XWA = destination, XBC = a, XDE = b (pointeurs).
; XIZ est sauvé (XIX XIY libres, comme chez l'officielle) ; la destination attend sur la pile.
; Sortie commune _fd_fin : XDE:XIX = mantisse (bit fort en 20 de XDE), XHL = bits de
; garde (bit 31 = bit d'arrondi, bit 0 collant), IY = exposant biaisé (mot signé),
; bit 31 de XIY = signe.

        $MAXIMUM
        module  flottant_d
        public  ._fadd_d, ._fsub_d, ._fmul_d, ._fdiv_d, ._fld_dx

f_code  section code large align=2,2

; ----------------------------------------------------------------------- addition
._fsub_d:
        push    XIZ
        push    XWA
        ld      XIX,(XBC)
        ld      XIY,(XBC+0x4)
        ld      XIZ,(XDE)
        ld      XHL,(XDE+0x4)
        xor     XHL,0x80000000
        j       _da_go
._fadd_d:
        push    XIZ
        push    XWA
        ld      XIX,(XBC)
        ld      XIY,(XBC+0x4)
        ld      XIZ,(XDE)
        ld      XHL,(XDE+0x4)
_da_go:
        ld      XDE,XIY
        and     XDE,0x7FFFFFFF
        ld      XBC,XHL
        and     XBC,0x7FFFFFFF
        cp      XDE,XBC
        j       ugt,_da_ordre
        j       ult,_da_echange
        cp      XIX,XIZ
        j       uge,_da_ordre
_da_echange:
        ld      XWA,XDE
        ld      XDE,XBC
        ld      XBC,XWA
        ld      XWA,XIY
        ld      XIY,XHL
        ld      XHL,XWA
        ld      XWA,XIX
        ld      XIX,XIZ
        ld      XIZ,XWA
_da_ordre:                              ; a (le plus grand) : XIY brut, XIX ; XDE = |haut a|
        ld      WA,QDE                  ; b : XHL brut, XIZ ; XBC = |haut b|
        srl     4,WA                    ; ea
        j       z,_fd_zero              ; le plus grand est nul : les deux le sont
        xor     XHL,XIY                 ; bit 31 : soustraction effective
        ld      HL,QBC
        srl     4,HL                    ; eb
        j       z,_da_a                 ; le plus petit est nul : résultat = a
        ld      QWA,WA
        sub     WA,HL                   ; d = ea - eb (>= 0)
        cp      WA,55
        j       uge,_da_a               ; b sous la demi-unité : résultat = a
        ld      IY,QWA                  ; exposant ; le bit 31 de XIY reste le signe de a
        ld      HL,QHL
        ld      W,H                     ; W bit 7 : soustraction effective
        and     XDE,0xFFFFF
        or      XDE,0x100000            ; ma
        and     XBC,0xFFFFF
        or      XBC,0x100000            ; mb
        ld      XHL,0                   ; garde
        cp      A,32
        j       ult,_da_16
        ld      XHL,XIZ
        ld      XIZ,XBC
        ld      XBC,0
        sub     A,32
_da_16:
        cp      A,16
        j       ult,_da_bits
        cp      HL,0
        ld      HL,QHL
        j       z,_da_16b
        set     0,L
_da_16b:
        ld      QHL,IZ
        ld      IZ,QIZ
        ld      QIZ,BC
        ld      BC,QBC
        ld      QBC,0
        sub     A,16
_da_bits:
        cp      A,0
        j       z,_da_op
_da_bit:
        srl     1,XBC
        rr      1,XIZ
        rr      1,XHL
        j       nc,_da_b2
        set     0,L
_da_b2:
        djnz    A,_da_bit
_da_op:
        bit     7,W
        j       nz,_da_sous
        add     XIX,XIZ
        adc     XDE,XBC
        cp      XDE,0x200000
        j       ult,_fd_fin
        srl     1,XDE                   ; retenue : un rang de plus
        rr      1,XIX
        rr      1,XHL
        j       nc,_da_c2
        set     0,L
_da_c2:
        inc     1,IY
        j       _fd_fin
_da_sous:
        ld      XWA,0
        sub     XWA,XHL
        ld      XHL,XWA
        sbc     XIX,XIZ
        sbc     XDE,XBC
        cp      XDE,0x100000
        j       uge,_fd_fin
        cp      XDE,0x80000
        j       ult,_da_norm
        sll     1,XHL                   ; un rang de moins
        rl      1,XIX
        rl      1,XDE
        dec     1,IY
        j       _fd_fin
_da_norm:                               ; grosse annulation (d <= 1)
        cp      XDE,0
        j       nz,_da_n1
        cp      XIX,0
        j       nz,_da_n0
        cp      XHL,0
        j       z,_fd_zero
_da_n0:
        ld      XDE,XIX
        ld      XIX,XHL
        ld      XHL,0
        sub     IY,32
        cp      XDE,0
        j       z,_da_n0
_da_n1:
        cp      XDE,0x100000
        j       uge,_da_n2
        sll     1,XHL
        rl      1,XIX
        rl      1,XDE
        dec     1,IY
        j       _da_n1
_da_n2:
        cp      XDE,0x200000
        j       ult,_fd_fin
        srl     1,XDE
        rr      1,XIX
        rr      1,XHL
        j       nc,_da_n3
        set     0,L
_da_n3:
        inc     1,IY
        j       _da_n2
_da_a:                                  ; résultat = a, copié tel quel
        cp      XDE,0x7FF00000
        j       uge,_fd_max             ; exposant maximal : ramené à +/-MAX
        pop     XWA
        ld      (XWA),XIX
        ld      (XWA+0x4),XIY
        pop     XIZ
        ret

; ----------------------------------------------------------------------- multiplication
; Produit des mantisses 53 x 53 bits par colonnes de mots de 16 bits (a0..a3 x b0..b3).
; Accumulateur : XIX (32 bits) + IY (retenues). Mots p3 p4 gardés dans XIZ, p5 p6 à la fin.
; Seul le bit de garde décide de l'arrondi (moitié loin de zéro) : pas de bit collant.
._fmul_d:
        push    XIZ
        push    XWA
        ld      XWA,XDE                 ; pointeur de b
        ld      XDE,(XBC+0x4)           ; a haut
        ld      XBC,(XBC)               ; a bas
        ld      XIY,(XWA+0x4)           ; b haut
        ld      XIZ,XDE
        xor     XIZ,XIY                 ; bit 31 : signe
        ld      HL,QDE
        and     HL,0x7FF0
        j       z,_fd_zero
        srl     4,HL                    ; ea
        ld      IX,QIY
        and     IX,0x7FF0
        j       z,_fd_zero
        srl     4,IX                    ; eb
        add     HL,IX
        sub     HL,1023
        ld      IZ,HL
        push    XIZ                     ; signe + exposant
        and     XDE,0xFFFFF
        or      XDE,0x100000            ; a3 a2 = QDE DE, a1 a0 = QBC BC
        ld      HL,QIY
        and     HL,0xF
        or      HL,0x10
        ld      QIY,HL                  ; b3 ; b2 b1 b0 lus en mémoire
        ld      IY,0
        ; colonne 0
        ld      HL,(XWA)
        mul     XHL,BC
        ld      IX,QHL
        ld      QIX,0
        ; colonne 1
        ld      HL,(XWA+0x2)
        mul     XHL,BC
        add     XIX,XHL
        j       nc,_dm_11
        inc     1,IY
_dm_11:
        ld      HL,(XWA)
        mul     XHL,QBC
        add     XIX,XHL
        j       nc,_dm_12
        inc     1,IY
_dm_12:
        ld      IX,QIX
        ld      QIX,IY
        ld      IY,0
        ; colonne 2
        ld      HL,(XWA+0x4)
        mul     XHL,BC
        add     XIX,XHL
        j       nc,_dm_21
        inc     1,IY
_dm_21:
        ld      HL,(XWA+0x2)
        mul     XHL,QBC
        add     XIX,XHL
        j       nc,_dm_22
        inc     1,IY
_dm_22:
        ld      HL,(XWA)
        mul     XHL,DE
        add     XIX,XHL
        j       nc,_dm_23
        inc     1,IY
_dm_23:
        ld      IX,QIX
        ld      QIX,IY
        ld      IY,0
        ; colonne 3
        ld      HL,QIY
        mul     XHL,BC
        add     XIX,XHL
        j       nc,_dm_31
        inc     1,IY
_dm_31:
        ld      HL,(XWA+0x4)
        mul     XHL,QBC
        add     XIX,XHL
        j       nc,_dm_32
        inc     1,IY
_dm_32:
        ld      HL,(XWA+0x2)
        mul     XHL,DE
        add     XIX,XHL
        j       nc,_dm_33
        inc     1,IY
_dm_33:
        ld      HL,(XWA)
        mul     XHL,QDE
        add     XIX,XHL
        j       nc,_dm_34
        inc     1,IY
_dm_34:
        ld      IZ,IX                   ; p3
        ld      IX,QIX
        ld      QIX,IY
        ld      IY,0
        ; colonne 4
        ld      HL,QIY
        mul     XHL,QBC
        add     XIX,XHL
        j       nc,_dm_41
        inc     1,IY
_dm_41:
        ld      HL,(XWA+0x4)
        mul     XHL,DE
        add     XIX,XHL
        j       nc,_dm_42
        inc     1,IY
_dm_42:
        ld      HL,(XWA+0x2)
        mul     XHL,QDE
        add     XIX,XHL
        j       nc,_dm_43
        inc     1,IY
_dm_43:
        ld      QIZ,IX                  ; p4
        ld      IX,QIX
        ld      QIX,IY
        ld      IY,0
        ; colonne 5
        ld      HL,QIY
        mul     XHL,DE
        add     XIX,XHL
        j       nc,_dm_51
        inc     1,IY
_dm_51:
        ld      HL,(XWA+0x4)
        mul     XHL,QDE
        add     XIX,XHL
        j       nc,_dm_52
        inc     1,IY
_dm_52:
        ld      WA,IX                   ; p5
        ld      IX,QIX
        ld      QIX,IY
        ; colonne 6
        ld      HL,QIY
        mul     XHL,QDE
        add     XIX,XHL                 ; IX = p6
        ld      QWA,IX                  ; XWA = p6 p5 (bits 80..111), XIZ = p4 p3
        pop     XIY                     ; signe + exposant
        cp      XWA,0x2000000
        j       ult,_dm_4
        inc     1,IY                    ; produit >= 2 : bit fort 105
        ld      HL,IZ
        sll     11,HL
        ld      QHL,HL                  ; garde = bit 52
        ld      XDE,XWA
        srl     5,XDE
        ld      XIX,XIZ
        srl     5,XIX
        ld      QWA,WA
        ld      WA,0
        sll     11,XWA
        or      XIX,XWA
        j       _fd_fin
_dm_4:
        ld      HL,IZ
        sll     12,HL
        ld      QHL,HL                  ; garde = bit 51
        ld      XDE,XWA
        srl     4,XDE
        ld      XIX,XIZ
        srl     4,XIX
        ld      QWA,WA
        ld      WA,0
        sll     12,XWA
        or      XIX,XWA
        j       _fd_fin

; ----------------------------------------------------------------------- division
; Division restaurante bit à bit : 53 bits de quotient + 1 bit de garde.
; Division par zéro : +/-MAX du signe de a (0 / 0 = +MAX) ; 0 / b = +0.
._fdiv_d:
        push    XIZ
        push    XWA
        ld      XIX,(XBC)               ; a bas
        ld      XWA,(XBC+0x4)           ; a haut
        ld      XIZ,(XDE)               ; b bas
        ld      XBC,(XDE+0x4)           ; b haut
        ld      HL,QBC
        and     HL,0x7FF0
        j       z,_dd_par_zero
        ld      XIY,XWA
        xor     XIY,XBC                 ; bit 31 : signe
        ld      DE,QWA
        and     DE,0x7FF0
        j       z,_fd_zero
        srl     4,DE                    ; ea
        srl     4,HL                    ; eb
        sub     DE,HL
        add     DE,1023
        ld      IY,DE
        ld      XDE,XWA
        and     XDE,0xFFFFF
        or      XDE,0x100000            ; R = XDE:XIX
        and     XBC,0xFFFFF
        or      XBC,0x100000            ; D = XBC:XIZ
        cp      XDE,XBC
        j       ugt,_dd_ok
        j       ult,_dd_dec
        cp      XIX,XIZ
        j       uge,_dd_ok
_dd_dec:
        sll     1,XIX                   ; R < D : un rang de moins
        rl      1,XDE
        dec     1,IY
_dd_ok:
        push    XIY                     ; signe + exposant
        ld      XHL,0
        ld      XIY,0                   ; Q = XHL:XIY
        ld      A,54
_dd_bit:
        sll     1,XIY
        rl      1,XHL
        cp      XDE,XBC
        j       ugt,_dd_sub
        j       ult,_dd_0
        cp      XIX,XIZ
        j       ult,_dd_0
_dd_sub:
        sub     XIX,XIZ
        sbc     XDE,XBC
        inc     1,XIY
_dd_0:
        sll     1,XIX
        rl      1,XDE
        djnz    A,_dd_bit
        ld      XDE,XHL                 ; 54 bits : bit fort en 21 de XHL
        ld      XIX,XIY
        srl     1,XDE
        rr      1,XIX                   ; retenue = bit de garde
        ld      XHL,0
        rr      1,XHL
        pop     XIY
        j       _fd_fin
_dd_par_zero:
        ld      DE,QWA
        and     DE,0x7FF0
        j       z,_dd_pz0
        ld      XIY,XWA                 ; signe de a
        j       _fd_max
_dd_pz0:
        ld      XIY,0                   ; 0 / 0 = +MAX
        j       _fd_max

; ----------------------------------------------------------------------- double <- long double
._fld_dx:
        ld      XHL,(XBC+0x4)
        cp      XHL,0
        j       lt,_dx_ok               ; bit entier présent
        j       nz,_dx_gen
        ld      XHL,(XBC)
        cp      XHL,0
        j       nz,_dx_gen
        ld      (XWA),XHL               ; mantisse nulle : +0
        ld      (XWA+0x4),XHL
        ret
_dx_gen:                                ; non normalisé : normaliser sur place
        push    XIZ
        push    XWA
        ld      XDE,(XBC+0x4)           ; haut (bit entier à 0)
        ld      XIX,(XBC)
        ld      HL,(XBC+0x8)
        ld      QIY,HL                  ; bit 31 : signe
        and     HL,0x7FFF
        j       z,_fd_zero              ; exposant nul : zéro
        ld      IY,HL
        cp      XDE,0
        j       nz,_dx_n1
        ld      XDE,XIX                 ; haut nul : 32 bits d'un coup
        ld      XIX,0
        sub     IY,32
_dx_n1:
        ld      BC,QDE
        cp      BC,0
        j       nz,_dx_n2
        ld      QDE,DE                 ; 16 bits d'un coup
        ld      DE,QIX
        ld      QIX,IX
        ld      IX,0
        sub     IY,16
        ld      BC,QDE
_dx_n2:
        bs1b    A,BC
        xor     A,15                    ; rang manquant (0..15)
        j       z,_dx_n3
        ld      W,A
        sll     A,XDE
        ld      BC,QIX
        sll     A,XIX
        ld      A,16
        sub     A,W
        srl     A,BC
        or      DE,BC
        ld      A,W
        extz    WA
        sub     IY,WA
_dx_n3:
        sub     IY,15360                ; 16383 - 1023 (exposant <= 0 : _fd_fin rend +0)
        j       _dx_e
_dx_ok:
        push    XIZ
        push    XWA
        ld      XDE,XHL
        ld      XIX,(XBC)
        ld      HL,(XBC+0x8)
        ld      QIY,HL                  ; bit 31 : signe
        and     HL,0x7FFF
        j       z,_fd_zero
        sub     HL,15360                ; 16383 - 1023
        ld      IY,HL
_dx_e:
        ld      HL,IX
        sll     5,HL
        ld      QHL,HL                  ; garde = bit 10 de la mantisse basse
        srl     11,XIX
        ld      WA,DE
        sll     5,WA
        ld      QWA,WA
        ld      WA,0
        or      XIX,XWA                 ; bas = (bas >> 11) | (haut << 21)
        srl     11,XDE
        j       _fd_fin

; ----------------------------------------------------------------------- sortie commune
_fd_fin:
        cp      XHL,0
        j       ge,_fd_r
        add     XIX,1                   ; moitié loin de zéro
        adc     XDE,0
        cp      XDE,0x200000
        j       ult,_fd_r
        srl     1,XDE
        inc     1,IY
_fd_r:
        cp      IY,2047
        j       ge,_fd_max
        cp      IY,1
        j       lt,_fd_zero
        and     XDE,0xFFFFF
        ld      WA,IY
        sll     4,WA
        ld      QWA,WA
        ld      WA,0
        or      XDE,XWA
_fd_signe:
        ld      WA,QIY
        and     WA,0x8000
        ld      QWA,WA
        ld      WA,0
        or      XDE,XWA
        pop     XWA
        ld      (XWA),XIX
        ld      (XWA+0x4),XDE
        pop     XIZ
        ret
_fd_max:
        ld      XIX,0xFFFFFFFF
        ld      XDE,0x7FEFFFFF
        j       _fd_signe
_fd_zero:
        pop     XWA
        ld      XBC,0
        ld      (XWA),XBC
        ld      (XWA+0x4),XBC
        pop     XIZ
        ret

        end
