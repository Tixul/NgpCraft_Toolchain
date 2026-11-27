; strtol.asm - long strtol(const char *s, char **end, int base) ; hors de
; [LONG_MIN, LONG_MAX] : errno = ERANGE et la borne.
; Bibliothèque C NgpCraft, écrite de zéro. (Même lecture que strtoul.asm, recopiée.)
; Règles du kit d'origine (relevées en boîte noire) : le pointeur de fin part de s ; les
; blancs sautés ne le déplacent pas, un signe ou un préfixe « 0x » si (même sans chiffre
; derrière), chaque chiffre aussi. Base < 0 ou > 36 : rien n'est lu. Base 1 : '0' est un
; chiffre, et il déborde. Aucun chiffre valable mais un chiffre décimal : la fin est après
; les blancs. Débordement exact : produit 32 x 16 bits.
; Registres : XIX = p, XWA = valeur, BC = base, D bit 0 '-', bit 1 débordement, bit 2 chiffre
; lu, E = chiffre, XIY / XHL = produits. Pile : +0 fin avant les chiffres, +4 s.

        $MAXIMUM
        module  strtol_asm
        public  _strtol
        extern  large _errno

f_code  section code large align=2,2

_strtol:
        ld      XHL,(XSP+0x4)           ; s
        ld      BC,(XSP+0xC)            ; base
        push    XHL
        push    XHL
        ld      XIX,XHL
        ld      D,0
        ld      XWA,0
        cp      BC,36
        j       ugt,_stl_fin             ; base < 0 ou > 36 : rien
_stl_bl:
        ld      A,(XIX)
        cp      A,0x20
        j       z,_stl_bi
        sub     A,9
        cp      A,5
        j       uge,_stl_sg
_stl_bi:
        inc     1,XIX
        j       _stl_bl
_stl_sg:
        ld      A,(XIX)
        cp      A,0x2D                  ; '-'
        j       nz,_stl_pl
        set     0,D
        j       _stl_sg1
_stl_pl:
        cp      A,0x2B                  ; '+'
        j       nz,_stl_pf
_stl_sg1:
        inc     1,XIX
        ld      (XSP),XIX
        ld      A,(XIX)
_stl_pf:
        cp      BC,0
        j       z,_stl_p0
        cp      BC,16
        j       nz,_stl_ch
_stl_p0:
        cp      A,0x30                  ; '0'
        j       nz,_stl_p10
        ld      A,(XIX+0x1)
        or      A,0x20
        cp      A,0x78                  ; 'x'
        j       nz,_stl_p8
        lda     XIX,XIX+0x2
        ld      (XSP),XIX
        ld      BC,16
        j       _stl_ch
_stl_p8:
        cp      BC,0
        j       nz,_stl_ch
        ld      BC,8
        j       _stl_ch
_stl_p10:
        cp      BC,0
        j       nz,_stl_ch
        ld      BC,10
_stl_ch:
        ld      XWA,0
_stl_l:
        ld      L,(XIX)
        sub     L,0x30
        j       c,_stl_lfin              ; sous '0' (le zéro final compris)
        cp      L,10
        j       ult,_stl_d
        cp      C,11
        j       ult,_stl_lfin            ; base <= 10 : pas de lettre
        ld      L,(XIX)
        or      L,0x20
        sub     L,0x61
        cp      L,26
        j       uge,_stl_lfin
        add     L,10
_stl_d:
        cp      L,C
        j       uge,_stl_lfin            ; chiffre >= base
        set     2,D
        bit     1,D
        j       nz,_stl_suiv             ; déjà débordé : on lit seulement
        cp      BC,2
        j       ult,_stl_deb             ; base 1
        ld      E,L
        ld      HL,QWA
        mul     XHL,BC                  ; haut * base
        cp      XHL,0x10000
        j       uge,_stl_deb
        sll     16,XHL
        ld      IY,WA
        mul     XIY,BC                  ; bas * base
        add     XIY,XHL
        j       c,_stl_deb
        ld      XWA,XIY
        ld      L,E
        ld      H,0
        extz    XHL
        add     XWA,XHL
        j       nc,_stl_suiv
_stl_deb:
        set     1,D
_stl_suiv:
        inc     1,XIX
        j       _stl_l
_stl_lfin:
        bit     2,D
        j       z,_stl_rien
        ld      XHL,XIX
        j       _stl_fin2
_stl_rien:                               ; aucun chiffre valable
        ld      XHL,(XSP)
        cp      XHL,(XSP+0x4)
        j       nz,_stl_fin2
        ld      E,(XIX)                 ; mais un chiffre décimal : fin après les blancs
        sub     E,0x30
        cp      E,10
        j       uge,_stl_fin2
        ld      XHL,XIX
        j       _stl_fin2
_stl_fin:
        ld      XHL,(XSP)
_stl_fin2:
        lda     XSP,XSP+0x8
        ld      XBC,(XSP+0x8)           ; end
        cp      XBC,0
        j       z,_stl_r
        ld      (XBC),XHL
_stl_r:
        bit     0,D
        j       nz,_stl_neg
        bit     1,D
        j       nz,_stl_max
        cp      XWA,0x7FFFFFFF
        j       ugt,_stl_max
        ld      XHL,XWA
        ret
_stl_max:
        ldw     (_errno),34             ; ERANGE
        ld      XHL,0x7FFFFFFF
        ret
_stl_neg:
        bit     1,D
        j       nz,_stl_min
        cp      XWA,0x80000000
        j       ugt,_stl_min
        ld      XHL,0
        sub     XHL,XWA
        ret
_stl_min:
        ldw     (_errno),34
        ld      XHL,0x80000000
        ret

        end
