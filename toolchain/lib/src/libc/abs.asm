; abs.asm - int abs(int x).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  abs_asm
        public  _abs

f_code  section code large align=2,2

_abs:
        ld      HL,(XSP+0x4)
        cp      HL,0
        ret     ge
        neg     HL
        ret

        end
