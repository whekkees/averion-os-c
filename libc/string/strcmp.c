#include "include/string.h"

int strcmp(const char *ptr_1, const char *ptr_2) {
    const unsigned char *a = (const unsigned char *) ptr_1;
    const unsigned char *b = (const unsigned char *) ptr_2;

    for (size_t i = 0; ; i++) {
        if (a[i] != b[i]) {
            return a[i] - b[i];
        }

        if (a[i] == '\0') {
            return 0;
        }
    }
}