#include <stdint.h>
#include "io.h"
#include "pic.h"

uint16_t port;

static void io_wait(void) {
    outb(0x80, 0);
}
void pic_remap(void) {
    outb(0x20, 0x11);
    io_wait();
    outb(0xA0, 0x11);
    io_wait();
    outb(0x21, 0x20);
    io_wait();
    outb(0xA1, 0x28);
    io_wait();
    outb(0x21, 0x04);
    io_wait();
    outb(0xA1, 0x02);
    io_wait();
    outb(0x21, 0x01);
    io_wait();
    outb(0xA1, 0x01);
    io_wait();
    outb(0x21, 0xFF);
    io_wait();
    outb(0xA1, 0xFF);
    io_wait();
}

void pic_send_eoi(int irq) {
    if (irq >= 8) {
        outb(0xA0, 0x20);
    }
    outb(0x20, 0x20);
}
void pic_unmask(int irq) {
    if (irq < 8) {
        port = 0x21;
    }
    else {
        port = 0xA1;
        irq = irq - 8;
        pic_unmask(2);
    }
    pic_send_eoi(irq);
    outb(port, inb(port) & ~(1 << irq));
}

void pic_mask(int irq) {
    if (irq < 8) {
        port = 0x21;
    }
    else {
        port = 0xA1;
        irq = irq - 8;
        pic_unmask(2);
    }
    outb(port, inb(port) | (1 << irq));
}

