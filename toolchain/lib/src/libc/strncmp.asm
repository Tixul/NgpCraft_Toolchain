; strncmp.asm - int strncmp(const char *a, const char *b, size_t n) ; écart non signé.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strncmp_asm
        public  _strncmp

f_code  section code large align=2,2

_strncmp:
        ld      BC,(XSP+0xC)
        ld      XDE,(XSP+0x4)
        ld      XHL,(XSP+0x8)
        cp      BC,0
        j       z,_snc_egal
_snc_boucle:
        ld      A,(XDE+)
        cp      A,(XHL+)
        j       nz,_snc_diff
        cp      A,0
        j       z,_snc_egal
        djnz    BC,_snc_boucle
_snc_egal:
        ld      HL,0
        ret
_snc_diff:
        dec     1,XHL
        ld      C,(XHL)
        ld      B,0
        ld      L,A
        ld      H,0
        sub     HL,BC
        ret

        end
