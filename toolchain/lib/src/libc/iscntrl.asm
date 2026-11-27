; iscntrl.asm - int iscntrl(int c) : caractère de contrôle. Vrai = non nul.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  iscntrl_asm
        public  _iscntrl

f_code  section code large align=2,2

_iscntrl:
        ld      HL,(XSP+0x4)
        cp      HL,0x7F
        ret     z                       ; DEL : vrai (HL non nul)
        cp      HL,0x20
        scc     ult,HL
        ret

        end
