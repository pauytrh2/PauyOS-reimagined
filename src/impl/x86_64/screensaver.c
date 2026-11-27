// screensaver.c

#include "screensaver.h"
#include "keyboard.h"
#include "print.h"

int is_using_screensaver = 0;
static unsigned long int next_art = 0;

static const char* ascii_art[] = {
        "PauyOS Screensaver         |        |\n"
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
            " `._________.'_____,,,/\\_______,,,,/_,,,,/\n",

        "PauyOS Screensaver     |`-.._____..-'|\n"
            "Press 'Q' to exit      :  > .  ,  <  :\n"
            "                       `./ __`' __ \\,'\n"
            "                        | (|_) (|_) |\n"
            "                        ; _  .  __  :\n"
            "                        `.,' - `-. ,'\n"
            "                          `, `_  .'\n"
            "                          /       \\\n"
            "                         /         :\n"
            "                        :          |_\n"
            "                       ,|  .    .  | \\\n"
            "                      : :   \\   |  |  :\n"
            "                      |  \\   :`-;  ;  |\n"
            "                      :   :  | /  /   ;\n"
            "                       :-.'  ;'  / _,'`------.\n"
            "                       `'`''-`'''-'-''--.---  )\n"
            "                                        `----'\n",

        "PauyOS Screensaver        ___\n"
            "Press 'Q' to exit        (___)\n"
            "                  ____\n"
            "                _\\___ \\  |\\_/|\n"
            "               \\     \\ \\/ , , \\ ___\n"
            "                \\__   \\ \\ =\"= //|||\\\n"
            "                 |===  \\/____)_)||||\n"
            "                 \\______|    | |||||\n"
            "                     _/_|  | | =====\n"
            "                    (_/  \\_)_)\n"
            "                 _________________\n"
            "                (                _)\n"
            "                 (__   '          )\n"
            "                   (___    _____)\n"
            "                       '--'\n",

        "PauyOS Screensaver   ,-.       _,---._ __  / \\\n"
            "Press 'Q' to exit  /  )    .-'       `./ /   \\\n"
            "                   (  (   ,'            `/    /|\n"
            "                    \\  `-\"             \\'\\   / |\n"
            "                     `.              ,  \\ \\ /  |\n"
            "                      /`.          ,'-`----Y   |\n"
            "                     (            ;        |   '\n"
            "                     |  ,-.    ,-'         |  /\n"
            "                     |  | (   |        hjw | /\n"
            "                     )  |  \\  `.___________|/\n"
            "                     `--'   `--'\n"};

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

    print_str(ascii_art[next_art % (sizeof(ascii_art) / sizeof(ascii_art[0]))]);
    next_art += 1;

    while (is_using_screensaver) {
        process_screensaver_frame();
    }
}