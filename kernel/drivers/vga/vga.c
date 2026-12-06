#include "io.h"
#include "drivers/vga/vga.h"
#include <stdint.h>

#define VGA_CRT_INDEX_PORT 0x3D4
#define VGA_CRT_DATA_PORT  0x3D5

#define VGA_CURSOR_SCANLINE_START_REG 0x0A
#define VGA_CURSOR_SCANLINE_END_REG 0x0B
#define VGA_CURSOR_LOCATION_HIGH_REG 0x0E
#define VGA_CURSOR_LOCATION_LOW_REG 0x0F

#define VGA_TAB_SIZE 8

static volatile uint16_t *const vga = (volatile uint16_t *)(uintptr_t)VGA_ADDRESS;
static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;

static uint8_t vga_crtc_read(uint8_t reg) { 
    outb(VGA_CRT_INDEX_PORT, reg);
    return inb(VGA_CRT_DATA_PORT);
}

static void vga_crtc_write(uint8_t reg, uint8_t value) { 
    outb(VGA_CRT_INDEX_PORT, reg);
    outb(VGA_CRT_DATA_PORT, value);
}

void vga_clear(uint8_t color) {
    uint16_t blank = (uint16_t)((color << 8) | ' ');

    for (uint32_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga[i] = blank;
    }
    cursor_x = 0;
    cursor_y = 0;
    vga_update_cursor();
}

void vga_put_at(char c, uint8_t row, uint8_t col, uint8_t color) {
    if (row >= VGA_HEIGHT || col >= VGA_WIDTH){
        return;
    }
    
    vga[row * VGA_WIDTH + col] = (uint16_t)((color << 8) | (uint8_t)c);
}

static void vga_scroll(uint8_t color) {
    /* Shift rows 1-24 up to 0-23 */
    for (uint32_t i = 0; i < VGA_WIDTH * (VGA_HEIGHT - 1); i++) {
        vga[i] = vga[i + VGA_WIDTH];
    }

    /* Clear the last row with spaces of the given color. */
    for (uint8_t i = 0; i < VGA_WIDTH; i++) {
        vga[(VGA_HEIGHT - 1) * VGA_WIDTH + i] = (uint16_t)((color << 8) | ' ');
    }
}

void vga_putc(char c, uint8_t color) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else if (c == '\t') {
        cursor_x = (uint8_t)((cursor_x + VGA_TAB_SIZE) & ~(VGA_TAB_SIZE - 1));

        if (cursor_x >= VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            vga_put_at(' ', cursor_y, cursor_x, color);
        }
    } else if ((uint8_t)c >= 0x20) {
        vga_put_at(c, cursor_y, cursor_x, color);
        cursor_x++;

        if (cursor_x == VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }

    if (cursor_y >= VGA_HEIGHT) {
        vga_scroll(color);
        cursor_y = VGA_HEIGHT - 1;
    }

    vga_update_cursor();
}

void vga_puts(const char *str, uint8_t color) {
    while (*str) {
        vga_putc(*str, color);
        str++;
    }
}

void vga_update_cursor(void) {
    uint16_t offset = (uint16_t)(cursor_y * VGA_WIDTH + cursor_x);

    vga_crtc_write(VGA_CURSOR_LOCATION_HIGH_REG, (uint8_t)(offset >> 8));
    vga_crtc_write(VGA_CURSOR_LOCATION_LOW_REG, (uint8_t)(offset & 0xFF));
}

void vga_set_cursor_position(uint8_t row, uint8_t col) {
    if (row >= VGA_HEIGHT) {
        row = VGA_HEIGHT - 1;
    }

    if (col >= VGA_WIDTH) {
        col = VGA_WIDTH - 1;
    }

    cursor_y = row;
    cursor_x = col;

    vga_update_cursor();
}

void vga_set_cursor_shape(uint8_t scanline_start, uint8_t scanline_end) {
    uint8_t start = vga_crtc_read(VGA_CURSOR_SCANLINE_START_REG);
    uint8_t end = vga_crtc_read(VGA_CURSOR_SCANLINE_END_REG);

    vga_crtc_write(VGA_CURSOR_SCANLINE_START_REG,
                (uint8_t)((start & 0xE0) | (scanline_start & 0x1F)));
    vga_crtc_write(VGA_CURSOR_SCANLINE_END_REG,
                (uint8_t)((end & 0xE0) | (scanline_end & 0x1F)));
}

void vga_set_cursor_enabled(int enabled) {
    uint8_t scanline = vga_crtc_read(VGA_CURSOR_SCANLINE_END_REG);

    if (enabled) {
        scanline = (uint8_t)(scanline & ~0x20);
    } else {
        scanline = (uint8_t)(scanline | 0x20);
    }

    vga_crtc_write(VGA_CURSOR_SCANLINE_END_REG, scanline);
}
