; memmove.asm - void *memmove(void *dst, const void *src, size_t n) ; zones qui se chevauchent,
; par mots dans les deux sens.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  memmove_asm
        public  _memmove

f_code  section code large align=2,2

_memmove:                               ; destination plus haute : à reculons
        ld      XHL,(XSP+0x4)
        ld      BC,(XSP+0xC)
        or      BC,BC
        ret     z
        ld      XWA,XHL                 ; résultat = destination
        ld      XDE,XHL
        ld      XHL,(XSP+0x8)
        cp      XDE,XHL
        j       ugt,_mmv_arr
        ret     z                       ; même zone : rien à copier (XHL = source = destination)
        srl     1,BC                    ; retenue = octet impair, BC = mots
        j       z,_mmv_un               ; un seul octet
        j       c,_mmv_dernier
        ldirw   (XDE+),(XHL+)
_mmv_fin:
        ld      XHL,XWA
        ret
_mmv_dernier:                           ; n impair : les mots, puis le dernier octet
        ldirw   (XDE+),(XHL+)           ; (ldirw ne garde pas la retenue)
        ld      C,(XHL)                 ; (pas A : XWA garde le résultat)
        ld      (XDE),C
        ld      XHL,XWA
        ret
_mmv_un:
        ld      C,(XHL)
        ld      (XDE),C
        ld      XHL,XWA
        ret
_mmv_arr:
        srl     1,BC
        j       z,_mmv_un               ; un seul octet : le sens est indifférent
        j       c,_mmv_arr_imp
        ld      WA,BC                   ; n = 2 BC
        extz    XWA
        add     XWA,XWA
        add     XHL,XWA                 ; fins des deux zones
        add     XDE,XWA
        dec     2,XHL                   ; sur le dernier mot
        dec     2,XDE
        lddrw   (XDE-),(XHL-)
        ld      XHL,(XSP+0x4)
        ret
_mmv_arr_imp:                           ; n = 2 BC + 1 : le dernier octet d'abord
        ld      WA,BC
        extz    XWA
        add     XWA,XWA
        add     XHL,XWA
        add     XDE,XWA
        ld      A,(XHL)
        ld      (XDE),A
        dec     2,XHL                   ; sur le dernier mot
        dec     2,XDE
        lddrw   (XDE-),(XHL-)
        ld      XHL,(XSP+0x4)
        ret

        end
