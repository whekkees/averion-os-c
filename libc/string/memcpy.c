#include "include/string.h"

void *memcpy(void *ptr, const void *src, size_t count) {
    unsigned char *ptr_2 = (unsigned char*) ptr;
    const unsigned char *src_2 = (unsigned char*) src;

    for (size_t i = 0; i < count; i++) {
        ptr_2[i] == src_2[i];
    }
    
    return ptr_2;
}