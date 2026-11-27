; strrev.asm - char *strrev(char *s) ; retourne la chaîne sur place.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strrev_asm
        public  _strrev

f_code  section code large align=2,2

_strrev:
        ld      XHL,(XSP+0x4)
        ld      XDE,XHL
        ld      A,0
        ld      BC,0
        cpir    A,(XHL+)
        dec     2,XHL                   ; dernier caractère
_srv_boucle:
        cp      XDE,XHL
        j       uge,_srv_fin
        ld      A,(XDE)
        ex      (XHL),A
        ld      (XDE+),A
        dec     1,XHL
        j       _srv_boucle
_srv_fin:
        ld      XHL,(XSP+0x4)
        ret

        end
