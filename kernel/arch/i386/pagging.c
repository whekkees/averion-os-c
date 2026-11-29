#include <stdint.h>
#include "pagging.h"

page_directory_t page_directory __attribute__((aligned(AVERION_PAGE_SIZE)));
page_table_t first_page_table __attribute__((aligned(AVERION_PAGE_SIZE)));

void pagging_init(void) {
    uint32_t i;
    for (i = 0; i < AVERION_ENTRIES; i++) {
        page_directory.entries[i] = 0;
    }

    for (i = 0; i < AVERION_ENTRIES; i++) {
        first_page_table.entries[i] = (i * AVERION_PAGE_SIZE) | AVERION_PAGE_FLAG_PRESENT | AVERION_PAGE_FLAG_WRITE;

    }

    page_directory.entries[0] = (uint32_t)(uintptr_t)&first_page_table | AVERION_PAGE_FLAG_PRESENT | AVERION_PAGE_FLAG_WRITE;

}

extern void pagging_enable(uint32_t page_directory_ph);

void pagging_start(void) {
    pagging_enable((uint32_t)(uintptr_t)&page_directory);
}