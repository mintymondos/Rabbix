#include "io.h"
#include "pic.h"
#include "keyboard.h"
#include "serial.h"
#include "../arch/i386/irq.h"
#include "../helpers/kprintf.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define EV_KEY 1

#define KEY_RESERVED 0
#define KEY_ESC 1
#define KEY_1 2
#define KEY_2 3
#define KEY_3 4
#define KEY_4 5
#define KEY_5 6
#define KEY_6 7
#define KEY_7 8
#define KEY_8 9
#define KEY_9 10
#define KEY_0 11
#define KEY_MINUS 12
#define KEY_EQUAL 13
#define KEY_BACKSPACE 14
#define KEY_TAB 15
#define KEY_Q 16
#define KEY_W 17
#define KEY_E 18
#define KEY_R 19
#define KEY_T 20
#define KEY_Y 21
#define KEY_U 22
#define KEY_I 23
#define KEY_O 24
#define KEY_P 25
#define KEY_LEFTBRACE 26
#define KEY_RIGHTBRACE 27
#define KEY_ENTER 28
#define KEY_LEFTCTRL 29
#define KEY_A 30
#define KEY_S 31
#define KEY_D 32
#define KEY_F 33
#define KEY_G 34
#define KEY_H 35
#define KEY_J 36
#define KEY_K 37
#define KEY_L 38
#define KEY_SEMICOLON 39
#define KEY_APOSTROPHE 40
#define KEY_GRAVE 41
#define KEY_LEFTSHIFT 42
#define KEY_BACKSLASH 43
#define KEY_Z 44
#define KEY_X 45
#define KEY_C 46
#define KEY_V 47
#define KEY_B 48
#define KEY_N 49
#define KEY_M 50
#define KEY_COMMA 51
#define KEY_DOT 52
#define KEY_SLASH 53
#define KEY_RIGHTSHIFT 54
#define KEY_KPASTERISK 55
#define KEY_LEFTALT 56
#define KEY_SPACE 57
#define KEY_CAPSLOCK 58

struct input_event {
    uint32_t time_sec;
    uint32_t time_usec;
    uint16_t type;
    uint16_t code;
    int32_t value;
};

#define KBD_BUFFER_SIZE 64
static struct input_event kbd_buffer[KBD_BUFFER_SIZE];
static volatile size_t buffer_head = 0;
static volatile size_t buffer_tail = 0;

static const uint16_t scancodes[128] = {
    KEY_RESERVED, KEY_ESC, KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6,
    KEY_7, KEY_8, KEY_9, KEY_0, KEY_MINUS, KEY_EQUAL, KEY_BACKSPACE, KEY_TAB,
    KEY_Q, KEY_W, KEY_E, KEY_R, KEY_T, KEY_Y, KEY_U, KEY_I,
    KEY_O, KEY_P, KEY_LEFTBRACE, KEY_RIGHTBRACE, KEY_ENTER, KEY_LEFTCTRL, KEY_A, KEY_S,
    KEY_D, KEY_F, KEY_G, KEY_H, KEY_J, KEY_K, KEY_L, KEY_SEMICOLON,
    KEY_APOSTROPHE, KEY_GRAVE, KEY_LEFTSHIFT, KEY_BACKSLASH, KEY_Z, KEY_X, KEY_C, KEY_V,
    KEY_B, KEY_N, KEY_M, KEY_COMMA, KEY_DOT, KEY_SLASH, KEY_RIGHTSHIFT, KEY_KPASTERISK,
    KEY_LEFTALT, KEY_SPACE, KEY_CAPSLOCK,
};

static void push_event(uint16_t type, uint16_t code, int32_t value) {
    size_t next = (buffer_head + 1) % KBD_BUFFER_SIZE;

    if (next != buffer_tail) {
        kbd_buffer[buffer_head].time_sec = 0;
        kbd_buffer[buffer_head].time_usec = 0;
        kbd_buffer[buffer_head].type = type;
        kbd_buffer[buffer_head].code = code;
        kbd_buffer[buffer_head].value = value;
        buffer_head = next;
    }
}

static void int_to_string(int32_t val, char *buf) {
    if (val == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }

    int i = 0;
    bool is_neg = (val < 0);
    if (is_neg) val = -val;

    while (val > 0) {
        buf[i++] = (val % 10) + '0';
        val /= 10;
    }
    if (is_neg) buf[i++] = '-';
    buf[i] = '\0';

    int start = 0;
    int end = i - 1;
    while (start < end) {
        char temp = buf[start];
        buf[start] = buf[end];
        buf[end] = temp;
        start++;
        end--;
    }
}

static void kbd_handler(struct regs *r) {
    (void)r;
    uint8_t sc = inb(0x60);

    bool is_release = (sc & 0x80) != 0;
    uint8_t actual_scancode = sc & 0x7F;

    uint16_t lincode = scancodes[actual_scancode];
    int32_t value = is_release ? 0 : 1;

    if (lincode != KEY_RESERVED) {
        push_event(EV_KEY, lincode, value);

        char code_str[16];
        char value_str[16];

        int_to_string(lincode, code_str);
        int_to_string(value, value_str);

        serialwritestring(code_str);
        serialwritestring(value_str);
        serialwritestring("\n");
    }
}

void keyboard_init(void) {
    irq_install_handler(1, kbd_handler);
    pic_unmask(1);
}
