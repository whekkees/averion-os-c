#ifndef PAGGING_H
#define PAGGING_H

#include <stdint.h>

#define AVERION_PAGE_SIZE 4096
#define AVERION_ENTRIES 1024
#define AVERION_PAGE_FLAG_PRESENT 0x01 
#define AVERION_PAGE_FLAG_WRITE 0x02
#define AVERION_PAGE_FLAG_USER 0x04

typedef struct {
    uint32_t entries[AVERION_ENTRIES];
} page_directory_t;

typedef struct {
    uint32_t entries[AVERION_ENTRIES];
} page_table_t;

void pagging_enable(uint32_t page_directory_ph);
void pagging_start(void);
void pagging_init(void);

#endif