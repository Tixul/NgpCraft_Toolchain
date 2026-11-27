; fmemccpy.asm - _fmemccpy : version « far » de memccpy (déclarée par les en-têtes du kit d'origine).
; Sur NGPC tous les pointeurs font 32 bits : c'est la même fonction.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  fmemccpy_alias
        public  ___fmemccpy
        extern  large _memccpy

f_code  section code large align=2,2

___fmemccpy:
        jp      _memccpy

        end
