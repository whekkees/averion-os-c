#ifndef AVERION_STRING_H
#define AVERION_STRING_H

#include "stddef.h"

void *memcpy(void *dest, const void *src, size_t count);

void *memset(void *dest, int value, size_t count);

void *memmove(void *dest, const void *src, size_t count);

int memcmp(const void *dest_1, const void *dest_2, size_t count);

size_t strlen(const char *dest);

int strcmp(const char *dest_1, const char *dest_2);

char *strcpy(char *dest, const char *src);

#endif