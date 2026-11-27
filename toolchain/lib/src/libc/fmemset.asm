; fmemset.asm - _fmemset : version « far » de memset (déclarée par les en-têtes du kit d'origine).
; Sur NGPC tous les pointeurs font 32 bits : c'est la même fonction.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  fmemset_alias
        public  ___fmemset
        extern  large _memset

f_code  section code large align=2,2

___fmemset:
        jp      _memset

        end
