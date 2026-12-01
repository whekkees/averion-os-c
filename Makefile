
CC = gcc
LD = ld
NASM = nasm
FASM = fasm

BUILD = build

CFLAGS = -m32 -std=gnu11 -ffreestanding -fno-stack-protector \
         -fno-pic -fno-pie -mno-mmx -mno-sse -mno-sse2 \
         -msoft-float -Wall -Wextra -Iinclude -Ilibc/include

LDFLAGS = -m elf_i386 -T linker.ld -nostdlib \
          -z max-page-size=0x1000

C_SOURCES = \
	kernel/kernel.c \
	kernel/panic.c \
	kernel/arch/i386/gdt.c \
	kernel/arch/i386/io.c \
	kernel/arch/i386/pagging.c \
	kernel/arch/i386/idt.c \
	kernel/arch/i386/isr.c \
	kernel/drivers/vga/vga.c \

ASM_SOURCES = boot/boot.s

FASM_SOURCES = \
    kernel/arch/i386/gdt_flush.asm \
    kernel/arch/i386/pagging_enable.asm \
    kernel/arch/i386/idt_load.asm \
    kernel/arch/i386/isr_stubs.asm

C_OBJECTS = $(patsubst %.c,$(BUILD)/%.o,$(C_SOURCES))
ASM_OBJECTS = $(patsubst %.s,$(BUILD)/%.o,$(ASM_SOURCES))
FASM_OBJECTS = $(patsubst %.asm,$(BUILD)/%.o,$(FASM_SOURCES))

OBJECTS = $(C_OBJECTS) $(ASM_OBJECTS) $(FASM_OBJECTS)

.PHONY: all clean

all: $(BUILD)/kernel.elf

$(BUILD)/kernel.elf: $(OBJECTS)
	$(LD) $(LDFLAGS) -o $@ $(OBJECTS)

$(BUILD)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.s
	mkdir -p $(dir $@)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/%.o: %.asm
	mkdir -p $(dir $@)
	$(FASM) $< $@

clean:
	rm -rf $(BUILD)
