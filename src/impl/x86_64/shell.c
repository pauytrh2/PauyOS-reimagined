// shell.c

#include "shell.h"
#include "print.h"
#include "utils/strutils.h"
#include "screensaver.h"
#include "utils/kutils.h"
#include "utils/asm.h"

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
                "fetch - Fetch current statistics\n"
                "restart - Restart the kernel shell\n"
                "exit - Exit the kernel shell\n"
        );
    } else if (strcmp(input, "clear") == 0) {
        clear_screen();
    } else if (strcmp(input, "exit") == 0) {
        outw(0x604, 0x2000);
        hlt();
    } else if (strcmp(input, "restart") == 0) {
        outb(0x64, 0xFE);
        hlt();
    } else if (strcmp(input, "sc") == 0) {
        start_screensaver();
    } else if (strcmp(input, "fetch") == 0) {
        printf("\n .S_sSSs    \n");
        printf(".SS~YS%%b   \n");
        printf("S%S   `S%b  \n");
        printf("S%S    S%S  \n");
        printf("S%S    d*S  "); print_set_color(PRINT_COLOR_LIGHT_RED, PRINT_COLOR_BLACK); printf("PauyOS Reimagined\n"); print_set_color(PRINT_COLOR_WHITE, PRINT_COLOR_BLACK);
        printf("S&S   .S*S  "); printf("-----------------\n");
        printf("S&S_sdSSS   "); printf("OS: "); print_set_color(PRINT_COLOR_LIGHT_BLUE, PRINT_COLOR_BLACK);
        printf("%s\n", KNAME); print_set_color(PRINT_COLOR_WHITE, PRINT_COLOR_BLACK);
        printf("S&S~YSSY    "); printf("Kernel Version: "); print_set_color(PRINT_COLOR_LIGHT_BLUE, PRINT_COLOR_BLACK);
        printf("%s\n", KVERSION); print_set_color(PRINT_COLOR_WHITE, PRINT_COLOR_BLACK);
        printf("S*S         "); printf("Purpose: "); print_set_color(PRINT_COLOR_LIGHT_BLUE, PRINT_COLOR_BLACK);
        printf("Pass Butter\n"); print_set_color(PRINT_COLOR_WHITE, PRINT_COLOR_BLACK);
        printf("S*S         \n");
        printf("S*S         \n");
        printf("S*S         \n");
        printf("SP          \n");
        printf("Y           \n\n");
    } else if (strcmp(input, "") == 0) {
        // do nothing
    } else {
        printf("Unknown command. Type 'help' to see all commands.\n");
    }
}