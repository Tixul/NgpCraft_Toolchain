; labs.asm - long labs(long x).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  labs_asm
        public  _labs

f_code  section code large align=2,2

_labs:
        ld      XHL,(XSP+0x4)
        cp      XHL,0
        ret     ge
        ld      XWA,XHL
        ld      XHL,0
        sub     XHL,XWA
        ret

        end
