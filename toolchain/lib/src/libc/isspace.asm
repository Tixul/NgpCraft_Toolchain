; isspace.asm - int isspace(int c) : blanc. Vrai = non nul.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  isspace_asm
        public  _isspace

f_code  section code large align=2,2

_isspace:
        ld      HL,(XSP+0x4)
        cp      HL,0x20
        ret     z                       ; ' ' : vrai (HL non nul)
        sub     HL,9
        cp      HL,5                    ; \t \n \v \f \r
        scc     ult,HL
        ret

        end
