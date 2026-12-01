// shell.c

#include "shell.h"
#include "print.h"
#include "utils/strutils.h"
#include "screensaver.h"

const char* PROMPT = "> ";

void print_prompt_command() {
    print_set_color(PRINT_COLOR_LIGHT_GREEN, PRINT_COLOR_BLACK);
    printf(PROMPT);
    print_set_color(PRINT_COLOR_WHITE, PRINT_COLOR_BLACK);
}

void process_command(const char* input) {
    if (strcmp(input, "help") == 0) {
        printf(
                "Available commands:\n"
                "help - Show this message\n"
                "clear - Clear the screen\n"
                "sc - Activate a screensaver\n"
                "exit - Exit the kernel shell\n"
        );
    } else if (strcmp(input, "clear") == 0) {
        clear_screen();
    } else if (strcmp(input, "exit") == 0) {
        outw(0x604, 0x2000);
    } else if (strcmp(input, "sc") == 0) {
        start_screensaver();
    } else if (strcmp(input, "") == 0) {
        // do nothing
    } else {
        printf("Unknown command. Type 'help' to see all commands.\n");
    }
}