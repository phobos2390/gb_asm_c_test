#include <stdint.h>

uint8_t my_asm_var;
static uint8_t internal_asm_value;

uint8_t get_asm_value()
{
    return internal_asm_value;
}

void set_asm_value(uint8_t value)
{
    internal_asm_value = value;
}