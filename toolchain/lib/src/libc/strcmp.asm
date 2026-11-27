; strcmp.asm - int strcmp(const char *a, const char *b) ; écart du 1er caractère différent (non signés).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (pointeur, struct de 4 o.) ;
; seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strcmp_asm
        public  _strcmp

f_code  section code large align=2,2

_strcmp:                                ; quatre octets à la fois
        ld      XDE,(XSP+0x4)
        ld      XHL,(XSP+0x8)
_scm_q:
        ld      XWA,(XDE+)
        cp      XWA,(XHL+)
        j       nz,_scm_dq
        or      A,A
        j       z,_scm_egal
        or      W,W
        j       z,_scm_egal
        ld      BC,QWA
        or      C,C
        j       z,_scm_egal
        or      B,B
        j       nz,_scm_q
_scm_egal:
        ld      HL,0
        ret
_scm_dq:                                ; octet par octet dans le bloc de 4
        lda     XDE,XDE-0x4
        lda     XHL,XHL-0x4
_scm_o:
        ld      A,(XDE+)
        ld      C,(XHL+)
        cp      A,C
        j       nz,_scm_res
        or      A,A
        j       nz,_scm_o
        j       _scm_egal
_scm_res:
        ld      B,0
        ld      L,A
        ld      H,0
        sub     HL,BC
        ret

        end
