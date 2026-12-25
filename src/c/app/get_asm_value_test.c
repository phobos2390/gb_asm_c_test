#include <gb/gb.h>
#include <stdio.h>
#include <defines.h>
#include <stdint.h>

// Declare the external assembly function
extern uint8_t get_asm_value(void);
extern void set_asm_value(uint8_t asm_val);
extern uint8_t my_asm_var;

void main(void) 
{
    my_asm_var = 3;
    set_asm_value(my_asm_var);
    uint8_t val = get_asm_value();
    my_asm_var = 0x42;

    printf("Hello Game Boy!\n");
    printf("Asm Val: %d\n", val);
    printf("My Asm global\nVal: %x\n", my_asm_var);

    while(LOOP_FOREVER)
    {
        wait_vbl_done();
    }
}