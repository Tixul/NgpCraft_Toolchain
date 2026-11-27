; pile_courante.asm - char *__ngpcraft_pile(void) : le pointeur de pile de l'appelant
; (pour malloc : le tas s'arrête 512 octets en dessous). Bibliothèque C NgpCraft, écrite de
; zéro. (En C, « return &locale; » est mal compilé par le compilateur v2 : voir
; DEFAUTS_TROUVES.md, défaut 13.)

        $MAXIMUM
        module  pile_courante
        public  ___ngpcraft_pile

f_code  section code large align=2,2

___ngpcraft_pile:
        lda     XHL,XSP+0x4
        ret

        end
