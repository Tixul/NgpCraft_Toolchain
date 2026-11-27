; ispunct.asm - int ispunct(int c) : ponctuation. Vrai = non nul.
; Bibliothèque C NgpCraft, écrite de zéro : table __ctype (ctype.asm).

        $MAXIMUM
        module  ispunct_asm
        public  _ispunct
        extern  large ___ctype

f_code  section code large align=2,2

_ispunct:
        ld      HL,(XSP+0x4)
        cp      HL,0x7F
        j       ugt,_ispunct_non            ; > 127 et EOF : faux
        ld      XDE,___ctype
        ld      A,(XDE+HL)
        and     A,0x10
        ld      L,A                     ; H = 0
        ret
_ispunct_non:
        ld      HL,0
        ret

        end
