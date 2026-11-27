; isupper.asm - int isupper(int c) : majuscule. Vrai = 1.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  isupper_asm
        public  _isupper

f_code  section code large align=2,2

_isupper:
        ld      HL,(XSP+0x4)
        sub     HL,65
        cp      HL,26
        scc     ult,HL                  ; 1 si vrai, 0 sinon
        ret

        end
