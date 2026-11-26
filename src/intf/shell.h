// shell.h

#pragma once

#include <stdint.h>

static inline void outw(uint16_t port, uint16_t val) {
    __asm__ volatile ("outw %1, %0" : : "dN" (port), "a" (val));
}

void process_command(const char* input);
void print_prompt_command();
void clear_screen();