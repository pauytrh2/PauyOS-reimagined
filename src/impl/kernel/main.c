// main.c

#include "print.h"
#include "keyboard.h"
#include "shell.h"
#include "utils/kutils.h"
#include "memory/alloc.h"

void kernel_main() {
    clear_screen();
    kreport("kernel_main()", START);
    disable_cursor();
    kreport("BIOS cursor", PAUSE);
    meminit();
    kreport("Memory", START);
    kreport("Kernel shell\n", START);

    klog("Welcome to PauyOS Reimagined!\n"
         "You will now be placed into the basic shell that comes with this kernel\n"
         "You may type 'help' and press enter to see all commands\n\n", PRINT_COLOR_LIGHT_BLUE);

    print_prompt_command();

    while (1) {
        process_keyboard();
    }
}