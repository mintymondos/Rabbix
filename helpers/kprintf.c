#include <stdint.h>
#include "kprintf.h"
#include <stdarg.h>
#include <stddef.h>
#include "../drivers/serial.h"
#include "../drivers/8025.h"

static void kpc(char c) {
    if (c ==  '\n') {
        serialputchar('\r');
    }
    serialputchar(c);
    terminal_putchar(c);
}

static void kps(const char *s) {
    int i = 0;
    while (s[i] != '\0') {
        kpc(s[i]);
        i++;
    }
}

static void print_unsigned(uint32_t n, uint32_t base) {
    char buf[32];
    const char *digits = "0123456789abcdef";
    if (n == 0) {
        kpc('0');
        return;
    }
    int i = 0;
    while (n > 0) {
        buf[i] = digits[n % base];
        i++;
        n = n / base;
    }
    while (i > 0) {
        i--;
        kpc(buf[i]);
    }
}

static void print_signed(int32_t n) {
    if (n < 0) {
        kpc('-');
        print_unsigned(0u - (uint32_t)n, 10);
        return;
    }
    else {
        print_unsigned((uint32_t)n, 10);
    }
}

// dude wtf i completely forgot which character codes do what
// im so fucking scared /gif
// hopefully i labelled them right
void kprintf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    for (int i = 0; fmt[i] != '\0'; i++) {
        if (fmt[i] != '%') {
            kpc(fmt[i]);
        }
        else {
            i++;
            if (fmt[i] == '\0') {
                break;
            }
            const char *s;
            switch (fmt[i]) {
                case 'c': // character
                    kpc((char)va_arg(ap, int));
                    break;
                case 's': // string
                    s = va_arg(ap, const char *);
                    if (s == NULL) {
                        s = "(null)";
                    }
                    kps(s);
                    break;
                case 'd': // signed decimal
                    print_signed(va_arg(ap, int32_t));
                    break;
                case 'u': //unsigned decimal
                    print_unsigned(va_arg(ap, uint32_t), 10);
                    break;
                case 'x': // unsigned hexadecimal
                    print_unsigned(va_arg(ap, uint32_t), 16);
                    break;
                case 'p': // addresses
                    kps("0x");
                    print_unsigned((uint32_t)(uintptr_t)va_arg(ap, void *), 16);
                    break;
                case '%': // percentage
                    kpc('%');
                    break;
                default:
                    kpc('%');
                    kpc(fmt[i]);
            }
        }
    }
    va_end(ap);
}
