; memchr.asm - void *memchr(const void *s, int c, size_t n).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  memchr_asm
        public  _memchr

f_code  section code large align=2,2

_memchr:
        ld      BC,(XSP+0xA)
        ld      XHL,0
        or      BC,BC
        ret     z                       ; n = 0
        ld      XHL,(XSP+0x4)
        ld      A,(XSP+0x8)
        cpir    A,(XHL+)
        j       nz,_mch_null
        dec     1,XHL
        ret
_mch_null:
        ld      XHL,0
        ret

        end
