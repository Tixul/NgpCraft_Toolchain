; isdigit.asm - int isdigit(int c) : chiffre. Vrai = 1.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  isdigit_asm
        public  _isdigit

f_code  section code large align=2,2

_isdigit:
        ld      HL,(XSP+0x4)
        sub     HL,48
        cp      HL,10
        scc     ult,HL                  ; 1 si vrai, 0 sinon
        ret

        end
