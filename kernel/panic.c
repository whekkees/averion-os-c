#include "panic.h"

void panic(void) {
    while(1) {
        __asm__ volatile ("cli; hlt");
    }
}