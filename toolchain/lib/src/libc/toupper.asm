; toupper.asm - int toupper(int c) : conversion de casse.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  toupper_asm
        public  _toupper

f_code  section code large align=2,2

_toupper:
        ld      HL,(XSP+0x4)
        ld      WA,HL
        sub     WA,97
        cp      WA,26
        ret     uge                     ; pas une minuscule : inchangé
        sub     HL,32
        ret

        end
