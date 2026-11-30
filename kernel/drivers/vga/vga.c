#include "drivers/vga/vga.h"
#include <stdint.h>

static volatile uint16_t *const vga = (volatile uint16_t *)(uintptr_t)VGA_ADDRESS;
static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;

void vga_clear(uint8_t color)
{
    uint16_t blank = (uint16_t)((color << 8) | ' ');

    for (uint32_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga[i] = blank;
    }
}

void vga_put_at(char c, uint8_t row, uint8_t col, uint8_t color)
{
    vga[row * VGA_WIDTH + col] = (uint16_t)((color << 8) | c);
}

static void vga_scroll(uint8_t color)
{
    /* Shift rows 1-24 up to 0-23 */
    for (uint32_t i = 0; i < VGA_WIDTH * (VGA_HEIGHT - 1); i++) {
        vga[i] = vga[i + VGA_WIDTH];
    }

    /* Clear the last row with spaces of the given color. */
    for (uint8_t i = 0; i < VGA_WIDTH; i++) {
        vga[(VGA_HEIGHT - 1) * VGA_WIDTH + i] = (uint16_t)((color << 8) | ' ');
    }
}

void vga_putc(char c, uint8_t color)
{
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else {
        vga_put_at(c, cursor_y, cursor_x, color);
        cursor_x++;

        if (cursor_x == VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }

    if (cursor_y == VGA_HEIGHT) {
        vga_scroll(color);
        cursor_y = VGA_HEIGHT - 1;
    }
}

void vga_puts(const char *str, uint8_t color)
{
    while (*str) {
        vga_putc(*str, color);
        str++;
    }
}