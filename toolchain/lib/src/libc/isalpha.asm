; isalpha.asm - int isalpha(int c) : lettre. Vrai = 1.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  isalpha_asm
        public  _isalpha

f_code  section code large align=2,2

_isalpha:
        ld      HL,(XSP+0x4)
        or      HL,0x20                 ; minuscule
        sub     HL,97
        cp      HL,26
        scc     ult,HL                  ; 1 si vrai, 0 sinon
        ret

        end
