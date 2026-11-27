; strcpy.asm - char *strcpy(char *dst, const char *src).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (pointeur, struct de 4 o.) ;
; seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strcpy_asm
        public  _strcpy

f_code  section code large align=2,2

_strcpy:                                ; longueur par cpir, puis copie par mots
        ld      XHL,(XSP+0x8)
        ld      XDE,XHL
        ld      A,0
        ld      BC,0xFFFF
        cpir    A,(XHL+)
        ld      XBC,XHL
        sub     XBC,XDE                 ; BC = longueur + 1 (avec le zéro)
        ld      XHL,XDE                 ; source
        ld      XDE,(XSP+0x4)
        bit     0,C
        j       z,_scp_mots
        ldi     (XDE+),(XHL+)           ; octet impair (BC - 1)
        j       nov,_scp_fin
_scp_mots:
        srl     1,BC
        ldirw   (XDE+),(XHL+)
_scp_fin:
        ld      XHL,(XSP+0x4)
        ret

        end
