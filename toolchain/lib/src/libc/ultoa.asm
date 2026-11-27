; ultoa.asm - char *ultoa(unsigned long value, char *buf, int base) ; base 2..36, chiffres en
; minuscules ; une division matérielle par chiffre tant que la valeur tient sur 16 bits,
; deux (32/16) au-delà.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; XWA, XBC, XDE, XHL, XIX modifiés (convention C du kit : seul XIZ est gardé).

        $MAXIMUM
        module  ultoa_asm
        public  _ultoa

f_code  section code large align=2,2

_ultoa:
        ld      XWA,(XSP+0x4)
        ld      XIX,(XSP+0x8)
        ld      BC,(XSP+0xC)
        cp      BC,2
        j       ult,_ula_vide
        cp      BC,36
        j       ugt,_ula_vide
        lda     XSP,XSP-0x22
        lda     XDE,XSP+0x22            ; chiffres écrits à l'envers, sous cette adresse
_ula_div:
        ld      HL,QWA
        cp      HL,0
        j       z,_ula_16
        extz    XHL
        div     XHL,BC                  ; HL = quotient haut, QHL = r1
        ld      QWA,HL
        ld      HL,WA                   ; XHL = (r1 << 16) | bas
        div     XHL,BC                  ; HL = quotient bas, QHL = chiffre
        ld      WA,HL
        j       _ula_chiffre
_ula_16:
        ld      HL,WA
        extz    XHL
        div     XHL,BC
        ld      WA,HL                   ; QWA reste nul
_ula_chiffre:
        ld      HL,QHL
        cp      L,10
        j       ult,_ula_dec
        add     L,0x27                  ; 'a' - '0' - 10
_ula_dec:
        add     L,0x30
        dec     1,XDE
        ld      (XDE),L
        cp      XWA,0
        j       nz,_ula_div
        lda     XHL,XSP+0x22
_ula_copie:
        ld      A,(XDE+)
        ld      (XIX+),A
        cp      XDE,XHL
        j       ult,_ula_copie
        lda     XSP,XSP+0x22
_ula_vide:
        ld      A,0
        ld      (XIX),A
        ld      XHL,(XSP+0x8)
        ret

        end
