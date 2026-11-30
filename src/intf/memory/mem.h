// mem.h

#pragma once

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
void* memset(void* dst, char val, unsigned int num);
void* memcpy(void *dest, const void *src, unsigned int n);
void* memmove(void* dest, const void* src, unsigned int n);
#pragma clang diagnostic pop