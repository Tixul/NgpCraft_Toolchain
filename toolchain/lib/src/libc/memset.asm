; memset.asm - void *memset(void *dst, int c, size_t n) ; remplissage par mots.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  memset_asm
        public  _memset

f_code  section code large align=2,2

_memset:
        ld      XHL,(XSP+0x4)
        ld      BC,(XSP+0xA)
        or      BC,BC
        ret     z                       ; n = 0
        ld      XDE,XHL
        ld      A,(XSP+0x8)
        ld      W,A
        srl     1,BC                    ; retenue = octet impair, BC = mots
        j       nc,_mst_mots
        ld      (XDE+),A                ; octet impair d'abord
        ret     z                       ; n = 1 (XHL = destination)
_mst_mots:
        ld      (XDE),WA
        dec     1,BC
        cp      BC,0
        j       z,_mst_fin
        ld      XHL,XDE                 ; recopie du mot précédent : remplissage
        inc     2,XDE
        ldirw   (XDE+),(XHL+)
_mst_fin:
        ld      XHL,(XSP+0x4)
        ret

        end
