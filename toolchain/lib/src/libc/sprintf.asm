; sprintf.asm - int sprintf(char *buf, const char *fmt, ...) = vsprintf(buf, fmt, &...).
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  sprintf_asm
        public  _sprintf
        extern  large _vsprintf

f_code  section code large align=2,2

_sprintf:
        lda     XWA,XSP+0xC             ; va_list : premier argument variable
        push    XWA
        ld      XWA,(XSP+0xC)           ; fmt
        push    XWA
        ld      XWA,(XSP+0xC)           ; buf
        push    XWA
        cal     _vsprintf
        lda     XSP,XSP+0xC
        ret

        end
