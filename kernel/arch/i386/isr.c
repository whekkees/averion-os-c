#include <stdint.h>
#include "../../panic.h"cd 

volatile uint32_t last_interrupt;
volatile uint32_t last_error_code;
void isr_handler(uint32_t interrupt, uint32_t error_code)
{
    last_interrupt = interrupt;
    last_error_code = error_code;

    panic();
}