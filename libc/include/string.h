#ifndef AVERION_STRING_H
#define AVERION_STRING_H

#include "stddef.h"

void *memcpy(void *ptr, const void *src, size_t count);

void *memset(void *ptr, int value, size_t count);

void *memmove(void *ptr, const void *src, size_t count);

int memcmp(const void *ptr_1, const void *ptr_2, size_t count);

#endif
