; memswap.asm - void memswap(void *a, void *b, size_t n) ; par blocs de 4 octets.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; XWA, XBC, XDE, XHL modifiés ; XIX sauvé.

        $MAXIMUM
        module  memswap_asm
        public  _memswap

f_code  section code large align=2,2

_memswap:
        ld      BC,(XSP+0xC)
        cp      BC,0
        ret     z
        ld      XDE,(XSP+0x4)
        ld      XHL,(XSP+0x8)
        ld      WA,BC
        and     WA,0xFFFC
        extz    XWA
        add     XWA,XDE
        ld      XIX,XWA                 ; fin des blocs de 4
        cp      XDE,XIX
        j       uge,_msw_reste
_msw_quatre:
        ld      XWA,(XDE)
        ld      XBC,(XHL)
        ld      (XHL+),XWA
        ld      (XDE+),XBC
        cp      XDE,XIX
        j       ult,_msw_quatre
_msw_reste:
        ld      BC,(XSP+0xC)
        and     BC,3
        ret     z
_msw_octet:
        ld      A,(XDE)
        ex      (XHL),A
        ld      (XDE+),A
        inc     1,XHL
        djnz    BC,_msw_octet
        ret

        end
