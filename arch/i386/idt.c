#include "idt.h"
#include "irq.h"
#include <stdint.h>
#include "../../helpers/kprintf.h"
#include "../../helpers/panic.h"

struct idtentry {
    uint16_t base_low;
    uint16_t sel;
    uint8_t zero;
    uint8_t flags;
    uint16_t base_high;
} __attribute__((packed));

struct idtptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

static struct idtentry idt[256];
static struct idtptr ip;

extern uint32_t isr_stub_table[];
extern void idt_load(uint32_t ptr_addr);

static const char *exception_names[32] = {"Divide Error", "Debug", "NMI", "Breakpoint", "Overflow", "Bound Range", "Invalid Opcode", "Device Not Available", "Double Fault", "Coprocessor Overrun", "Invalid TSS", "Segment Not Present", "Stack Fault", "General Protection", "Page Fault", "Reserved", "x87 FPU", "Alignment Check", "Machine Check", "SIMD FP", "Virtualization", "Control Protection", "Reserved", "Reserved", "Reserved", "Reserved", "Reserved", "Reserved", "Reserved", "Reserved", "Reserved", "Reserved"};

static void idt_set_gate(int n, uint32_t handler, uint16_t sel, uint8_t flags) {
    idt[n].base_low = handler & 0xFFFF;
    idt[n].sel = sel;
    idt[n].zero = 0;
    idt[n].flags = flags;
    idt[n].base_high = (handler >> 16) & 0xFFFF;
}

void idtinit(void) {
    ip.limit = sizeof(idt) - 1;
    ip.base = (uint32_t)&idt;
    for (int i = 0; i < 48; i++) {
        idt_set_gate(i, isr_stub_table[i], 0x08, 0x8E);
    }
    idt_load((uint32_t)&ip);
}

void isr_handler(struct regs *r) {
    if (r->int_no >= 32) {
        irq_dispatch(r);
        return;
    }
    kprintf("\n!!! FATAL ERROR %u (%s) err=%x !!!\n", r->int_no, exception_names[r->int_no], r->err_code);
    kprintf("Crash dump:\n");
    kprintf("eip=%x cs=%x cflags-%x\n", r->eip, r->cs, r->eflags);
    kprintf("eax=%x ebx=%x ecx=%x edx=%x\n", r->eax, r->ebx, r->ecx, r->edx);
    kprintf("esi=%x edi=%x ebp=%x\n", r->esi, r->edi, r->ebp);
    panic("[idt.c] fatal exception");
    if (r->int_no == 14) {
        uint32_t cr2;
        __asm__ volatile("mov %%cr2, %0" : "=r"(cr2));
        kprintf("cr2=%x\n", cr2);

    }
}
