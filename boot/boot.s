; SPDX-License-Identifier: GPL-2.0-only

BITS 32

section .multiboot
align 4

MULTIBOOT_MAGIC equ 0x1BADB002
MULTIBOOT_FLAGS equ 0x00000003
MULTIBOOT_CHECKSUM equ -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)

dd MULTIBOOT_MAGIC
dd MULTIBOOT_FLAGS
dd MULTIBOOT_CHECKSUM


section .text
align 16

global start
extern kernel_main

start:
    cli
    cld

    mov esp, stack_top

    push ebx
    push eax

    call kernel_main

.hang:
    cli
    hlt
    jmp .hang


section .bss
align 16

stack_bottom:
    resb 65536
stack_top: