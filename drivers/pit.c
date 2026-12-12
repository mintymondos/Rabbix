#include "pit.h"
#include "pic.h"
#include "io.h"
#include "../helpers/kprintf.h"
#include "../helpers/donothing.h"
#include "../arch/i386/irq.h"
#include <stdint.h>

volatile uint32_t tickss = 0;
static uint32_t freq;
volatile uint32_t timer_ms = 0;
static uint32_t ms_per_tick = 1;

static void pit_handler(struct regs *r) {
    (void)r;
    tickss++;
    timer_ms += ms_per_tick;
}

void waituntiltime(int time, uint32_t hz) {
    while (tickss != time * hz) {
        donothing();
    }
    return;
}

void sleep(uint32_t ms) {
    uint32_t target = timer_ms + ms;
    while (timer_ms < target) {
        __asm__ volatile ("hlt");
    }
}

void pit_init(uint32_t hz) {
    if (hz == 0) return;
    freq = hz;
    ms_per_tick = 1000 / hz;

    uint32_t div = 1193182 / hz;
    outb(0x43, 0x36);
    outb(0x40, div & 0xFF);
    outb(0x40, (div >> 8) & 0xFF);
    irq_install_handler(0, pit_handler);
    pic_unmask(0);
}
