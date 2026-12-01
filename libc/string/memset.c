#include "include/string.h"

void *memset(void *ptr, int value, size_t count) {
    unsigned char *ptr_2 = (unsigned char *) ptr;

    for (size_t i = 0; i < count; i++) {
        ptr_2[i] == value;
    }

    return ptr_2;
}