#include <stdint.h>
#include "../drivers/8025.h"
#include "../drivers/serial.h"

#include "../drivers/io/keyboard.h"

#include "../drivers/pic.h"
#include "../drivers/pit.h"
#include "../arch/i386/gdt.h"
#include "../arch/i386/idt.h"
#include "../arch/i386/multiboot2.h"
#include "../arch/i386/paging.h"

#include "../helpers/kprintf.h"
#include "../helpers/panic.h"

#include "../mm/pmm.h"
#include "../mm/vmm.h"

#include "init.h"

extern const char *distroname;
extern int bannercolor;

void kernel_main(uint32_t magic, uint32_t mbi_addr) { 
    terminal_initialize();
    struct mb2mmaptag *tag = (struct mb2mmaptag *)mb2_find_tag(mbi_addr, MB2TAGMMAP);
    uint32_t count = (tag->size - 16) / tag->entrysize;
    uint8_t *entries = (uint8_t *)tag + 16;

    for (uint32_t i = 0; i < count; i++) {
        struct mb2mmapentry *e = (struct mb2mmapentry *)(entries + i * tag->entrysize);
    }
    serialinit();
    gdtinit();
    idtinit();
    pmminit(mbi_addr);
    uint32_t startfree = allocframe();
    kprintf("start=%u\n", startfree);
    kprintf("totalframes=%u\n", totalframes());
    kprintf("freeframes=%u\n", freeframes());
    kprintf("[stage3.c] passed frame allocation\n");
    picremap();
    pitinit(100);
    keyboard_init();
    paginginit();
    terminal_setcolor(bannercolor);
    kprintf("welcome to %s!\n", distroname);
    terminal_setcolor(7);
    __asm__ volatile("sti");
    serialwritestring("[stage3.c] if you can see this serial output works!\n");
    uint16_t cs;
    uint16_t ds;
    uint16_t ss;
    uint16_t tr;
    __asm__ volatile("mov %%cs, %0" : "=r"(cs));
    __asm__ volatile("str %0" : "=r"(tr));
    __asm__ volatile("mov %%ds, %0" : "=r"(ds));
    __asm__ volatile("mov %%ss, %0" : "=r"(ss));
    init_us();
    panic("\n[stage3.C] init() process returned\n");
}
