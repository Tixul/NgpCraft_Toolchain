; itoa.asm - char *itoa(int value, char *buf, int base) ; signe '-' en base 10 seulement.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  itoa_asm
        public  _itoa
        extern  large _ultoa
f_code  section code large align=2,2

_itoa:
        ld      XHL,(XSP+0x6)
        ld      BC,(XSP+0xA)
        ld      WA,(XSP+0x4)
        cp      BC,10
        j       nz,_ita_ns
        cp      WA,0
        j       ge,_ita_ns
        neg     WA
        ld      D,0x2D
        ld      (XHL),D
        inc     1,XHL
_ita_ns:
        extz    XWA
        push    BC
        push    XHL
        push    XWA
        cal     _ultoa
        lda     XSP,XSP+0xA
        ld      XHL,(XSP+0x6)
        ret

        end
