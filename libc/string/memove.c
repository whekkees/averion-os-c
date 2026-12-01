#include "include/string.h"

void *memmove(void *ptr, const void *src, size_t count) {
    unsigned char *ptr_2 = (unsigned char *)ptr;
    const unsigned char *src_2 = (const unsigned char *)src;

    if (ptr_2 < src_2) {
        for (size_t i = 0; i < count; i++) {
            ptr_2[i] = src_2[i];
        }
    } else {
        for (size_t i = count; i != 0; i--) {
            ptr_2[i - 1] = src_2[i - 1];
        }
    }

    return ptr;
}