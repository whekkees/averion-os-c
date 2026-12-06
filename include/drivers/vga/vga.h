#ifndef AVERION_VGA_H
#define AVERION_VGA_H

#include <stdint.h>

#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25
enum vga_color {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE,
    VGA_COLOR_GREEN,
    VGA_COLOR_CYAN,
    VGA_COLOR_RED,
    VGA_COLOR_MAGENTA,
    VGA_COLOR_BROWN,
    VGA_COLOR_LIGHT_GREY,
    VGA_COLOR_DARK_GREY,
    VGA_COLOR_LIGHT_BLUE,
    VGA_COLOR_LIGHT_GREEN,
    VGA_COLOR_LIGHT_CYAN,
    VGA_COLOR_LIGHT_RED,
    VGA_COLOR_LIGHT_MAGENTA,
    VGA_COLOR_YELLOW,
    VGA_COLOR_WHITE
};

#define VGA_ATTR(fg, bg) ((uint8_t)((uint8_t)(fg) | ((uint8_t)(bg) << 4)))
#define VGA_COLOR_DEFAULT VGA_ATTR(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK)


void vga_clear(uint8_t color);
void vga_put_at(char c, uint8_t row, uint8_t col, uint8_t color);
void vga_putc(char c, uint8_t color);
void vga_puts(const char *str, uint8_t color);
void vga_update_cursor(void);
void vga_set_cursor_enabled(int enabled);
void vga_set_cursor_position(uint8_t row, uint8_t col);
void vga_set_cursor_shape(uint8_t scanline_start, uint8_t scanline_end);

#endif
