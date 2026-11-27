; fmemcpy.asm - _fmemcpy : version « far » de memcpy (déclarée par les en-têtes du kit d'origine).
; Sur NGPC tous les pointeurs font 32 bits : c'est la même fonction.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  fmemcpy_alias
        public  ___fmemcpy
        extern  large _memcpy

f_code  section code large align=2,2

___fmemcpy:
        jp      _memcpy

        end
