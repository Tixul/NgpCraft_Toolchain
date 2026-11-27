; strlen.asm - size_t strlen(const char *s).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (pointeur, struct de 4 o.) ;
; seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strlen_asm
        public  _strlen

f_code  section code large align=2,2

_strlen:
        ld      XHL,(XSP+0x4)
        ld      XDE,XHL
        ld      A,0
        ld      BC,0
        cpir    A,(XHL+)
        sub     XHL,XDE
        dec     1,XHL
        ret
        end
