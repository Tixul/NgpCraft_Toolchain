; div.asm - div_t div(int num, int den) ; div_t (4 o.) rendu dans XHL : HL = quotient, haut = reste.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (pointeur, struct de 4 o.) ;
; seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  div_asm
        public  _div

f_code  section code large align=2,2

_div:
        ld      WA,(XSP+0x4)
        exts    XWA
        divs    XWA,(XSP+0x6)           ; WA = quotient, haut = reste (signe du dividende)
        ld      XHL,XWA
        ret
        end
