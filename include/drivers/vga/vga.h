#ifndef AVERION_VGA_H
#define AVERION_VGA_H

#include <stdint.h>

#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

void vga_clear(uint8_t color);
void vga_put_at(char c, uint8_t row, uint8_t col, uint8_t color);
void vga_putc(char c, uint8_t color);
void vga_puts(const char *str, uint8_t color);

#endif