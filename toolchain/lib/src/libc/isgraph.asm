; isgraph.asm - int isgraph(int c) : graphique (33..126). Vrai = 1.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  isgraph_asm
        public  _isgraph

f_code  section code large align=2,2

_isgraph:
        ld      HL,(XSP+0x4)
        sub     HL,33
        cp      HL,94
        scc     ult,HL                  ; 1 si vrai, 0 sinon
        ret

        end
