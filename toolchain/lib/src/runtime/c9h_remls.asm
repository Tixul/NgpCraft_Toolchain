; c9h_remls.asm - C9H_remls : a % b signés : reste du signe du dividende.
; Aide 32 bits appelée par le code C compilé (convention Toshiba) : entrée XWA = a, XBC = b,
; sortie XHL ; XIX XIY XIZ intacts. Bibliothèque NgpCraft, écrite de zéro.
; Le cœur de division (division matérielle 32/16, ou estimation + correction pour b >= 2^16)
; est recopié ici plutôt qu'appelé : moins de pile (comme l'officielle : 0 à 6 octets).

        $MAXIMUM
        module  c9h_remls
        public  C9H_remls

f_code  section code large align=2,2

C9H_remls:
        ld      HL,QWA
        push    HL                      ; bit 15 = signe du reste (2 octets)
        cp      XWA,0
        j       ge,_remls_apos
        ld      XHL,0
        sub     XHL,XWA
        ld      XWA,XHL
_remls_apos:
        cp      XBC,0
        j       ge,_remls_bpos
        ld      XHL,0
        sub     XHL,XBC
        ld      XBC,XHL
_remls_bpos:
        ; --- division non signée : XWA = a, XBC = b -> XWA = quotient, XHL = reste
        cp      XWA,XBC
        j       ult,_remls_apetit
        ld      DE,QBC
        cp      DE,0
        j       nz,_remls_grand
        cp      BC,0
        j       z,_remls_zero
        ld      DE,QWA                  ; aH
        cp      DE,BC
        j       uge,_remls_deux
        ld      XHL,XWA                 ; aH < b : le quotient tient sur 16 bits
        div     XHL,BC
        ld      WA,HL
        extz    XWA
        ld      HL,QHL
        extz    XHL
        j       _remls_fin
_remls_deux:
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
        j       _remls_fin
_remls_apetit:
        ld      XHL,XWA
        ld      XWA,0
        j       _remls_fin
_remls_zero:
        ld      XWA,0xFFFFFFFF
        ld      XHL,0
        j       _remls_fin
_remls_grand:
        cp      XBC,0
        j       ge,_remls_estime
        ld      XHL,XWA                 ; b >= 2^31 et a >= b : q = 1
        sub     XHL,XBC
        ld      XWA,1
        j       _remls_fin
_remls_estime:                             ; b >= 2^16 : estimation par la division matérielle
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
_remls_corr:
        cp      XHL,XBC
        j       ult,_remls_fin
        sub     XHL,XBC
        inc     0x1,XWA
        j       _remls_corr
_remls_fin:
        pop     BC
        bit     7,B
        ret     z
        ld      XWA,XHL
        ld      XHL,0
        sub     XHL,XWA
        ret

        end
