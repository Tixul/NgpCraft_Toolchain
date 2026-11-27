; flottant_appel.asm - passerelles C vers le noyau flottant (bibliothèque NgpCraft, écrite
; de zéro). Convention C (arguments sur la pile) -> convention du noyau (registres).
;   void __ngpcraft_dop(unsigned op, double *dst, const double *a, const double *b)
;        op : 0 add, 1 sub, 2 mul, 3 div (double)
;   void __ngpcraft_xop(unsigned op, long double *dst, const long double *a, const long double *b)
;        même chose en long double
;   void __ngpcraft_dconv(unsigned quoi, void *dst, const void *src)
;        quoi = (type destination << 8) | type source ; 0 f, 1 d, 2 x, 3 long, 4 ul
; XIX, XIY, XIZ rendus intacts (les routines appelées les sauvent).

        $MAXIMUM
        module  flottant_appel
        public  ___ngpcraft_dop, ___ngpcraft_dconv, ___ngpcraft_xop
        extern  large __ngf_conv
        extern  large ._fadd_d, ._fsub_d, ._fmul_d, ._fdiv_d, ._fadd_x, ._fsub_x, ._fmul_x, ._fdiv_x
        extern  large __ngf_binop
        extern  large ._fld_ff
        extern  large ._fld_fd
        extern  large ._fld_fx
        extern  large ._fld_fl
        extern  large ._fld_ful
        extern  large ._fld_df
        extern  large ._fld_dd
        extern  large ._fld_dx
        extern  large ._fld_dl
        extern  large ._fld_dul
        extern  large ._fld_xf
        extern  large ._fld_xd
        extern  large ._fld_xx
        extern  large ._fld_xl
        extern  large ._fld_xul
        extern  large ._fld_lf
        extern  large ._fld_ld
        extern  large ._fld_lx
        extern  large ._fld_ulf
        extern  large ._fld_uld
        extern  large ._fld_ulx

f_code  section code large align=2,2

; Aiguillage vers les chemins rapides en registres (flottant_d.asm, flottant_conv_rapide.asm).
___ngpcraft_dop:
        ld      HL,(XSP+0x4)
        ld      XWA,(XSP+0x6)
        ld      XBC,(XSP+0xA)
        ld      XDE,(XSP+0xE)
        cp      L,1
        j       ult,_dop_add
        j       z,_dop_sub
        cp      L,2
        j       z,_dop_mul
        jp      ._fdiv_d
_dop_add:
        jp      ._fadd_d
_dop_sub:
        jp      ._fsub_d
_dop_mul:
        jp      ._fmul_d

___ngpcraft_xop:
        ld      HL,(XSP+0x4)
        ld      XWA,(XSP+0x6)
        ld      XBC,(XSP+0xA)
        ld      XDE,(XSP+0xE)
        cp      L,1
        j       ult,_xop_add
        j       z,_xop_sub
        cp      L,2
        j       z,_xop_mul
        jp      ._fdiv_x
_xop_mul:
        jp      ._fmul_x
_xop_add:
        jp      ._fadd_x
_xop_sub:
        jp      ._fsub_x

___ngpcraft_dconv:                      ; H = type destination, L = type source
        ld      HL,(XSP+0x4)
        ld      XWA,(XSP+0x6)
        ld      XBC,(XSP+0xA)
        cp      H,0
        j       z,_dc_h0
        cp      H,1
        j       z,_dc_h1
        cp      H,2
        j       z,_dc_h2
        cp      H,3
        j       z,_dc_h3
        cp      H,4
        j       z,_dc_h4
        jp      __ngf_conv
_dc_h0:
        cp      L,0
        j       z,_dc_00
        cp      L,1
        j       z,_dc_01
        cp      L,2
        j       z,_dc_02
        cp      L,3
        j       z,_dc_03
        cp      L,4
        j       z,_dc_04
        jp      __ngf_conv
_dc_h1:
        cp      L,0
        j       z,_dc_10
        cp      L,1
        j       z,_dc_11
        cp      L,2
        j       z,_dc_12
        cp      L,3
        j       z,_dc_13
        cp      L,4
        j       z,_dc_14
        jp      __ngf_conv
_dc_h2:
        cp      L,0
        j       z,_dc_20
        cp      L,1
        j       z,_dc_21
        cp      L,2
        j       z,_dc_22
        cp      L,3
        j       z,_dc_23
        cp      L,4
        j       z,_dc_24
        jp      __ngf_conv
_dc_h3:
        cp      L,0
        j       z,_dc_30
        cp      L,1
        j       z,_dc_31
        cp      L,2
        j       z,_dc_32
        jp      __ngf_conv
_dc_h4:
        cp      L,0
        j       z,_dc_40
        cp      L,1
        j       z,_dc_41
        cp      L,2
        j       z,_dc_42
        jp      __ngf_conv
_dc_00:
        jp      ._fld_ff
_dc_01:
        jp      ._fld_fd
_dc_02:
        jp      ._fld_fx
_dc_03:
        jp      ._fld_fl
_dc_04:
        jp      ._fld_ful
_dc_10:
        jp      ._fld_df
_dc_11:
        jp      ._fld_dd
_dc_12:
        jp      ._fld_dx
_dc_13:
        jp      ._fld_dl
_dc_14:
        jp      ._fld_dul
_dc_20:
        jp      ._fld_xf
_dc_21:
        jp      ._fld_xd
_dc_22:
        jp      ._fld_xx
_dc_23:
        jp      ._fld_xl
_dc_24:
        jp      ._fld_xul
_dc_30:
        jp      ._fld_lf
_dc_31:
        jp      ._fld_ld
_dc_32:
        jp      ._fld_lx
_dc_40:
        jp      ._fld_ulf
_dc_41:
        jp      ._fld_uld
_dc_42:
        jp      ._fld_ulx

        end
