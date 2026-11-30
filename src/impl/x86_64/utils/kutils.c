// kutils.c

#include "utils/kutils.h"
#include "print.h"

void kpanic(char* err) {
    print_set_color(PRINT_COLOR_LIGHT_RED, PRINT_COLOR_BLACK);
    print_str("\nKernel panic!\n");
    print_set_color(PRINT_COLOR_WHITE, PRINT_COLOR_BLACK);
    print_str(err);
    for (;;) __asm__ volatile("cli; hlt");
}

void kreport(char* name, int status) {
    if (status != START && status != STOP && status != PAUSE) {
        kpanic("kreport called with invalid status code\n");
        return;
    }

    print_set_color(PRINT_COLOR_WHITE, PRINT_COLOR_BLACK);
    print_str("[ ");

    switch (status) {
        case START:
            print_set_color(PRINT_COLOR_GREEN, PRINT_COLOR_BLACK);
            print_str("START");
            break;
        case STOP:
            print_set_color(PRINT_COLOR_YELLOW, PRINT_COLOR_BLACK);
            print_str("STOP");
            break;
        case PAUSE:
            print_set_color(PRINT_COLOR_CYAN, PRINT_COLOR_BLACK);
            print_str("PAUSE");
            break;
    }

    print_set_color(PRINT_COLOR_WHITE, PRINT_COLOR_BLACK);
    print_str(" ] ");
    print_str(name);
    print_str("\n");
}

void klog(char* str, int print_color) {
    print_set_color(print_color, PRINT_COLOR_BLACK);
    print_str("Kernel: ");
    print_set_color(PRINT_COLOR_WHITE, PRINT_COLOR_BLACK);
    print_str(str);
}