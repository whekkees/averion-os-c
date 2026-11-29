format ELF
use32

public idt_load

idt_load:
    mov eax, [esp + 4]
    lidt [eax]
    ret