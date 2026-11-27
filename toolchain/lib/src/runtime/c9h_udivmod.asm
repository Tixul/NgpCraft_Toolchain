; c9h_udivmod.asm - cœur commun des divisions 32 bits de la bibliothèque NgpCraft.
; Écrit de zéro.
;
;   __ngpcraft_udivmod32 : entrée XWA = dividende a, XBC = diviseur b (non signés)
;                          sortie XWA = quotient, XHL = reste
;                          détruit XBC, XDE ; XIX/XIY/XIZ intacts.
;
; a < b           : quotient 0, reste a (sortie immédiate).
; b < 0x10000     : division matérielle (32/16 -> 16) : une seule si aH < b,
;                   sinon deux (aH / b, puis (reste:aL) / b).
; b >= 0x80000000 : quotient 1 (puisque a >= b).
; sinon           : ESTIMATION par la division matérielle. Avec s = (bit fort de b) - 14,
;                   b' = b >> s tient sur 15 bits ; q~ = (a >> s) / (b' + 1) tient sur
;                   16 bits et ne dépasse jamais le vrai quotient (diviseur arrondi au-
;                   dessus). r = a - q~ * b, puis quelques soustractions de correction.
; b = 0           : quotient 0xFFFFFFFF, reste 0 (C : indéfini ; valeurs de l'officielle).

        $MAXIMUM
        module  c9h_udivmod
        public  __ngpcraft_udivmod32

f_code  section code large align=2,2

__ngpcraft_udivmod32:
        cp      XWA,XBC
        j       ult,a_petit
        ld      DE,QBC
        cp      DE,0
        j       nz,grand
        cp      BC,0
        j       z,par_zero
        ld      DE,QWA                  ; aH
        cp      DE,BC
        j       uge,deux_div
        ld      XHL,XWA                 ; aH < b : le quotient tient sur 16 bits
        div     XHL,BC
        ld      WA,HL
        extz    XWA
        ld      HL,QHL
        extz    XHL
        ret
deux_div:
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
        ret

a_petit:
        ld      XHL,XWA
        ld      XWA,0
        ret

par_zero:
        ld      XWA,0xFFFFFFFF
        ld      XHL,0
        ret

grand:
        cp      XBC,0
        j       ge,estime
        ld      XHL,XWA                 ; b >= 2^31 et a >= b : q = 1
        sub     XHL,XBC
        ld      XWA,1
        ret
estime:
        push    XWA                     ; (XSP+4) = a
        push    XBC                     ; (XSP)   = b
        bs1b    A,DE                    ; A = bit fort de bH (0..14)
        add     A,2                     ; s = 2..16 (16 s'écrit 0 : décalage de 16)
        ld      XHL,XBC
        srl     A,XHL                   ; b' (15 bits)
        inc     0x1,HL                  ; b' + 1 <= 0x8000
        ld      XDE,(XSP+4)
        srl     A,XDE                   ; a >> s
        div     XDE,HL                  ; DE = q~ (< 0x10000)
        ld      WA,DE
        mul     XWA,BC                  ; q~ * bL
        ld      HL,DE
        ld      BC,QBC
        mul     XHL,BC                  ; q~ * bH (16 bits bas suffisent)
        ex      WA,QWA
        add     WA,HL
        ex      WA,QWA                  ; XWA = q~ * b  (<= a)
        ld      XHL,(XSP+4)
        sub     XHL,XWA                 ; r = a - q~ * b
        ld      WA,DE
        extz    XWA                     ; q = q~
        ld      XBC,(XSP)
corrige:
        cp      XHL,XBC
        j       ult,fini
        sub     XHL,XBC
        inc     0x1,XWA
        j       corrige
fini:
        lda     XSP,XSP+8
        ret

        end
