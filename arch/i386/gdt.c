#include <stdint.h>
#include "gdt.h"

struct gdtentry {
    uint16_t limitlow;
    uint16_t baselow;
    uint8_t basemid;
    uint8_t access;
    uint8_t granularity;
    uint8_t basehigh;
} __attribute__((packed));
struct gdtptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

struct tssentry {
    uint32_t prev_tss;
    uint32_t esp0;
    uint32_t ss0;
    uint32_t esp1;
    uint32_t ss1;
    uint32_t esp2;
    uint32_t ss2;
    uint32_t cr3;
    uint32_t eip;
    uint32_t eflags;
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t ebx;
    uint32_t esp;
    uint32_t ebp;
    uint32_t esi;
    uint32_t edi;
    uint32_t es;
    uint32_t cs;
    uint32_t ss;
    uint32_t ds;
    uint32_t fs;
    uint32_t gs;
    uint32_t ldt;
    uint16_t trap;
    uint16_t iomap_base;
} __attribute__((packed));
_Static_assert(sizeof(struct tssentry) == 104, "tss size");

#define GDT_ENTRIES 6

static struct gdtentry gdt[GDT_ENTRIES];
static struct gdtptr gp;
static struct tssentry tss;


extern void gdt_flush(uint32_t gdt_ptr_addr);
extern void tss_flush(void);

static void gdt_set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags) {
    gdt[num].baselow = base & 0xFFFF;
    gdt[num].basemid = (base >> 16) & 0xFF;
    gdt[num].basehigh = (base >> 24) & 0xFF;
    gdt[num].limitlow = limit & 0xFFFF;
    gdt[num].granularity = ((limit >> 16) & 0x0F) | (flags & 0xF0);
    gdt[num].access = access;
}
void gdt_init(void) {
    gdt_set_gate(0, 0, 0, 0, 0);
    gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);
    gdt_set_gate(2,	0, 0xFFFFFFFF, 0x92, 0xCF);
    gdt_set_gate(3,	0, 0xFFFFFFFF, 0xFA, 0xCF);
    gdt_set_gate(4,	0, 0xFFFFFFFF, 0xF2, 0xCF);
    tss.ss0 = 0x10;
    tss.esp0 = 0;
    tss.iomap_base = sizeof(tss);
    gdt_set_gate(5, (uint32_t)&tss, sizeof(tss) - 1, 0x89, 0x00);
    gp.limit = sizeof(gdt) - 1;
    gp.base = (uint32_t)&gdt;
    gdt_flush((uint32_t)&gp);
    tss_flush();
}

void tss_set_kernel_stack(uint32_t esp0) {
    tss.esp0 = esp0;
}
