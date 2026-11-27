; flottant_conv.asm - conversions vers le même format : copie brute des bits
; (XWA = destination, XBC = source). Bibliothèque NgpCraft, écrite de zéro.
; Les autres conversions : flottant_conv_rapide.asm, flottant_f.asm (vers float),
; flottant_d.asm (vers double), flottant_x.asm (vers long double et depuis).

        $MAXIMUM
        module  flottant_conv
        public  ._fld_ff
        public  ._fld_dd
        public  ._fld_xx

f_code  section code large align=2,2

._fld_ff:
        ld      XHL,(XBC)
        ld      (XWA),XHL
        ret
._fld_dd:
        ld      XHL,(XBC)
        ld      (XWA),XHL
        ld      XHL,(XBC+0x4)
        ld      (XWA+0x4),XHL
        ret
._fld_xx:
        ld      XHL,(XBC)
        ld      (XWA),XHL
        ld      XHL,(XBC+0x4)
        ld      (XWA+0x4),XHL
        ld      HL,(XBC+0x8)
        ld      (XWA+0x8),HL
        ret

        end
