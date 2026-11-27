; ltoa.asm - char *ltoa(long value, char *buf, int base) ; signe '-' en base 10 seulement.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  ltoa_asm
        public  _ltoa
        extern  large _ultoa
f_code  section code large align=2,2

_ltoa:
        ld      XWA,(XSP+0x4)
        ld      BC,(XSP+0xC)
        cp      BC,10
        j       nz,_lta_ul
        cp      XWA,0
        j       ge,_lta_ul
        ld      XHL,(XSP+0x8)
        ld      A,0x2D
        ld      (XHL),A
        ld      XWA,(XSP+0x4)
        ld      XHL,0
        sub     XHL,XWA
        pushw   10
        ld      XWA,(XSP+0xA)
        inc     1,XWA
        push    XWA
        push    XHL
        cal     _ultoa
        lda     XSP,XSP+0xA
        ld      XHL,(XSP+0x8)
        ret
_lta_ul:
        jp      _ultoa

        end
