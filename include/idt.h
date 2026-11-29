#ifndef AVERION_IDT_H
#define AVERION_IDT_H

#include <stdint.h>

typedef struct idt_ptr_t {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed)) idt_ptr_t;

typedef struct idt_entry_t {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t zero;
    uint8_t type_attributes;
    uint16_t offset_high;
} __attribute__((packed)) idt_entry_t;

void idt_init(void);
void idt_set_descriptor ( uint8_t num_entry , void * isr_address , uint8_t flags );  
extern void idt_load(idt_ptr_t *idtr);
#endif