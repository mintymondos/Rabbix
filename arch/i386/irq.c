#include "irq.h"
#include "../../drivers/pic.h"
#include "../../helpers/kprintf.h"
#include <stdint.h>
#include <stddef.h>

static irq_handler_t handlers[16];

void irq_install_handler(int irq, irq_handler_t h) {
    handlers[irq] = h;
}

void irq_dispatch(struct regs *r) {
    int irq = r->int_no - 32;
    pic_send_eoi(irq);
    if (handlers[irq] != NULL) {
        handlers[irq](r);
    }
}
