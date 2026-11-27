; flottant_neg.asm - négation des flottants (XWA = destination, XBC = source) : copie
; des bits, bit de signe inversé.
; Bibliothèque NgpCraft, écrite de zéro.

        $MAXIMUM
        module  flottant_neg
        public  ._fneg_f
        public  ._fneg_d
        public  ._fneg_x

f_code  section code large align=2,2

._fneg_f:
        ld      XHL,(XBC)
        xor     XHL,0x80000000
        ld      (XWA),XHL
        ret
._fneg_d:
        ld      XHL,(XBC)
        ld      XDE,(XBC+0x4)
        xor     XDE,0x80000000
        ld      (XWA),XHL
        ld      (XWA+0x4),XDE
        ret
._fneg_x:
        ld      XHL,(XBC)
        ld      XDE,(XBC+0x4)
        ld      BC,(XBC+0x8)
        xor     BC,0x8000
        ld      (XWA),XHL
        ld      (XWA+0x4),XDE
        ld      (XWA+0x8),BC
        ret
        end
