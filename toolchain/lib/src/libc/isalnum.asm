; isalnum.asm - int isalnum(int c) : lettre ou chiffre. Vrai = non nul.
; Bibliothèque C NgpCraft, écrite de zéro : table __ctype (ctype.asm).

        $MAXIMUM
        module  isalnum_asm
        public  _isalnum
        extern  large ___ctype

f_code  section code large align=2,2

_isalnum:
        ld      HL,(XSP+0x4)
        cp      HL,0x7F
        j       ugt,_isalnum_non            ; > 127 et EOF : faux
        ld      XDE,___ctype
        ld      A,(XDE+HL)
        and     A,0x07
        ld      L,A                     ; H = 0
        ret
_isalnum_non:
        ld      HL,0
        ret

        end
