; c9h_remlu.asm - C9H_remlu : a % b non signés.
; Aide 32 bits appelée par le code C compilé (convention Toshiba) : entrée XWA = a, XBC = b,
; sortie XHL ; XIX XIY XIZ intacts. Bibliothèque NgpCraft, écrite de zéro.
; Le cœur de division (division matérielle 32/16, ou estimation + correction pour b >= 2^16)
; est recopié ici plutôt qu'appelé : moins de pile (comme l'officielle : 0 à 6 octets).

        $MAXIMUM
        module  c9h_remlu
        public  C9H_remlu

f_code  section code large align=2,2

C9H_remlu:
        ; --- division non signée : XWA = a, XBC = b -> XWA = quotient, XHL = reste
        cp      XWA,XBC
        j       ult,_remlu_apetit
        ld      DE,QBC
        cp      DE,0
        j       nz,_remlu_grand
        cp      BC,0
        j       z,_remlu_zero
        ld      DE,QWA                  ; aH
        cp      DE,BC
        j       uge,_remlu_deux
        ld      XHL,XWA                 ; aH < b : le quotient tient sur 16 bits
        div     XHL,BC
        ld      WA,HL
        extz    XWA
        ld      HL,QHL
        extz    XHL
        j       _remlu_fin
_remlu_deux:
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
        j       _remlu_fin
_remlu_apetit:
        ld      XHL,XWA
        ld      XWA,0
        j       _remlu_fin
_remlu_zero:
        ld      XWA,0xFFFFFFFF
        ld      XHL,0
        j       _remlu_fin
_remlu_grand:
        cp      XBC,0
        j       ge,_remlu_estime
        ld      XHL,XWA                 ; b >= 2^31 et a >= b : q = 1
        sub     XHL,XBC
        ld      XWA,1
        j       _remlu_fin
_remlu_estime:                             ; b >= 2^16 : estimation par la division matérielle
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
_remlu_corr:
        cp      XHL,XBC
        j       ult,_remlu_fin
        sub     XHL,XBC
        inc     0x1,XWA
        j       _remlu_corr
_remlu_fin:
        ret

        end
