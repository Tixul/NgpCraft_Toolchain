; strstr.asm - char *strstr(const char *s, const char *sub).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strstr_asm
        public  _strstr

f_code  section code large align=2,2

_strstr:
        ld      XHL,(XSP+0x8)
        ld      W,(XHL)                 ; 1er caractère cherché
        ld      XDE,(XSP+0x4)
        cp      W,0
        j       z,_sss_trouve0
_sss_scan:
        ld      A,(XDE+)
        cp      A,W
        j       z,_sss_cand
        cp      A,0
        j       nz,_sss_scan
        ld      XHL,0
        ret
_sss_cand:                              ; XDE = juste après le candidat
        ld      XBC,XDE
        ld      XHL,(XSP+0x8)
        inc     1,XHL
_sss_cmp:
        ld      A,(XHL+)
        cp      A,0
        j       z,_sss_trouve
        cp      A,(XBC)
        inc     1,XBC
        j       z,_sss_cmp
        j       _sss_scan
_sss_trouve:
        dec     1,XDE
_sss_trouve0:
        ld      XHL,XDE
        ret

        end
