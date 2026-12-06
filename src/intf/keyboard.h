// keyboard.h

#pragma once

#include <stdint.h>

void process_keyboard();
void disable_cursor();
char get_character(uint8_t scancode);
void process_character(char c);
char get_pressed_character();