#include "idt.h"

extern void isr0(void);
extern void isr1(void);
extern void isr2(void);
extern void isr3(void);
extern void isr4(void);
extern void isr5(void);
extern void isr6(void);
extern void isr7(void);
extern void isr8(void);
extern void isr9(void);
extern void isr10(void);
extern void isr11(void);
extern void isr12(void);
extern void isr13(void);
extern void isr14(void);
extern void isr15(void);
extern void isr16(void);
extern void isr17(void);
extern void isr18(void);
extern void isr19(void);
extern void isr20(void);
extern void isr21(void);
extern void isr22(void);
extern void isr23(void);
extern void isr24(void);
extern void isr25(void);
extern void isr26(void);
extern void isr27(void);
extern void isr28(void);
extern void isr29(void);
extern void isr30(void);
extern void isr31(void);

#define IDT_MAX_DESCRIPTORS 256
#define IDT_16_BYTE 0x10
#define IDT_8_BIT 0xFF
#define IDT_16_BIT 0xFFFF
#define IDT_SELECTOR 0x08
#define IDT_ZERO 0
#define IDT_ATTRIBUTES 0x8E

static idt_entry_t idt_entries[IDT_MAX_DESCRIPTORS] __attribute__((aligned(IDT_16_BYTE)));
static idt_ptr_t idtr;

static void (*isr_handlers[32])(void) = {
    isr0, isr1, isr2, isr3, isr4, isr5, isr6, isr7,
    isr8, isr9, isr10, isr11, isr12, isr13, isr14, isr15,
    isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23,
    isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31
};

void idt_init(void) {
    idtr.limit = sizeof(idt_entries) - 1;
    idtr.base = (uint32_t) (uintptr_t) &idt_entries[0];
    for (uint8_t i = 0; i < 32; i++) {
        idt_set_descriptor(i, (void *)isr_handlers[i], IDT_ATTRIBUTES);
    }

    idt_load(&idtr);
}

void idt_set_descriptor ( uint8_t num_entry , void * isr_address , uint8_t type_attributes ) {
    idt_entry_t *entries = &idt_entries[num_entry];

    uint32_t adress = (uint32_t) (uintptr_t) isr_address;
    entries->offset_low = adress & IDT_16_BIT;
    entries->selector = IDT_SELECTOR;
    entries->zero = IDT_ZERO;
    entries->type_attributes = type_attributes;
    entries->offset_high = (adress >> 16) & IDT_16_BIT;
} 
