; ldiv.asm - ldiv_t ldiv(long num, long den) : quotient tronqué vers zéro, reste du signe
; du dividende (comme C9H_divls / C9H_remls), en UNE division (__ngpcraft_udivmod32).
; Bibliothèque C NgpCraft, écrite de zéro. Structure de 8 octets rendue par pointeur caché,
; passé en PREMIER : ldiv(ldiv_t *r, long num, long den).

        $MAXIMUM
        module  ldiv_asm
        public  _ldiv
        extern  large __ngpcraft_udivmod32

f_code  section code large align=2,2

_ldiv:
        ld      XWA,(XSP+0x8)           ; num
        ld      XBC,(XSP+0xC)           ; den
        ld      XHL,XWA
        xor     XHL,XBC
        push    XHL                     ; bit 31 : signe du quotient
        push    XWA                     ; bit 31 : signe du reste
        cp      XWA,0
        j       ge,_ldv_a
        ld      XHL,0
        sub     XHL,XWA
        ld      XWA,XHL
_ldv_a:
        cp      XBC,0
        j       ge,_ldv_b
        ld      XHL,0
        sub     XHL,XBC
        ld      XBC,XHL
_ldv_b:
        cal     __ngpcraft_udivmod32    ; XWA = quotient, XHL = reste
        pop     XBC
        cp      XBC,0
        j       ge,_ldv_r
        ld      XDE,XHL
        ld      XHL,0
        sub     XHL,XDE
_ldv_r:
        pop     XBC
        cp      XBC,0
        j       ge,_ldv_q
        ld      XDE,XWA
        ld      XWA,0
        sub     XWA,XDE
_ldv_q:
        ld      XDE,(XSP+0x4)
        ld      (XDE),XWA
        ld      (XDE+0x4),XHL
        ret

        end
