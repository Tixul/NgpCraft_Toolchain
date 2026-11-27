; lsearch.asm - void *lsearch(const void *key, void *base, unsigned long *count,
;                   unsigned long size, int (*cmp)(const void *, const void *)) ;
; ajoute la clé en fin de tableau si elle est absente.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; XWA, XBC, XDE, XHL (et ce que modifie la fonction de comparaison) ; XIZ sauvé.

        $MAXIMUM
        module  lsearch_asm
        public  _lsearch

f_code  section code large align=2,2

_lsearch:
        push    XIZ
        ld      XHL,(XSP+0x10)
        ld      XWA,(XHL)
        push    XWA                     ; (XSP) = éléments restants
        ld      XIZ,(XSP+0x10)          ; base
        cp      XWA,0
        j       z,_lsr_ajout
_lsr_boucle:
        push    XIZ
        ld      XWA,(XSP+0x10)          ; clé
        push    XWA
        ld      XWA,(XSP+0x24)          ; fonction de comparaison
        call    XWA
        inc     0x8,XSP
        cp      HL,0
        j       z,_lsr_trouve
        ld      XWA,(XSP+0x18)          ; taille
        add     XIZ,XWA
        ld      XWA,(XSP)
        sub     XWA,1
        ld      (XSP),XWA
        j       nz,_lsr_boucle
        j       _lsr_ajout
_lsr_null:
        ld      XHL,0
        j       _lsr_fin

_lsr_ajout:
        ld      XDE,XIZ
        ld      XHL,(XSP+0xC)           ; clé
        ld      BC,(XSP+0x18)           ; taille
        cp      BC,0
        j       z,_lsr_compte
        ldir    (XDE+),(XHL+)
_lsr_compte:
        ld      XHL,(XSP+0x14)
        ld      XWA,(XHL)
        inc     1,XWA
        ld      (XHL),XWA
        ld      XHL,XIZ
        j       _lsr_fin
_lsr_trouve:
        ld      XHL,XIZ
_lsr_fin:
        inc     0x4,XSP
        pop     XIZ
        ret

        end
