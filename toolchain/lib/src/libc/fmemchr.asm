; fmemchr.asm - _fmemchr : version « far » de memchr (déclarée par les en-têtes du kit d'origine).
; Sur NGPC tous les pointeurs font 32 bits : c'est la même fonction.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  fmemchr_alias
        public  ___fmemchr
        extern  large _memchr

f_code  section code large align=2,2

___fmemchr:
        jp      _memchr

        end
