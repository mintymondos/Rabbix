#pragma once
#include "idt.h"
typedef void (*irq_handler_t)(struct regs *r);
void irq_install_handler(int irq, irq_handler_t h);
void irq_dispatch(struct regs *r);
