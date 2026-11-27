; memcpy.asm - void *memcpy(void *dst, const void *src, size_t n) ; copie par mots (adresses
; impaires comprises : le TLCS-900/H les accepte).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  memcpy_asm
        public  _memcpy

f_code  section code large align=2,2

_memcpy:                                ; disposition choisie au banc (jamais plus lente)
        ld      XHL,(XSP+0x4)
        ld      BC,(XSP+0xC)
        or      BC,BC
        ret     z
        ld      XWA,XHL                 ; résultat = destination
        ld      XDE,XHL
        ld      XHL,(XSP+0x8)
        bit     0,C
        j       nz,_mcp_imp
_mcp_mots:
        srl     1,BC
        ldirw   (XDE+),(XHL+)
        ld      XHL,XWA
        ret
_mcp_imp:
        ldi     (XDE+),(XHL+)           ; octet impair (BC - 1)
        j       ov,_mcp_mots
        ld      XHL,XWA
        ret

        end
