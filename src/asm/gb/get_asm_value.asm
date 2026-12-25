.area _DATA
.globl _my_asm_var
_my_asm_var::
    .ds 1               ; Reserve 1 byte in RAM
_internal_asm_val::
    .ds 1

.area _CODE
; A simple assembly function that returns the number 42
; In GBDK/SDCC, 8-bit return values are placed in the 'E' register.
.globl _get_asm_value
_get_asm_value::
    push af
    ld a, (_internal_asm_val)
    ld e, a
    pop af
    ret

; A simple assembly function that returns the number 42
; In GBDK/SDCC, 8-bit return values are placed in the 'E' register.
.globl _set_asm_value
_set_asm_value::
    ld (_internal_asm_val), a
    ret
