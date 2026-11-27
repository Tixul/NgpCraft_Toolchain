; strtod.asm - double strtod(const char *s, char **end).
; Bibliothèque C NgpCraft, écrite de zéro. Une fonction qui rend un double reçoit du
; compilateur un pointeur caché vers le résultat, en PREMIER argument :
;   strtod(double *r, const char *s, char **end)
; Blancs sautés, puis rejet immédiat si le caractère ne peut pas commencer un nombre ;
; sinon la lecture (exacte) est faite par __ngpcraft_lire_double (lire_double.c).
; Pas de nombre : résultat +0 et *end = s. Convention C du kit : seul XIZ est gardé.

        $MAXIMUM
        module  strtod_asm
        public  _strtod
        extern  large ___ngpcraft_lire_double

f_code  section code large align=2,2

_strtod:
        ld      XHL,(XSP+0x8)           ; s
_std_b:
        ld      A,(XHL)
        cp      A,0x20
        j       z,_std_i
        sub     A,9
        cp      A,5
        j       uge,_std_t              ; ni ' ' ni \t \n \v \f \r
_std_i:
        inc     1,XHL
        j       _std_b
_std_t:
        ld      A,(XHL)
        sub     A,0x30
        cp      A,10
        j       ult,_std_ok             ; chiffre
        ld      A,(XHL)
        cp      A,0x2E                  ; '.'
        j       z,_std_ok
        cp      A,0x2D                  ; '-'
        j       z,_std_ok
        cp      A,0x2B                  ; '+'
        j       z,_std_ok
_std_rien:
        ld      XDE,(XSP+0x4)           ; r = +0
        ld      XWA,0
        ld      (XDE),XWA
        ld      (XDE+0x4),XWA
        ld      XHL,(XSP+0x8)           ; *end = s
        j       _std_fin
_std_ok:
        push    XHL                     ; début du nombre
        ld      XWA,(XSP+0x8)           ; r
        push    XWA
        ld      WA,0x7FFF               ; largeur : sans limite
        push    WA
        push    XHL
        cal     ___ngpcraft_lire_double
        lda     XSP,XSP+0xA
        pop     XDE
        cp      HL,0
        j       z,_std_rien
        ld      WA,HL
        extz    XWA
        ld      XHL,XDE
        add     XHL,XWA                 ; fin du nombre
_std_fin:
        ld      XDE,(XSP+0xC)           ; end
        cp      XDE,0
        ret     z
        ld      (XDE),XHL
        ret

        end
