; grand_nombre.asm - noyaux des grands nombres (membres de 16 bits, poids faible d'abord)
; pour printf_flottant.c. Bibliothèque C NgpCraft, écrite de zéro.
;
;   unsigned int __ngpcraft_gn_div10000(unsigned short *p, int n)
;       p[n-1..0] /= 10000 (en place), rend le reste. Une division matérielle par membre :
;       (reste << 16 | membre) / 10000 tient toujours sur 16 bits.
;   unsigned int __ngpcraft_gn_mul(unsigned short *p, int n, unsigned int m)
;       p[0..n-1] *= m (en place), rend la retenue sortie du membre de poids fort.
;   int __ngpcraft_gn_cmp(const unsigned short *a, const unsigned short *b, int n)
;       compare a et b (n membres) : -1, 0, 1.
;   void __ngpcraft_gn_sub(unsigned short *a, const unsigned short *b, int n)   a -= b
;   void __ngpcraft_gn_shr1(unsigned short *a, int n)                          a >>= 1
;   unsigned int __ngpcraft_gn_qhat(unsigned int hi, unsigned int lo, unsigned int d)
;       (hi:lo) / d, ramené à 0xFFFF si le quotient ne tient pas sur 16 bits (hi >= d).
;
; Convention C du kit : seul XIZ est gardé.

        $MAXIMUM
        module  grand_nombre
        public  ___ngpcraft_gn_div10000, ___ngpcraft_gn_mul
        public  ___ngpcraft_gn_cmp, ___ngpcraft_gn_sub, ___ngpcraft_gn_shr1
        public  ___ngpcraft_gn_qhat

f_code  section code large align=2,2

___ngpcraft_gn_div10000:
        ld      XDE,(XSP+0x4)
        ld      BC,(XSP+0x8)
        ld      XHL,0
        cp      BC,0
        j       z,_gnd_fin
        ld      WA,BC
        extz    XWA
        add     XWA,XWA
        add     XDE,XWA                 ; juste après le membre de poids fort
        ld      WA,10000
_gnd_l:
        dec     2,XDE
        ld      HL,(XDE)                ; QHL = reste précédent
        div     XHL,WA                  ; HL = quotient, QHL = reste
        ld      (XDE),HL
        djnz    BC,_gnd_l
_gnd_fin:
        ld      HL,QHL
        ret

___ngpcraft_gn_mul:
        ld      XDE,(XSP+0x4)
        ld      BC,(XSP+0x8)
        ld      IX,(XSP+0xA)            ; multiplicateur
        ld      XWA,0                   ; retenue (QWA reste nul)
        cp      BC,0
        j       z,_gnm_fin
_gnm_l:
        ld      HL,(XDE)
        mul     XHL,IX
        add     XHL,XWA
        ld      (XDE+),HL
        ld      WA,QHL
        djnz    BC,_gnm_l
_gnm_fin:
        ld      HL,WA
        ret

___ngpcraft_gn_cmp:
        ld      XDE,(XSP+0x4)
        ld      XHL,(XSP+0x8)
        ld      BC,(XSP+0xC)
        cp      BC,0
        j       z,_gnc_egal
        ld      WA,BC
        extz    XWA
        add     XWA,XWA
        add     XDE,XWA                 ; juste après les membres de poids fort
        add     XHL,XWA
_gnc_l:
        lda     XDE,XDE-0x2
        lda     XHL,XHL-0x2
        ld      WA,(XDE)
        cp      WA,(XHL)
        j       nz,_gnc_diff
        djnz    BC,_gnc_l
_gnc_egal:
        ld      HL,0
        ret
_gnc_diff:
        ld      HL,1
        ret     ugt
        ld      HL,0xFFFF
        ret

___ngpcraft_gn_sub:
        ld      XDE,(XSP+0x4)
        ld      XHL,(XSP+0x8)
        ld      BC,(XSP+0xC)
        cp      BC,0
        ret     z
        rcf
_gns_l:
        ld      WA,(XDE)
        sbc     WA,(XHL+)
        ld      (XDE+),WA
        djnz    BC,_gns_l
        ret

___ngpcraft_gn_shr1:
        ld      XDE,(XSP+0x4)
        ld      BC,(XSP+0x8)
        cp      BC,0
        ret     z
        ld      WA,BC
        extz    XWA
        add     XWA,XWA
        add     XDE,XWA
        rcf
_gnh_l:
        lda     XDE,XDE-0x2
        ld      WA,(XDE)
        rr      1,WA
        ld      (XDE),WA
        djnz    BC,_gnh_l
        ret

___ngpcraft_gn_qhat:
        ld      BC,(XSP+0x8)            ; d
        ld      HL,(XSP+0x4)            ; hi
        cp      HL,BC
        j       uge,_gnq_max
        ld      QHL,HL
        ld      HL,(XSP+0x6)            ; lo
        div     XHL,BC
        ret
_gnq_max:
        ld      HL,0xFFFF
        ret

        end
