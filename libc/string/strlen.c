#include "include/string.h"

size_t strlen(const char *ptr) {
    size_t i = 0;

    while (ptr[i] != '\0') {
        i++;
    }

    return i;
}