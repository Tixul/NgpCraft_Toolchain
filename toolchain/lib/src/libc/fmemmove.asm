; fmemmove.asm - _fmemmove : version « far » de memmove (déclarée par les en-têtes du kit d'origine).
; Sur NGPC tous les pointeurs font 32 bits : c'est la même fonction.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  fmemmove_alias
        public  ___fmemmove
        extern  large _memmove

f_code  section code large align=2,2

___fmemmove:
        jp      _memmove

        end
