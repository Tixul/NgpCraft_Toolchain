; lfind.asm - void *lfind(const void *key, const void *base, unsigned long *count,
;                 unsigned long size, int (*cmp)(const void *, const void *)).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; XWA, XBC, XDE, XHL (et ce que modifie la fonction de comparaison) ; XIZ sauvé.

        $MAXIMUM
        module  lfind_asm
        public  _lfind

f_code  section code large align=2,2

_lfind:
        push    XIZ
        ld      XHL,(XSP+0x10)
        ld      XWA,(XHL)
        push    XWA                     ; (XSP) = éléments restants
        ld      XIZ,(XSP+0x10)          ; base
        cp      XWA,0
        j       z,_lfd_null
_lfd_boucle:
        push    XIZ
        ld      XWA,(XSP+0x10)          ; clé
        push    XWA
        ld      XWA,(XSP+0x24)          ; fonction de comparaison
        call    XWA
        inc     0x8,XSP
        cp      HL,0
        j       z,_lfd_trouve
        ld      XWA,(XSP+0x18)          ; taille
        add     XIZ,XWA
        ld      XWA,(XSP)
        sub     XWA,1
        ld      (XSP),XWA
        j       nz,_lfd_boucle
_lfd_null:
        ld      XHL,0
        j       _lfd_fin
_lfd_trouve:
        ld      XHL,XIZ
_lfd_fin:
        inc     0x4,XSP
        pop     XIZ
        ret

        end
