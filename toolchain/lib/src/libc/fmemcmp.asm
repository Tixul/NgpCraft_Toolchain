; fmemcmp.asm - _fmemcmp : version « far » de memcmp (déclarée par les en-têtes du kit d'origine).
; Sur NGPC tous les pointeurs font 32 bits : c'est la même fonction.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  fmemcmp_alias
        public  ___fmemcmp
        extern  large _memcmp

f_code  section code large align=2,2

___fmemcmp:
        jp      _memcmp

        end
