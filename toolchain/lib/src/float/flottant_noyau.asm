; flottant_noyau.asm - noyau des flottants de la bibliothèque NgpCraft (écrit de zéro).
;
; Formats (ceux du compilateur) : f = IEEE simple (4 o.), d = IEEE double (8 o.),
; x = étendu 80 bits à bit entier explicite (10 o.). Types : 0 = f, 1 = d, 2 = x,
; 3 = long, 4 = unsigned long.
;
; Comportement (celui du kit d'origine, relevé en boîte noire) :
;   - aucune valeur spéciale : exposant nul = zéro (dénormaux compris), exposant maximal
;     = exposant ordinaire (ni infini ni NaN) ;
;   - résultat trop grand : +/- le plus grand nombre fini ; trop petit : +0 ; zéro : +0 ;
;     division par zéro : le plus grand nombre fini (signe du dividende) ;
;   - arrondi au plus proche, moitié LOIN DE ZÉRO pour f et d, moitié au PAIR pour x ;
;   - calcul exact avant l'arrondi (bits de garde + bit collant).
;
; Représentation interne U (16 octets) : +0 M0, +4 M1, +8 M2 (mantisse de 96 bits,
; normalisée : bit 31 de M2 à 1 ; valeur = M * 2^(E - 95)), +12 E (mot signé, exposant
; non biaisé), +14 signe (0x00 / 0x80), +15 zéro (1 = la valeur est nulle).
;
; Cadre des points d'entrée (XIX) : +0 Ua, +16 Ub, +32 Ur, +48 P (produit 128 bits),
; +64 destination, +68 a, +72 b (+74 : taille du morceau de quotient), +76 type
; (destination pour les conversions : +77), +77 opération, +78 compteur.

        $MAXIMUM
        module  flottant_noyau
        public  __ngf_binop, __ngf_conv, __ngf_cmp

CADRE   equ     0x50

f_const section romdata large align=2,2
; masques de résultat par code de comparaison (1 = <, 2 = ==, 4 = >) ;
; codes du compilateur : 0 <=, 1 <, 2 >=, 3 >, 4 ==, 5 !=
_ngf_masques:
        db      3,1,6,4,2,5

f_code  section code large align=2,2

; ======================================================================================
; __ngf_binop : XWA = destination, XBC = a, XDE = b, H = opération (0 add, 1 sub, 2 mul,
;               3 div), L = type (0..2). XIX, XIY, XIZ rendus intacts.
; ======================================================================================
__ngf_binop:
        push    XIZ
        lda     XSP,XSP-CADRE
        ld      XIX,XSP
        ld      (XIX+0x40),XWA
        ld      (XIX+0x44),XBC
        ld      (XIX+0x48),XDE
        ld      (XIX+0x4C),HL
        ld      XHL,(XIX+0x44)
        ld      XIY,XIX
        ld      C,(XIX+0x4C)
        cal     _ngf_unpack
        ld      XHL,(XIX+0x48)
        lda     XIY,XIX+0x10
        ld      C,(XIX+0x4C)
        cal     _ngf_unpack
        ld      A,(XIX+0x4D)
        cp      A,2
        j       z,_bo_mul
        cp      A,3
        j       z,_bo_div
        cp      A,1
        j       nz,_bo_add
        ld      A,(XIX+0x1E)
        xor     A,0x80
        ld      (XIX+0x1E),A            ; a - b = a + (-b)
_bo_add:
        cal     _ngf_add
        j       _bo_pack
_bo_mul:
        cal     _ngf_mul
        j       _bo_pack
_bo_div:
        cal     _ngf_div
_bo_pack:
        lda     XIY,XIX+0x20
        ld      XHL,(XIX+0x40)
        ld      C,(XIX+0x4C)
        cal     _ngf_pack
        lda     XSP,XSP+CADRE
        pop     XIZ
        ret

; ======================================================================================
; __ngf_conv : XWA = destination, XBC = source, H = type destination, L = type source.
; ======================================================================================
__ngf_conv:
        push    XIZ
        lda     XSP,XSP-CADRE
        ld      XIX,XSP
        ld      (XIX+0x40),XWA
        ld      (XIX+0x4C),HL
        ld      XHL,XBC
        lda     XIY,XIX+0x20
        ld      C,(XIX+0x4C)
        cp      C,3
        j       uge,_cv_entier
        cal     _ngf_unpack
        j       _cv_dest
_cv_entier:
        cal     _ngf_depuis_entier
_cv_dest:
        lda     XIY,XIX+0x20
        ld      XHL,(XIX+0x40)
        ld      C,(XIX+0x4D)
        cp      C,3
        j       uge,_cv_vers_entier
        cal     _ngf_pack
        j       _cv_fin
_cv_vers_entier:
        cal     _ngf_vers_entier
_cv_fin:
        lda     XSP,XSP+CADRE
        pop     XIZ
        ret

; ======================================================================================
; __ngf_cmp : comparaison sur les bits bruts (signe-grandeur : -0 < +0).
;   XWA = a, XBC = b, DE = code, L = taille (4, 8, 10) -> HL = 0 / 1.
; ======================================================================================
__ngf_cmp:
        push    DE
        ld      XIX,XWA
        ld      XIY,XBC
        ld      H,0
        dec     1,HL
        extz    XHL                     ; indice de l'octet de poids fort
        add     XIX,XHL
        add     XIY,XHL
        inc     1,HL                    ; nombre d'octets
        ld      B,(XIX)
        ld      C,(XIY)
        ld      A,B
        xor     A,C
        bit     7,A
        j       z,_cmp_octet
        ld      A,1                     ; signes différents : le négatif est le plus petit
        bit     7,B
        j       nz,_cmp_code
        ld      A,4
        j       _cmp_code
_cmp_octet:
        ld      E,(XIX)
        cp      E,(XIY)
        j       nz,_cmp_diff
        dec     1,XIX
        dec     1,XIY
        djnz    HL,_cmp_octet
        ld      A,2                     ; égaux
        j       _cmp_code
_cmp_diff:
        ld      A,1                     ; |a| < |b|
        j       ult,_cmp_signe
        ld      A,4                     ; |a| > |b|
_cmp_signe:
        bit     7,B
        j       z,_cmp_code
        xor     A,5                     ; négatifs : ordre inverse
_cmp_code:
        pop     DE
        lda     XHL,_ngf_masques
        ld      C,(XHL+E)
        and     C,A
        ld      HL,0
        j       z,_cmp_fin
        ld      HL,1
_cmp_fin:
        ret

; ======================================================================================
; _ngf_unpack : XHL = valeur en mémoire, C = type (0..2), XIY = U à remplir.
; ======================================================================================
_ngf_unpack:
        ld      XWA,0
        ld      (XIY+0x0),XWA
        ld      (XIY+0x4),XWA
        ld      (XIY+0x8),XWA
        ld      (XIY+0xC),XWA           ; E = 0, signe +, non nul
        cp      C,1
        j       z,_up_d
        j       ugt,_up_x
        ld      XDE,(XHL)               ; --- f
        cp      XDE,0
        j       ge,_upf_pos
        ld      A,0x80
        ld      (XIY+0xE),A
_upf_pos:
        ld      XWA,XDE
        sll     1,XWA
        ld      HL,QWA
        ld      L,H
        ld      H,0                     ; exposant (8 bits)
        cp      HL,0
        j       z,_up_zero
        sub     HL,127
        ld      (XIY+0xC),HL
        sll     8,XDE
        or      XDE,0x80000000
        ld      (XIY+0x8),XDE
        ret
_up_d:
        ld      XBC,(XHL+0x4)
        ld      XDE,(XHL)
        cp      XBC,0
        j       ge,_upd_pos
        ld      A,0x80
        ld      (XIY+0xE),A
_upd_pos:
        ld      XWA,XBC
        sll     1,XWA
        ld      HL,QWA
        srl     5,HL                    ; exposant (11 bits)
        cp      HL,0
        j       z,_up_zero
        sub     HL,1023
        ld      (XIY+0xC),HL
        and     XBC,0xFFFFF
        or      XBC,0x100000
        sll     11,XBC
        ld      XWA,XDE
        srl     15,XWA
        srl     6,XWA
        or      XBC,XWA
        ld      (XIY+0x8),XBC
        sll     11,XDE
        ld      (XIY+0x4),XDE
        ret
_up_x:
        ld      XDE,(XHL)
        ld      XBC,(XHL+0x4)
        ld      WA,(XHL+0x8)
        bit     7,W
        j       z,_upx_pos
        ld      L,0x80
        ld      (XIY+0xE),L
_upx_pos:
        and     WA,0x7FFF
        cp      WA,0
        j       z,_up_zero
        sub     WA,16383
        ld      HL,WA
        ld      XWA,XBC
        ld      XBC,XDE
        ld      XDE,0                   ; M2:M1:M0
        cp      XWA,0
        j       nz,_upx_norm
        cp      XBC,0
        j       z,_up_zero              ; mantisse nulle
_upx_norm:
        cal     _ngf_normreg            ; bit entier à 0 (« non normalisé ») : normaliser
        ld      (XIY+0x8),XWA
        ld      (XIY+0x4),XBC
        ld      (XIY+0x0),XDE
        ld      (XIY+0xC),HL
        ret
_up_zero:
        ld      XWA,0
        ld      (XIY+0x8),XWA
        ld      (XIY+0xC),WA            ; E = 0 (le signe reste : a / -0)
        ld      A,1
        ld      (XIY+0xF),A
        ret

; ======================================================================================
; _ngf_normreg : XWA:XBC:XDE (non nul) normalisé (bit 31 de XWA à 1), HL = exposant.
; ======================================================================================
_ngf_normreg:
        cp      XWA,0
        j       nz,_nr_16
        ld      XWA,XBC
        ld      XBC,XDE
        ld      XDE,0
        sub     HL,32
        j       _ngf_normreg
_nr_16:
        cp      XWA,0x10000
        j       uge,_nr_bits
        ld      QWA,WA
        ld      WA,QBC
        ld      QBC,BC
        ld      BC,QDE
        ld      QDE,DE
        ld      DE,0
        sub     HL,16
_nr_bits:
        cp      XWA,0
        ret     lt
        sll     1,XDE
        rl      1,XBC
        rl      1,XWA
        dec     1,HL
        j       _nr_bits

; ======================================================================================
; _ngf_shr : XWA:XBC:XDE décalé à droite de (XIX+0x4E) bits ; les bits perdus sont
;            gardés dans le bit 0 de XDE (bit collant).
; ======================================================================================
_ngf_shr:
        ld      HL,(XIX+0x4E)
        cp      HL,96
        j       ult,_shr_32
        ld      XWA,0                   ; tout part : il ne reste que le bit collant
        ld      XBC,0
        ld      XDE,1
        ret
_shr_32:
        cp      HL,32
        j       ult,_shr_16
        cp      XDE,0
        ld      XDE,XBC
        ld      XBC,XWA
        ld      XWA,0
        j       z,_shr_32b
        set     0,E
_shr_32b:
        sub     HL,32
        j       _shr_32
_shr_16:
        cp      HL,16
        j       ult,_shr_bits
        cp      DE,0
        push    SR
        ld      DE,QDE
        ld      QDE,BC
        ld      BC,QBC
        ld      QBC,WA
        ld      WA,QWA
        extz    XWA
        pop     SR
        j       z,_shr_16b
        set     0,E
_shr_16b:
        sub     HL,16
_shr_bits:
        cp      HL,0
        ret     z
_shr_b:
        srl     1,XWA
        rr      1,XBC
        rr      1,XDE
        j       nc,_shr_b2
        set     0,E
_shr_b2:
        djnz    HL,_shr_b
        ret

; ======================================================================================
; _ngf_add : Ur = Ua + Ub (valeurs signées), exact puis rangé avec le bit collant.
; ======================================================================================
_ngf_add:
        ld      A,(XIX+0x1F)
        cp      A,0
        j       nz,_add_copie_a
        ld      A,(XIX+0x0F)
        cp      A,0
        j       nz,_add_copie_b
        ld      XIY,XIX                 ; XIY = a, XIZ = b
        lda     XIZ,XIX+0x10
        ld      WA,(XIY+0xC)
        cp      WA,(XIZ+0xC)
        j       gt,_add_ordre
        j       lt,_add_echange
        ld      XWA,(XIY+0x8)
        cp      XWA,(XIZ+0x8)
        j       ugt,_add_ordre
        j       ult,_add_echange
        ld      XWA,(XIY+0x4)
        cp      XWA,(XIZ+0x4)
        j       uge,_add_ordre
_add_echange:
        push    XIY
        ld      XIY,XIZ
        pop     XIZ
_add_ordre:                             ; |XIY| >= |XIZ|
        ld      WA,(XIY+0xC)
        sub     WA,(XIZ+0xC)
        ld      (XIX+0x4E),WA
        ld      XWA,(XIZ+0x8)
        ld      XBC,(XIZ+0x4)
        ld      XDE,(XIZ+0x0)
        cal     _ngf_shr
        ld      L,(XIY+0xE)
        cp      L,(XIZ+0xE)
        j       nz,_add_soustr
        add     XDE,(XIY+0x0)
        adc     XBC,(XIY+0x4)
        adc     XWA,(XIY+0x8)
        ld      HL,(XIY+0xC)
        j       nc,_add_range
        rr      1,XWA                   ; retenue réinjectée en bit 31
        rr      1,XBC
        rr      1,XDE
        j       nc,_add_r2
        set     0,E
_add_r2:
        inc     1,HL
        j       _add_range
_add_soustr:
        ld      (XIX+0x20),XDE
        ld      (XIX+0x24),XBC
        ld      (XIX+0x28),XWA
        ld      XDE,(XIY+0x0)
        ld      XBC,(XIY+0x4)
        ld      XWA,(XIY+0x8)
        sub     XDE,(XIX+0x20)
        sbc     XBC,(XIX+0x24)
        sbc     XWA,(XIX+0x28)
        ld      HL,(XIY+0xC)
        cp      XWA,0
        j       nz,_add_norm
        cp      XBC,0
        j       nz,_add_norm
        cp      XDE,0
        j       z,_add_zero
_add_norm:
        cal     _ngf_normreg
_add_range:
        ld      (XIX+0x20),XDE
        ld      (XIX+0x24),XBC
        ld      (XIX+0x28),XWA
        ld      (XIX+0x2C),HL
        ld      A,(XIY+0xE)
        ld      (XIX+0x2E),A
        ld      A,0
        ld      (XIX+0x2F),A
        ret
_add_zero:
        ld      HL,0x0100
        ld      (XIX+0x2E),HL           ; signe +, zéro
        ret
_add_copie_a:
        ld      XHL,XIX
        j       _add_copie
_add_copie_b:
        lda     XHL,XIX+0x10
_add_copie:
        lda     XDE,XIX+0x20
        ld      BC,16
        ldir    (XDE+),(XHL+)
        ret

; ======================================================================================
; _ngf_mul32 : XWA * XBC -> XHL (32 bits hauts) : XDE (32 bits bas), non signé.
; ======================================================================================
_ngf_mul32:
        ld      HL,WA
        mul     XHL,BC                  ; aL * bL
        ld      XDE,XHL
        ld      HL,QWA
        mul     XHL,BC                  ; aH * bL
        push    XHL
        ld      HL,WA
        mul     XHL,QBC                 ; aL * bH
        push    XHL
        ld      HL,QWA
        mul     XHL,QBC                 ; aH * bH
        pop     XWA
        pop     XBC
        add     XWA,XBC                 ; somme croisée (33 bits)
        j       nc,_m32_1
        add     XHL,0x10000
_m32_1:
        push    XWA                     ; croisée : (XSP) bas, (XSP+2) haut
        push    XDE                     ; bas : (XSP) bas, (XSP+2) haut
        ld      WA,(XSP+0x6)
        extz    XWA
        ld      XBC,XWA
        ld      WA,(XSP+0x4)
        add     (XSP+0x2),WA
        adc     XHL,XBC
        pop     XDE
        inc     0x4,XSP
        ret

; ======================================================================================
; _ngf_mul : Ur = Ua * Ub (mantisses de 64 bits -> produit de 128 bits, haut gardé +
;            bit collant).
; ======================================================================================
_ngf_mul:
        ld      A,(XIX+0x0F)
        or      A,(XIX+0x1F)
        j       nz,_res_zero
        ld      A,(XIX+0x0E)
        xor     A,(XIX+0x1E)
        ld      (XIX+0x2E),A
        ld      A,0
        ld      (XIX+0x2F),A
        ld      WA,(XIX+0x0C)
        add     WA,(XIX+0x1C)
        j       nov,_mul_e
        ld      WA,0x7FFF               ; exposant hors mot : saturé (le rangement suit)
        bit     7,(XIX+0x0D)
        j       z,_mul_e
        ld      WA,0x8001
_mul_e:
        ld      (XIX+0x2C),WA
        ld      XWA,(XIX+0x08)          ; A1 * B1
        ld      XBC,(XIX+0x18)
        cal     _ngf_mul32
        ld      (XIX+0x3C),XHL
        ld      (XIX+0x38),XDE
        ld      XWA,0
        ld      (XIX+0x34),XWA
        ld      (XIX+0x30),XWA
        ld      XWA,(XIX+0x04)          ; A0 * B1
        cp      XWA,0
        j       z,_mul_b0
        ld      XBC,(XIX+0x18)
        cal     _ngf_mul32
        add     (XIX+0x34),XDE
        adc     (XIX+0x38),XHL
        ld      XWA,0
        adc     (XIX+0x3C),XWA
_mul_b0:
        ld      XBC,(XIX+0x14)          ; A1 * B0
        cp      XBC,0
        j       z,_mul_norm
        ld      XWA,(XIX+0x08)
        cal     _ngf_mul32
        add     (XIX+0x34),XDE
        adc     (XIX+0x38),XHL
        ld      XWA,0
        adc     (XIX+0x3C),XWA
        ld      XWA,(XIX+0x04)          ; A0 * B0
        cp      XWA,0
        j       z,_mul_norm
        ld      XBC,(XIX+0x14)
        cal     _ngf_mul32
        add     (XIX+0x30),XDE
        adc     (XIX+0x34),XHL
        ld      XWA,0
        adc     (XIX+0x38),XWA
        adc     (XIX+0x3C),XWA
_mul_norm:
        ld      XWA,(XIX+0x3C)
        ld      XBC,(XIX+0x38)
        ld      XDE,(XIX+0x34)
        ld      XHL,(XIX+0x30)
        cp      XWA,0
        j       lt,_mul_haut            ; produit >= 2 : bit 127
        sll     1,XHL
        rl      1,XDE
        rl      1,XBC
        rl      1,XWA
        j       _mul_collant
_mul_haut:
        incw    1,(XIX+0x2C)
_mul_collant:
        cp      XHL,0
        j       z,_mul_range
        set     0,E
_mul_range:
        ld      (XIX+0x20),XDE
        ld      (XIX+0x24),XBC
        ld      (XIX+0x28),XWA
        ret
_res_zero:
        ld      HL,0x0100
        ld      (XIX+0x2E),HL           ; signe +, zéro
        ret

; ======================================================================================
; _ngf_div : Ur = Ua / Ub, division bit à bit : 26 / 55 / 66 bits de quotient (f / d / x :
;            précision + garde + arrondi), puis bit collant si le reste n'est pas nul.
; ======================================================================================
_ngf_div:
        ld      A,(XIX+0x1F)
        cp      A,0
        j       nz,_div_par_zero
        ld      A,(XIX+0x0F)
        cp      A,0
        j       nz,_res_zero
        ld      A,(XIX+0x0E)
        xor     A,(XIX+0x1E)
        ld      (XIX+0x2E),A
        ld      A,0
        ld      (XIX+0x2F),A
        ld      WA,(XIX+0x0C)
        sub     WA,(XIX+0x1C)
        j       nov,_div_e
        ld      WA,0x7FFF
        bit     7,(XIX+0x0D)
        j       z,_div_e
        ld      WA,0x8001
_div_e:
        ld      (XIX+0x2C),WA
        ld      XWA,0
        ld      (XIX+0x20),XWA
        ld      (XIX+0x24),XWA
        ld      (XIX+0x28),XWA
        lda     XIY,XIX+0x28            ; prochain mot de quotient : M2, puis M1, puis M0
        ld      A,(XIX+0x4C)
        ld      HL,26
        cp      A,0
        j       z,_div_nb
        ld      HL,55
        cp      A,1
        j       z,_div_nb
        ld      HL,66
_div_nb:
        ld      (XIX+0x4E),HL
        ld      XBC,(XIX+0x08)          ; R = Ma (XBC:XDE), D = Mb (+0x18:+0x14)
        ld      XDE,(XIX+0x04)
        cp      XBC,(XIX+0x18)
        j       ugt,_div_sans
        j       ult,_div_avec
        cp      XDE,(XIX+0x14)
        j       uge,_div_sans
_div_avec:                              ; Ma < Mb : R <<= 1 (retenue = 65e bit)
        ld      WA,(XIX+0x2C)
        dec     1,WA
        ld      (XIX+0x2C),WA
        sll     1,XDE
        rl      1,XBC
        j       _div_morceau
_div_sans:
        rcf
_div_morceau:
        push    SR
        ld      HL,(XIX+0x4E)
        cp      HL,32
        j       ule,_div_k
        ld      HL,32
_div_k:
        ld      (XIX+0x4A),HL           ; taille de ce morceau
        ld      WA,(XIX+0x4E)
        sub     WA,HL
        ld      (XIX+0x4E),WA
        ld      XWA,0
        pop     SR
_div_bit:
        j       c,_div_sous             ; 65e bit : R >= D
        cp      XBC,(XIX+0x18)
        j       ugt,_div_sous
        j       ult,_div_zero
        cp      XDE,(XIX+0x14)
        j       ult,_div_zero
_div_sous:
        sub     XDE,(XIX+0x14)
        sbc     XBC,(XIX+0x18)
        sll     1,XWA
        set     0,A
        j       _div_dec
_div_zero:
        sll     1,XWA
_div_dec:
        sll     1,XDE
        rl      1,XBC                   ; retenue = 65e bit pour le tour suivant
        djnz    HL,_div_bit
        push    SR
        ld      HL,(XIX+0x4A)
        cp      HL,32
        j       z,_div_range
        neg     HL
        add     HL,32
_div_aligne:
        sll     1,XWA
        djnz    HL,_div_aligne
_div_range:
        ld      (XIY),XWA
        lda     XIY,XIY-0x4
        ld      HL,(XIX+0x4E)
        cp      HL,0
        j       z,_div_fin
        pop     SR
        j       _div_morceau
_div_fin:
        pop     SR
        j       c,_div_collant
        cp      XBC,0
        j       nz,_div_collant
        cp      XDE,0
        j       z,_div_ret
_div_collant:
        ld      A,(XIX+0x20)
        or      A,1
        ld      (XIX+0x20),A
_div_ret:
        ret
_div_par_zero:                          ; double : +/-MAX, signe de a (0 / 0 = +MAX)
        ld      A,(XIX+0x4C)                    ; long double : +0
        cp      A,2
        j       z,_res_zero
        ld      A,(XIX+0x0E)
        ld      L,(XIX+0x0F)
        cp      L,0
        j       z,_div_pz_s
        ld      A,0
_div_pz_s:
        ld      (XIX+0x2E),A
        ld      A,0
        ld      (XIX+0x2F),A
        ld      HL,0x7FFF
        ld      (XIX+0x2C),HL
        ld      XWA,0x80000000
        ld      (XIX+0x28),XWA
        ret

; ======================================================================================
; _ngf_pack : XIY = U, XHL = destination, C = type (0..2). Arrondi, saturation, zéro.
; ======================================================================================
_ngf_pack:
        cp      C,1
        j       z,_pk_d
        j       ugt,_pk_x
        ; ---------------------------------------------------------------- f
        ld      A,(XIY+0xF)
        cp      A,0
        j       nz,_pkf_zero
        ld      XBC,(XIY+0x8)
        ld      WA,(XIY+0xC)
        exts    XWA
        add     XBC,0x80                ; moitié loin de zéro (bit 7 = bit d'arrondi)
        j       nc,_pkf_1
        ld      XBC,0x80000000
        inc     1,XWA
_pkf_1:
        add     XWA,127
        cp      XWA,254
        j       gt,_pkf_max
        cp      XWA,1
        j       lt,_pkf_zero
        srl     8,XBC
        and     XBC,0x7FFFFF
        sll     15,XWA
        sll     8,XWA
        or      XBC,XWA
        bit     7,(XIY+0xE)
        j       z,_pkf_2
        or      XBC,0x80000000
_pkf_2:
        ld      (XHL),XBC
        ret
_pkf_max:
        ld      XBC,0x7F7FFFFF
        j       _pkf_signe
_pkf_zero:
        ld      XBC,0
        ld      (XHL),XBC
        ret
_pkf_signe:
        bit     7,(XIY+0xE)
        j       z,_pkf_2
        or      XBC,0x80000000
        j       _pkf_2
        ; ---------------------------------------------------------------- d
_pk_d:
        ld      A,(XIY+0xF)
        cp      A,0
        j       nz,_pkd_zero
        ld      XBC,(XIY+0x8)
        ld      XDE,(XIY+0x4)
        ld      WA,(XIY+0xC)
        exts    XWA
        add     XDE,0x400               ; moitié loin de zéro (bit 10 de M1)
        adc     XBC,0
        j       nc,_pkd_1
        ld      XBC,0x80000000
        ld      XDE,0
        inc     1,XWA
_pkd_1:
        add     XWA,1023
        cp      XWA,2046
        j       gt,_pkd_max
        cp      XWA,1
        j       lt,_pkd_zero
        srl     11,XDE
        push    XBC
        sll     15,XBC
        sll     6,XBC
        or      XDE,XBC                 ; bas = (M2 << 21) | (M1 >> 11)
        pop     XBC
        srl     11,XBC
        and     XBC,0xFFFFF
        sll     15,XWA
        sll     5,XWA
        or      XBC,XWA
        bit     7,(XIY+0xE)
        j       z,_pkd_2
        or      XBC,0x80000000
_pkd_2:
        ld      (XHL),XDE
        ld      (XHL+0x4),XBC
        ret
_pkd_max:
        ld      XDE,0xFFFFFFFF
        ld      XBC,0x7FEFFFFF
        bit     7,(XIY+0xE)
        j       z,_pkd_2
        or      XBC,0x80000000
        j       _pkd_2
_pkd_zero:
        ld      XBC,0
        ld      XDE,0
        j       _pkd_2
        ; ---------------------------------------------------------------- x
_pk_x:
        ld      A,(XIY+0xF)
        cp      A,0
        j       nz,_pkx_zero
        ld      XBC,(XIY+0x8)
        ld      XDE,(XIY+0x4)
        ld      WA,(XIY+0xC)
        exts    XWA
        bit     7,(XIY+0x3)             ; bit d'arrondi : bit 31 de M0
        j       z,_pkx_1
        push    XWA
        ld      XWA,(XIY+0x0)
        and     XWA,0x7FFFFFFF          ; bit collant
        pop     XWA
        j       nz,_pkx_haut
        bit     0,E                     ; égalité : au pair
        j       z,_pkx_1
_pkx_haut:
        add     XDE,1
        adc     XBC,0
        j       nc,_pkx_1
        ld      XBC,0x80000000
        inc     1,XWA
_pkx_1:
        add     XWA,16383
        cp      XWA,32766
        j       gt,_pkx_max
        cp      XWA,1
        j       lt,_pkx_zero
_pkx_signe:
        bit     7,(XIY+0xE)
        j       z,_pkx_2
        or      WA,0x8000
_pkx_2:
        ld      (XHL),XDE
        ld      (XHL+0x4),XBC
        ld      (XHL+0x8),WA
        ret
_pkx_max:
        ld      XDE,0xFFFFFFFF
        ld      XBC,0xFFFFFFFF
        ld      WA,0x7FFE
        j       _pkx_signe
_pkx_zero:
        ld      XDE,0
        ld      XBC,0
        ld      WA,0
        j       _pkx_2

; ======================================================================================
; _ngf_depuis_entier : XHL = entier 32 bits en mémoire, C = 3 (long) / 4 (non signé),
;                      XIY = U à remplir.
; ======================================================================================
_ngf_depuis_entier:
        ld      XWA,(XHL)
        ld      HL,0                    ; signe +, non nul
        ld      (XIY+0xE),HL
        cp      C,3
        j       nz,_de_pos
        cp      XWA,0
        j       ge,_de_pos
        ld      XBC,XWA
        ld      XWA,0
        sub     XWA,XBC
        ld      L,0x80
        ld      (XIY+0xE),L
_de_pos:
        cp      XWA,0
        j       z,_de_zero
        ld      XBC,0
        ld      XDE,0
        ld      HL,31
        cal     _ngf_normreg
        ld      (XIY+0x8),XWA
        ld      (XIY+0x4),XBC
        ld      (XIY+0x0),XDE
        ld      (XIY+0xC),HL
        ret
_de_zero:
        ld      HL,0x0100
        ld      (XIY+0xE),HL            ; signe +, zéro
        ret

; ======================================================================================
; _ngf_vers_entier : XIY = U, XHL = destination (32 bits). Troncature vers zéro ; hors
;                    de +/-2^32 : 0xFFFFFFFF ; entre 2^31 et 2^32 : valeur modulo 2^32.
; ======================================================================================
_ngf_vers_entier:
        ld      A,(XIY+0xF)
        cp      A,0
        j       nz,_ve_zero
        ld      WA,(XIY+0xC)
        cp      WA,0
        j       lt,_ve_zero
        cp      WA,32
        j       ge,_ve_max
        ld      XBC,(XIY+0x8)
        neg     WA
        add     WA,31                   ; décalage à droite = 31 - E
        cp      A,16
        j       ult,_ve_petit
        ld      BC,QBC
        extz    XBC
        sub     A,16
_ve_petit:
        cp      A,0
        j       z,_ve_signe
        srl     A,XBC
_ve_signe:
        bit     7,(XIY+0xE)
        j       z,_ve_range
        ld      XDE,XBC
        ld      XBC,0
        sub     XBC,XDE
_ve_range:
        ld      (XHL),XBC
        ret
_ve_zero:
        ld      XBC,0
        ld      (XHL),XBC
        ret
_ve_max:
        ld      XBC,0xFFFFFFFF
        ld      (XHL),XBC
        ret

        end
