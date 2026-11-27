; isxdigit.asm - int isxdigit(int c) : chiffre hexadécimal. Vrai = non nul.
; Bibliothèque C NgpCraft, écrite de zéro : table __ctype (ctype.asm).

        $MAXIMUM
        module  isxdigit_asm
        public  _isxdigit
        extern  large ___ctype

f_code  section code large align=2,2

_isxdigit:
        ld      HL,(XSP+0x4)
        cp      HL,0x7F
        j       ugt,_isxdigit_non            ; > 127 et EOF : faux
        ld      XDE,___ctype
        ld      A,(XDE+HL)
        and     A,0x80
        ld      L,A                     ; H = 0
        ret
_isxdigit_non:
        ld      HL,0
        ret

        end
