format ELF
use32

extrn isr_handler

macro ISR_NOERR num {
    public isr#num
    isr#num:
        cli
        push 0
        push num
        jmp isr_common
}

macro ISR_ERR num {
    public isr#num
    isr#num:
        cli
        push num
        jmp isr_common
}

isr_common:
    cli
    pusha
    cld
    push dword [esp + 36] ; error code
    push dword [esp + 36] ; номер исключения

    call isr_handler
    add esp, 8
    .halt:
     cli
     hlt
     jmp .halt

ISR_NOERR 0
ISR_NOERR 1

ISR_NOERR 2
ISR_NOERR 3
ISR_NOERR 4
ISR_NOERR 5
ISR_NOERR 6
ISR_NOERR 7

ISR_ERR 8
ISR_NOERR 9
ISR_ERR 10
ISR_ERR 11
ISR_ERR 12
ISR_ERR 13
ISR_ERR 14
ISR_NOERR 15
ISR_NOERR 16
ISR_ERR 17
ISR_NOERR 18
ISR_NOERR 19
ISR_ERR 20
ISR_ERR 21
ISR_NOERR 22
ISR_NOERR 23
ISR_NOERR 24
ISR_NOERR 25
ISR_NOERR 26
ISR_NOERR 27
ISR_NOERR 28
ISR_ERR 29
ISR_ERR 30
ISR_NOERR 31