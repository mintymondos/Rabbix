#include "panic.h"
#include "kprintf.h"
#include "rabbix.h"
#include "../drivers/8025.h"

__attribute__((noreturn)) void panic(const char *msg) {
    terminal_setcolor(4);
    kprintf("!!! KERNEL PANIC !!!\n");
    kprintf(msg);
    kprintf("\n");
    terminal_setcolor(3);
    printrabbix();
    while (1) {
        __asm__ volatile (
            "hlt"
        );
    }
}
