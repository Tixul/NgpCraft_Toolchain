; strchr.asm - char *strchr(const char *s, int c) ; c = 0 trouve le zéro final.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strchr_asm
        public  _strchr

f_code  section code large align=2,2

_strchr:                                ; deux caractères par lecture (mot), c d'abord : strchr(s, 0)
        ld XHL,(XSP+0x4)
        ld C,(XSP+0x8)
_sch_l:
        ld WA,(XHL)
        cp A,C
        ret z
        or A,A
        j z,_sch_n
        cp W,C
        j z,_sch_1
        or W,W
        j z,_sch_n
        ld WA,(XHL+0x2)
        cp A,C
        j z,_sch_2
        or A,A
        j z,_sch_n
        cp W,C
        j z,_sch_3
        or W,W
        j z,_sch_n
        lda XHL,XHL+0x4
        j _sch_l
_sch_1:
        inc 1,XHL
        ret
_sch_2:
        inc 2,XHL
        ret
_sch_3:
        inc 3,XHL
        ret
_sch_n:
        ld XHL,0
        ret

        end
