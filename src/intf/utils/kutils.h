// kutils.h

#pragma once

enum {
    START = 0,
    STOP = 1,
    PAUSE = 2,
};

void kpanic(char* err);
void kreport(char* name, int status);
void klog(char* str, int print_color);