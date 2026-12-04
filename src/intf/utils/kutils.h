// kutils.h

#pragma once

#define KNAME "PauyOS"
#define KVERSION "1.0.0-alpha.3"

enum {
    START = 0,
    STOP = 1,
    PAUSE = 2,
};

void kpanic(char* err);
void kreport(char* name, int status);
void klog(char* str, int print_color);