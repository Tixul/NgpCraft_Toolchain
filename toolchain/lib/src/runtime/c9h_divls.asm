; c9h_divls.asm - C9H_divls : a / b signés : quotient tronqué vers zéro, signe = signe(a) xor signe(b).
; Aide 32 bits appelée par le code C compilé (convention Toshiba) : entrée XWA = a, XBC = b,
; sortie XHL ; XIX XIY XIZ intacts. Bibliothèque NgpCraft, écrite de zéro.
; Le cœur de division (division matérielle 32/16, ou estimation + correction pour b >= 2^16)
; est recopié ici plutôt qu'appelé : moins de pile (comme l'officielle : 0 à 6 octets).

        $MAXIMUM
        module  c9h_divls
        public  C9H_divls

f_code  section code large align=2,2

C9H_divls:
        ld      XHL,XWA
        xor     XHL,XBC
        ld      HL,QHL
        push    HL                      ; bit 15 = signe du quotient (2 octets)
        cp      XWA,0
        j       ge,_divls_apos
        ld      XHL,0
        sub     XHL,XWA
        ld      XWA,XHL
_divls_apos:
        cp      XBC,0
        j       ge,_divls_bpos
        ld      XHL,0
        sub     XHL,XBC
        ld      XBC,XHL
_divls_bpos:
        ; --- division non signée : XWA = a, XBC = b -> XWA = quotient, XHL = reste
        cp      XWA,XBC
        j       ult,_divls_apetit
        ld      DE,QBC
        cp      DE,0
        j       nz,_divls_grand
        cp      BC,0
        j       z,_divls_zero
        ld      DE,QWA                  ; aH
        cp      DE,BC
        j       uge,_divls_deux
        ld      XHL,XWA                 ; aH < b : le quotient tient sur 16 bits
        div     XHL,BC
        ld      WA,HL
        extz    XWA
        ld      HL,QHL
        extz    XHL
        j       _divls_fin
_divls_deux:
        ld      HL,DE
        extz    XHL
        div     XHL,BC                  ; HL = q haut, QHL = r1
        ld      DE,HL
        ld      HL,WA                   ; XHL = (r1 << 16) | aL
        div     XHL,BC                  ; HL = q bas, QHL = reste
        ld      WA,HL
        ld      QWA,DE
        ld      HL,QHL
        extz    XHL
        j       _divls_fin
_divls_apetit:
        ld      XHL,XWA
        ld      XWA,0
        j       _divls_fin
_divls_zero:
        ld      XWA,0xFFFFFFFF
        ld      XHL,0
        j       _divls_fin
_divls_grand:
        cp      XBC,0
        j       ge,_divls_estime
        ld      XHL,XWA                 ; b >= 2^31 et a >= b : q = 1
        sub     XHL,XBC
        ld      XWA,1
        j       _divls_fin
_divls_estime:                             ; b >= 2^16 : estimation par la division matérielle
        push    XWA                     ; a (seul octet de pile du cœur : 4)
        bs1b    A,DE                    ; A = bit fort de bH (0..14)
        add     A,2                     ; s = 2..16 (16 s'écrit 0 : décalage de 16)
        ld      XHL,XBC
        srl     A,XHL                   ; b' (15 bits)
        inc     0x1,HL                  ; b' + 1 <= 0x8000
        ld      XDE,(XSP)
        srl     A,XDE                   ; a >> s
        div     XDE,HL                  ; DE = q~ (< 0x10000, jamais au-dessus du vrai)
        ld      WA,DE
        mul     XWA,BC                  ; q~ * bL
        ld      HL,DE
        mul     XHL,QBC                 ; q~ * bH (16 bits bas suffisent)
        ex      WA,QWA
        add     WA,HL
        ex      WA,QWA                  ; XWA = q~ * b  (<= a)
        pop     XHL
        sub     XHL,XWA                 ; r = a - q~ * b
        ld      WA,DE
        extz    XWA                     ; q = q~
_divls_corr:
        cp      XHL,XBC
        j       ult,_divls_fin
        sub     XHL,XBC
        inc     0x1,XWA
        j       _divls_corr
_divls_fin:
        pop     BC
        bit     7,B
        j       nz,_divls_neg
        ld      XHL,XWA
        ret
_divls_neg:
        ld      XHL,0
        sub     XHL,XWA
        ret

        end
