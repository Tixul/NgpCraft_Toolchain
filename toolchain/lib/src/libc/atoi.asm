; atoi.asm - int atoi(const char *s) = (int) atol(s).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  atoi_asm
        public  _atoi
        extern  large _atol
f_code  section code large align=2,2

_atoi:
        jp      _atol

        end
