; isprint.asm - int isprint(int c) : imprimable (32..126). Vrai = 1.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  isprint_asm
        public  _isprint

f_code  section code large align=2,2

_isprint:
        ld      HL,(XSP+0x4)
        sub     HL,32
        cp      HL,95
        scc     ult,HL                  ; 1 si vrai, 0 sinon
        ret

        end
