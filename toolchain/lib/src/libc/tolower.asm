; tolower.asm - int tolower(int c) : conversion de casse.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  tolower_asm
        public  _tolower

f_code  section code large align=2,2

_tolower:
        ld      HL,(XSP+0x4)
        ld      WA,HL
        sub     WA,65
        cp      WA,26
        ret     uge                     ; pas une majuscule : inchangé
        add     HL,32
        ret

        end
