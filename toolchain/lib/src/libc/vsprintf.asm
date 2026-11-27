; vsprintf.asm - int vsprintf(char *buf, const char *fmt, va_list ap).
; Bibliothèque C NgpCraft, écrite de zéro.
;
; Conversions : d i u o x X c s p n %, et e E f g G (double ; long double avec L), ces
; dernières par __ngpcraft_flottant (printf_flottant.c). %p écrit un unsigned int en %X,
; comme le kit d'origine ; %#o met toujours un 0 devant. Drapeaux - + espace # 0, largeur
; et précision (chiffres ou *), longueur h l L.
;
; XIX = écriture, XIY = format, XIZ = argument suivant (XIZ seul est sauvé : convention C du
; kit, « all registers except XIZ is destroyed »). Cadre sur la pile :
;   +0 drapeaux (1 gauche, 2 plus, 4 espace, 8 #, 16 zéro)   +1 longueur (0, 1 l, 2 L)
;   +2 largeur   +4 précision (-1 : aucune)   +6 nombre de préfixes   +7 conversion
;   +8 préfixe (2 octets)   +C zéros   +E..+25 chiffres (écrits à l'envers, fin en +26)
; Le tampon des flottants est statique : pas de vsprintf dans une interruption pendant
; que le programme principal en fait un.

        $MAXIMUM
        module  vsprintf_asm
        public  _vsprintf
        extern  large ___ngpcraft_flottant
        extern  large ___ngpcraft_flottant_neg


f_area  section data large align=2,2
_vs_flot:
        dsb     360

f_const section romdata large align=2,2
_vs_null:
        db      0x28,0x6E,0x75,0x6C,0x6C,0x29,0         ; "(null)"

f_code  section code large align=2,2

_vsprintf:
        push    XIZ
        lda     XSP,XSP-0x28
        ld      XIX,(XSP+0x30)          ; buf
        ld      XIY,(XSP+0x34)          ; fmt
        ld      XIZ,(XSP+0x38)          ; ap
_vs_lit:
        ld      A,(XIY+)
        cp      A,0x25                  ; '%'
        j       z,_vs_pct
_vs_st:
        ld      (XIX+),A
        or      A,A
        j       nz,_vs_lit
        ld      XHL,XIX                 ; longueur = fin - buf - 1 (le zéro final)
        sub     XHL,(XSP+0x30)
        dec     1,XHL
        lda     XSP,XSP+0x28
        pop     XIZ
        ret

; ----------------------------------------------------------------------- analyse
_vs_pct:
        ld      A,(XIY)
        cp      A,0x25                  ; "%%" : un '%'
        j       nz,_vs_pc1
        inc     1,XIY
        ld      (XIX+),A
        j       _vs_lit
_vs_pc1:
        ld      C,0                     ; drapeaux
        cp      A,0x30
        j       ugt,_vs_larg            ; '-' '+' ' ' '#' '0' sont tous <= '0'
_vs_fl:
        cp      A,0x2D                  ; '-'
        j       nz,_vs_f1
        set     0,C
        j       _vs_fn
_vs_f1:
        cp      A,0x2B                  ; '+'
        j       nz,_vs_f2
        set     1,C
        j       _vs_fn
_vs_f2:
        cp      A,0x20                  ; ' '
        j       nz,_vs_f3
        set     2,C
        j       _vs_fn
_vs_f3:
        cp      A,0x23                  ; '#'
        j       nz,_vs_f4
        set     3,C
        j       _vs_fn
_vs_f4:
        cp      A,0x30                  ; '0'
        j       nz,_vs_larg
        set     4,C
_vs_fn:
        inc     1,XIY
        ld      A,(XIY)
        j       _vs_fl
_vs_larg:
        ld      DE,0
        cp      A,0x2A                  ; '*'
        j       nz,_vs_l1
        inc     1,XIY
        ld      DE,(XIZ+)
        cp      DE,0
        j       ge,_vs_prec
        set     0,C                     ; largeur négative : à gauche
        neg     DE
        j       _vs_prec
_vs_l1:
        sub     A,0x30
        cp      A,10
        j       uge,_vs_prec
        ld      HL,DE
        add     DE,DE
        add     DE,DE
        add     DE,HL
        add     DE,DE                   ; x 10
        ld      L,A
        ld      H,0
        add     DE,HL
        inc     1,XIY
        ld      A,(XIY)
        j       _vs_l1
_vs_prec:
        ld      A,(XIY)
        ld      HL,0xFFFF               ; -1 : pas de précision
        cp      A,0x2E                  ; '.'
        j       nz,_vs_lng
        inc     1,XIY
        ld      HL,0
        ld      A,(XIY)
        cp      A,0x2A                  ; '*'
        j       nz,_vs_p1
        inc     1,XIY
        ld      HL,(XIZ+)
        j       _vs_lng0
_vs_p1:
        sub     A,0x30
        cp      A,10
        j       uge,_vs_lng0
        ld      B,A
        ld      WA,HL
        add     HL,HL
        add     HL,HL
        add     HL,WA
        add     HL,HL                   ; x 10
        ld      A,B
        ld      W,0
        add     HL,WA
        inc     1,XIY
        ld      A,(XIY)
        j       _vs_p1
_vs_lng0:
        ld      A,(XIY)
_vs_lng:
        ld      B,0
        cp      A,0x68                  ; 'h'
        j       z,_vs_lg1
        cp      A,0x6C                  ; 'l'
        j       nz,_vs_lg2
        ld      B,1
        j       _vs_lg1
_vs_lg2:
        cp      A,0x4C                  ; 'L'
        j       nz,_vs_conv
        ld      B,2
_vs_lg1:
        inc     1,XIY
_vs_conv:
        ld      A,(XIY+)
        or      A,A
        j       z,_vs_st                ; format fini sur '%...' : on termine
        ld      (XSP+0x0),C
        ld      (XSP+0x1),B
        ld      (XSP+0x2),DE
        ld      (XSP+0x4),HL
        ld      (XSP+0x7),A
        ld      HL,0
        ld      (XSP+0x6),L             ; pas de préfixe
        ld      (XSP+0xC),HL            ; pas de zéros
        cp      A,0x64                  ; 'd'
        j       z,_vs_d
        cp      A,0x73                  ; 's'
        j       z,_vs_s
        cp      A,0x75                  ; 'u'
        j       z,_vs_u
        cp      A,0x78                  ; 'x'
        j       z,_vs_x
        cp      A,0x58                  ; 'X'
        j       z,_vs_x
        cp      A,0x63                  ; 'c'
        j       z,_vs_c
        cp      A,0x69                  ; 'i'
        j       z,_vs_d
        cp      A,0x66                  ; 'f'
        j       z,_vs_flt
        cp      A,0x65                  ; 'e'
        j       z,_vs_flt
        cp      A,0x67                  ; 'g'
        j       z,_vs_flt
        cp      A,0x45                  ; 'E'
        j       z,_vs_flt
        cp      A,0x47                  ; 'G'
        j       z,_vs_flt
        cp      A,0x6F                  ; 'o'
        j       z,_vs_o
        cp      A,0x70                  ; 'p'
        j       z,_vs_p
        cp      A,0x6E                  ; 'n'
        j       z,_vs_n
        j       _vs_c1                  ; %% et conversion inconnue : le caractère

; ----------------------------------------------------------------------- entiers
_vs_d:
        cp      B,0
        j       nz,_vs_d32
        ld      WA,(XIZ+)
        exts    XWA
        j       _vs_d1
_vs_d32:
        ld      XWA,(XIZ+)
_vs_d1:
        cp      XWA,0
        j       ge,_vs_dpos
        ld      XBC,XWA
        ld      XWA,0
        sub     XWA,XBC
        ld      C,0x2D                  ; '-'
        j       _vs_sg
_vs_dpos:
        ld      C,(XSP+0x0)
        bit     1,C
        j       nz,_vs_plus
        bit     2,C
        j       z,_vs_dec
        ld      C,0x20                  ; ' '
        j       _vs_sg
_vs_plus:
        ld      C,0x2B                  ; '+'
_vs_sg:
        ld      (XSP+0x8),C
        ld      C,1
        ld      (XSP+0x6),C
        j       _vs_dec
_vs_u:
        cp      B,0
        j       nz,_vs_u32
        ld      WA,(XIZ+)
        extz    XWA
        j       _vs_dec
_vs_u32:
        ld      XWA,(XIZ+)
_vs_dec:                                ; XWA en base 10
        ld      BC,(XSP+0x4)
        cp      BC,0
        j       nz,_vs_dc0
        cp      XWA,0
        j       z,_vs_rien              ; précision 0 et valeur 0 : aucun chiffre
_vs_dc0:
        lda     XDE,XSP+0x26
        ld      BC,10
        ld      HL,QWA
        cp      HL,0
        j       z,_vs_dc16
_vs_dc32:                               ; deux divisions 32/16 par chiffre
        ld      HL,QWA
        extz    XHL
        div     XHL,BC                  ; HL = quotient haut, QHL = reste
        ld      QWA,HL
        ld      HL,WA
        div     XHL,BC                  ; HL = quotient bas, QHL = chiffre
        ld      WA,HL
        ld      HL,QHL
        add     L,0x30
        dec     1,XDE
        ld      (XDE),L
        ld      HL,QWA
        cp      HL,0
        j       nz,_vs_dc32
_vs_dc16:                               ; une division par chiffre
        ld      HL,WA
        extz    XHL
        div     XHL,BC
        ld      WA,HL
        ld      HL,QHL
        add     L,0x30
        dec     1,XDE
        ld      (XDE),L
        cp      WA,0
        j       nz,_vs_dc16
        j       _vs_ent
_vs_rien:
        lda     XDE,XSP+0x26
        j       _vs_ent
_vs_x:
        cp      B,0
        j       nz,_vs_x32
        ld      WA,(XIZ+)
        extz    XWA
        j       _vs_x1
_vs_x32:
        ld      XWA,(XIZ+)
_vs_x1:
        ld      L,(XSP+0x7)
        ld      H,0x27                  ; 'a' - '0' - 10
        cp      L,0x58                  ; 'X'
        j       nz,_vs_x2
        ld      H,7                     ; 'A' - '0' - 10
_vs_x2:
        bit     3,(XSP+0x0)
        j       z,_vs_hex
        cp      XWA,0
        j       z,_vs_hex
        ld      C,0x30
        ld      (XSP+0x8),C             ; préfixe "0x" / "0X"
        ld      (XSP+0x9),L
        ld      C,2
        ld      (XSP+0x6),C
        j       _vs_hex
_vs_p:
        cp      B,0
        j       nz,_vs_p32
        ld      WA,(XIZ+)
        extz    XWA
        j       _vs_p1x
_vs_p32:
        ld      XWA,(XIZ+)
_vs_p1x:
        ld      H,7
_vs_hex:                                ; XWA en base 16, H = écart des lettres
        ld      BC,(XSP+0x4)
        cp      BC,0
        j       nz,_vs_hx0
        cp      XWA,0
        j       z,_vs_rien
_vs_hx0:
        lda     XDE,XSP+0x26
_vs_hx1:
        ld      L,A
        and     L,0x0F
        cp      L,10
        j       ult,_vs_hx2
        add     L,H
_vs_hx2:
        add     L,0x30
        dec     1,XDE
        ld      (XDE),L
        srl     4,XWA
        j       nz,_vs_hx1
        j       _vs_ent
_vs_o:
        cp      B,0
        j       nz,_vs_o32
        ld      WA,(XIZ+)
        extz    XWA
        j       _vs_o1
_vs_o32:
        ld      XWA,(XIZ+)
_vs_o1:
        lda     XDE,XSP+0x26
        ld      BC,(XSP+0x4)
        cp      BC,0
        j       nz,_vs_oc1
        cp      XWA,0
        j       z,_vs_oc3
_vs_oc1:
        ld      L,A
        and     L,7
        add     L,0x30
        dec     1,XDE
        ld      (XDE),L
        srl     3,XWA
        j       nz,_vs_oc1
_vs_oc3:
        bit     3,(XSP+0x0)
        j       z,_vs_ent
        dec     1,XDE                   ; %#o : un 0 devant, même devant 0 (kit d'origine)
        ld      L,0x30
        ld      (XDE),L
_vs_ent:                                ; XDE = premier chiffre
        lda     XBC,XSP+0x26
        sub     XBC,XDE                 ; BC = nombre de chiffres
        ld      HL,(XSP+0x4)
        cp      HL,0
        j       lt,_vs_zf
        sub     HL,BC                   ; précision : zéros devant
        j       le,_vs_pose
        ld      (XSP+0xC),HL
        j       _vs_pose
_vs_zf:                                 ; drapeau 0 (sans '-') : zéros jusqu'à la largeur
        ld      A,(XSP+0x0)
        and     A,0x11
        cp      A,0x10
        j       nz,_vs_pose
        ld      HL,(XSP+0x2)
        sub     HL,BC
        ld      A,(XSP+0x6)
        extz    WA
        sub     HL,WA
        j       le,_vs_pose
        ld      (XSP+0xC),HL
_vs_pose:
        cal     _vs_poser
        j       _vs_lit

; ----------------------------------------------------------------------- c s n
_vs_c:
        ld      WA,(XIZ+)
_vs_c1:
        ld      (XSP+0xE),A
        lda     XDE,XSP+0xE
        ld      BC,1
        cal     _vs_poser
        j       _vs_lit
_vs_s:
        ld      XDE,(XIZ+)
        cp      XDE,0
        j       nz,_vs_s1
        ld      XDE,_vs_null
_vs_s1:
        ld      BC,(XSP+0x4)            ; précision = longueur maximale
        cp      BC,0
        j       z,_vs_s3                ; ".0" : rien
        j       gt,_vs_s2
        ld      BC,0xFFFF
_vs_s2:
        ld      XHL,XDE
        ld      A,0
        cpir    A,(XHL+)
        ld      XBC,XHL
        j       nz,_vs_s4               ; pas de zéro dans la limite
        dec     1,XBC
_vs_s4:
        sub     XBC,XDE                 ; BC = longueur
_vs_s3:
        cal     _vs_poser
        j       _vs_lit
_vs_n:
        ld      XHL,XIX
        sub     XHL,(XSP+0x30)
        ld      XDE,(XIZ+)
        cp      B,0
        j       nz,_vs_n32
        ld      (XDE),HL
        j       _vs_lit
_vs_n32:
        ld      (XDE),XHL
        j       _vs_lit

; ----------------------------------------------------------------------- flottants
_vs_flt:
        ld      DE,(XSP+0x4)
        cp      DE,0
        j       ge,_vs_ft1
        ld      DE,6                    ; précision par défaut
_vs_ft1:
        ld      HL,0
        bit     3,(XSP+0x0)
        j       z,_vs_ft2
        ld      L,1                     ; '#'
_vs_ft2:
        ld      C,(XSP+0x7)
        ld      B,0
        ld      W,0
        ld      A,(XSP+0x1)
        cp      A,2
        ld      A,0
        j       nz,_vs_ft3
        ld      A,1                     ; long double
_vs_ft3:
        push    XIX                     ; (la fonction C ne garde pas XIX XIY XIZ)
        push    XIY
        push    XIZ
        push    HL                      ; alt
        push    DE                      ; prec
        push    BC                      ; conv
        push    WA                      ; x
        push    XIZ                     ; octets de l'argument
        ld      XHL,_vs_flot
        push    XHL                     ; out
        cal     ___ngpcraft_flottant
        lda     XSP,XSP+0x10
        pop     XIZ
        pop     XIY
        pop     XIX
        ld      BC,HL                   ; longueur
        ld      A,(XSP+0x1)
        cp      A,2
        j       z,_vs_ft4
        lda     XIZ,XIZ+0x8
        j       _vs_ft5
_vs_ft4:
        lda     XIZ,XIZ+0xA
_vs_ft5:
        ld      A,(___ngpcraft_flottant_neg)
        or      A,A
        j       z,_vs_ft6
        ld      A,0x2D                  ; '-'
        j       _vs_ft8
_vs_ft6:
        ld      A,(XSP+0x0)
        bit     1,A
        j       nz,_vs_ft7
        bit     2,A
        j       z,_vs_ft9
        ld      A,0x20                  ; ' '
        j       _vs_ft8
_vs_ft7:
        ld      A,0x2B                  ; '+'
_vs_ft8:
        ld      (XSP+0x8),A
        ld      A,1
        ld      (XSP+0x6),A
_vs_ft9:
        ld      XDE,_vs_flot
        j       _vs_zf

; ----------------------------------------------------------------------- écriture
; XDE = texte, BC = longueur ; espaces, préfixe, zéros, texte, espaces.
; Cadre : XSP+4 à l'entrée, XSP+6 après le push.
_vs_poser:
        ld      HL,(XSP+0x6)            ; largeur
        sub     HL,BC
        sub     HL,(XSP+0x10)           ; zéros
        ld      A,(XSP+0xA)             ; préfixes
        extz    WA
        sub     HL,WA                   ; HL = espaces (s'il est > 0)
        bit     0,(XSP+0x4)
        j       nz,_po_g                ; aligné à gauche : espaces à la fin
        ld      A,0x20
_po_e:
        cp      HL,0
        j       le,_po_e0
        ld      (XIX+),A
        dec     1,HL
        j       _po_e
_po_e0:
        ld      HL,0
_po_g:
        push    HL
        ld      A,(XSP+0xC)             ; préfixes
        or      A,A
        j       z,_po_z
        ld      W,(XSP+0xE)
        ld      (XIX+),W
        cp      A,1
        j       z,_po_z
        ld      W,(XSP+0xF)
        ld      (XIX+),W
_po_z:
        ld      HL,(XSP+0x12)           ; zéros
        ld      A,0x30
_po_z1:
        cp      HL,0
        j       le,_po_t
        ld      (XIX+),A
        dec     1,HL
        j       _po_z1
_po_t:
        cp      BC,0
        j       z,_po_f
        ld      XHL,XDE
        ld      XDE,XIX
        ldir    (XDE+),(XHL+)
        ld      XIX,XDE
_po_f:
        pop     HL
        ld      A,0x20
_po_f1:
        cp      HL,0
        j       le,_po_r
        ld      (XIX+),A
        dec     1,HL
        j       _po_f1
_po_r:
        ret

        end
