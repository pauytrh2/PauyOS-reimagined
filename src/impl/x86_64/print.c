// print.c

#include "print.h"
#include <stdarg.h>

const static size_t NUM_COLS = 80;
const static size_t NUM_ROWS = 25;

struct Char {
    uint8_t character;
    uint8_t color;
};

struct Char* buffer = (struct Char*) 0xb8000;

size_t col = 0;
size_t row = 0;
uint8_t color = PRINT_COLOR_WHITE | PRINT_COLOR_BLACK << 4;

int get_cords(int x, int y) {
    return y + NUM_COLS * x;
}

void clear_character(int location) {
    struct Char empty = (struct Char) {
            .character =  ' ',
            .color =  color,
    };

    buffer[location] = empty;
}

void clear_row(size_t row) {
    struct Char empty = (struct Char) {
        .character =  ' ',
        .color =  color,
    };

    for (size_t col = 0; col < NUM_COLS; col++) {
        clear_character(get_cords(row, col));
    }
}

void clear_screen() {
    for (size_t i = 0; i < NUM_ROWS; i++) {
        clear_row(i);
    }

    col, row = 0;
}

void print_newline() {
    col = 0;

    if (row < NUM_ROWS - 1) {
        row++;
        return;
    }

    for (size_t row = 1; row < NUM_ROWS; row++) {
        for (size_t col = 0; col < NUM_COLS; col++) {
            struct Char character = buffer[get_cords(row, col)];
            buffer[get_cords(row - 1, col)] = character;
        }
    }

    clear_row(NUM_COLS - 1);
}

void print_char(char character) {
    if (character == '\n') {
        print_newline();
        return;
    } else if (character == '\b') {
        clear_character(get_cords(row, col - 1));
        col -= 1;
        return;
    }

    if (col > NUM_COLS) {
        print_newline();
    }

    buffer[col + NUM_COLS * row] = (struct Char) {
        .character =  (uint8_t) character,
        .color =  color,
    };

    col++;
}

void print_str(const char* string) {
    for (size_t i = 0; 1; i++) {
        char character = (uint8_t) string[i];

        if (character == '\0') {
            return;
        }

        print_char(character);
    }
}

static int u_to_dec(char *buf, uint64_t v) {
    char t[24]; int i = 0;
    if (!v) { buf[0] = '0'; return 1; }
    while (v) { t[i++] = (char)('0' + v % 10); v /= 10; }
    for (int k = 0; k < i; k++) buf[k] = t[i - 1 - k];
    return i;
}

static int u_to_hex(char *buf, uint64_t v) {
    static const char *h = "0123456789abcdef";
    char t[16]; int i = 0;
    if (!v) { buf[0] = '0'; return 1; }
    while (v) { t[i++] = h[v & 0xF]; v >>= 4; }
    for (int k = 0; k < i; k++) buf[k] = t[i - 1 - k];
    return i;
}

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
void printf(const char* f, ...) {
    va_list ap; va_start(ap, f);
    for (; *f; f++) {
        if (*f != '%') { print_char(*f); continue; }
        f++;
        int left = 0, zero = 0, width = 0;
        for (;;) { if (*f == '-') { left = 1; f++; } else if (*f == '0') { zero = 1; f++; } else break; }
        while (*f >= '0' && *f <= '9') { width = width * 10 + (*f - '0'); f++; }
        int l = 0; while (*f == 'l') { l++; f++; }

        char tmp[24]; const char *out = tmp; int n = 0, numeric = 0, neg = 0;
        switch (*f) {
            case 's': { const char *s = va_arg(ap, const char *); if (!s) s = "(null)"; out = s; while (out[n]) n++; } break;
            case 'c':   tmp[0] = (char)va_arg(ap, int); n = 1; break;
            case 'd': case 'i': {
                long v = l ? va_arg(ap, long) : va_arg(ap, int);
                numeric = 1; if (v < 0) { neg = 1; v = -v; }
                n = u_to_dec(tmp, (uint64_t)v);
            } break;
            case 'u': { unsigned long v = l ? va_arg(ap, unsigned long) : va_arg(ap, unsigned); numeric = 1; n = u_to_dec(tmp, v); } break;
            case 'x': { unsigned long v = l ? va_arg(ap, unsigned long) : va_arg(ap, unsigned); numeric = 1; n = u_to_hex(tmp, v); } break;
            case 'p': { uint64_t v = (uint64_t)va_arg(ap, void *); char hb[16]; int hn = u_to_hex(hb, v);
                print_char('0'); print_char('x'); for (int i = hn; i < 16; i++) print_char('0'); for (int i = 0; i < hn; i++) print_char(hb[i]); } continue;
            case '%': print_char('%'); continue;
            default:  print_char('%'); print_char(*f); continue;
        }

        int total = n + neg;
        int pad = width > total ? width - total : 0;
        if (neg && zero && !left) { print_char('-'); neg = 0; }
        if (!left) { char pc = (zero && numeric) ? '0' : ' '; for (int i = 0; i < pad; i++) print_char(pc); }
        if (neg) print_char('-');
        for (int i = 0; i < n; i++) print_char(out[i]);
        if (left) for (int i = 0; i < pad; i++) print_char(' ');
    }
    va_end(ap);
}
#pragma clang diagnostic pop

void print_set_color(uint8_t foreground, uint8_t background) {
    color = foreground + (background << 4);
}