// mem.c

#include "memory/mem.h"

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
void* memset(void* dst, char val, unsigned int num) {
    unsigned char* tmp = (unsigned char*) dst;

    for (unsigned long i = 0; i < num; i++) {
        tmp[i] = (unsigned char) val;
    }

    return dst;
}

void* memcpy(void* dest, const void* src, unsigned int n) {
    unsigned char* d = dest;
    const unsigned char* s = src;

    while (n--) {
        *d = *s;
        d++;
        s++;
    }

    return dest;
}

void* memmove(void* dest, const void* src, unsigned int n) {
    unsigned char* d = (unsigned char*) dest;
    const unsigned char* s = (unsigned char*) src;

    if (d < s) {
        for (unsigned int i = 0; i < n; i++) {
            d[i] = s[i];
        }
    } else {
        for (unsigned int i = n; i > 0; i--) {
            d[i - 1] = s[i - 1];
        }
    }

    return dest;
}
#pragma clang diagnostic pop