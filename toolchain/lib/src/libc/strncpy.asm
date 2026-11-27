; strncpy.asm - char *strncpy(char *dst, const char *src, unsigned long n) ; compte de 32 bits
; comme le kit d'origine ; complète par des zéros.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strncpy_asm
        public  _strncpy

f_code  section code large align=2,2

_strncpy:
        ld      XDE,(XSP+0x4)
        ld      XHL,(XSP+0x8)
        ld      XBC,(XSP+0xC)
        cp      XBC,0
        j       z,_sny_fin
        ld      WA,QBC
        cp      WA,0
        j       nz,_sny_long
_sny_copie:                             ; compte < 0x10000 : djnz sur BC
        ld      A,(XHL+)
        ld      (XDE+),A
        cp      A,0
        j       z,_sny_z16
        djnz    BC,_sny_copie
        j       _sny_fin
_sny_z16:
        djnz    BC,_sny_z16b
        j       _sny_fin
_sny_z16b:
        ld      (XDE+),A
        djnz    BC,_sny_z16b
        j       _sny_fin
_sny_long:                              ; compte de 32 bits
        ld      A,(XHL+)
        ld      (XDE+),A
        cp      A,0
        j       z,_sny_zl
        sub     XBC,1
        j       nz,_sny_long
        j       _sny_fin
_sny_zl:
        sub     XBC,1
        j       z,_sny_fin
        ld      (XDE+),A
        j       _sny_zl
_sny_fin:
        ld      XHL,(XSP+0x4)
        ret

        end
