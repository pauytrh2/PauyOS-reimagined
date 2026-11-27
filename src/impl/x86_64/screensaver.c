// screensaver.c

#include "screensaver.h"
#include "keyboard.h"
#include "print.h"

int is_using_screensaver = 0;
static const char* ascii_art = "PauyOS Screensaver         |        |\n"
                               "Press 'Q' to exit          |\\      /|\n"
                               "                           | \\____/ |\n"
                               "                           |        |\n"
                               "                          .'___  ___`.\n"
                               "                         /  \\|/  \\|/  \\\n"
                               "        _.--------------( ____ __ _____)\n"
                               "     .-'    -.           \\ ----\\/---- /\n"
                               "   .'         \\           `.  -'`-  .'\n"
                               "  /            \\            `------'\\\n"
                               " /   `-------.  `-----.       -----. `---.\n"
                               "(             )        )            )     )\n"
                               " `._________.'_____,,,/\\_______,,,,/_,,,,/\n";

void process_screensaver_frame() {
    if (get_pressed_character() == 'q') {
        is_using_screensaver = 0;
        clear_screen();
    }
}

void start_screensaver() {
    is_using_screensaver = 1;

    clear_screen();
    print_set_color(PRINT_COLOR_LIGHT_BLUE, PRINT_COLOR_BLACK);
    print_str(ascii_art);

    while (is_using_screensaver) {
        process_screensaver_frame();
    }
}