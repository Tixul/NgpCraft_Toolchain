; islower.asm - int islower(int c) : minuscule. Vrai = 1.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  islower_asm
        public  _islower

f_code  section code large align=2,2

_islower:
        ld      HL,(XSP+0x4)
        sub     HL,97
        cp      HL,26
        scc     ult,HL                  ; 1 si vrai, 0 sinon
        ret

        end
