// strutils.c

int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char*) s1 - *(const unsigned char*) s2;
}

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
int strlen(const char* s) {
    int len = 0;
    while (*s++) len++;
    return len;
}
#pragma clang diagnostic pop