#include <stdint.h>
#include "/drivers/vga/vga.h"
#include "panic.h"
#include "pagging.h"
#include "gdt.h"
#include "idt.h"

void kernel_halt(void);

void kernel_main(uint32_t magic, uint32_t mbi_addr)
{
    (void)mbi_addr;

    if (magic != 0x2BADB002) {
        panic();
    }

    gdt_init();
    
    idt_init();
    
    pagging_init();

    pagging_start();
    
    kernel_halt();

    vga_clear(0x07);
    vga_set_cursor_enabled(1);
}

void kernel_halt(void)
{
    while (1) {
        __asm__ volatile ("cli; hlt");
    }
}