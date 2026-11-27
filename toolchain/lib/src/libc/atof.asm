; atof.asm - double atof(const char *s) = strtod(s, NULL).
; Bibliothèque C NgpCraft, écrite de zéro. Pointeur caché du résultat en PREMIER argument :
;   atof(double *r, const char *s)

        $MAXIMUM
        module  atof_asm
        public  _atof
        extern  large _strtod

f_code  section code large align=2,2

_atof:
        ld      XWA,0
        push    XWA                     ; end = NULL
        ld      XWA,(XSP+0xC)           ; s
        push    XWA
        ld      XWA,(XSP+0xC)           ; r
        push    XWA
        cal     _strtod
        lda     XSP,XSP+0xC
        ret

        end
