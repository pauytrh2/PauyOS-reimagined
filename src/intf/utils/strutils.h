// strutils.h

#pragma once

int strcmp(const char* s1, const char* s2);
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
int strlen(const char* s);
#pragma clang diagnostic pop