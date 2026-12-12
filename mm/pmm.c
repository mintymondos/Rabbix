#include "pmm.h"
#include "../arch/i386/multiboot2.h"
#include "../helpers/panic.h"
#include <stddef.h>
#include <stdint.h>

uint32_t freeframes();

static uint32_t bitmap[32768];
static uint32_t tframes;
static uint32_t fframes;
static uint32_t hint;

static int bmtest(uint32_t f) {
    uint32_t word = bitmap[f >> 5];
    uint32_t bit  = f & 31;
    return (word >> bit) & 1;
}
static void bmset(uint32_t f) {
    uint32_t mask = 1u << (f & 31);
    bitmap[f >> 5] |= mask;
}

static void bmclear(uint32_t f) {
    uint32_t mask = 1u << (f & 31);
    bitmap[f >> 5] &= ~mask;
}

static void reserve_range(uint32_t start, uint32_t end) {
    uint32_t first = start / PAGESIZE;
    uint32_t last = (end + PAGESIZE - 1) / PAGESIZE;
    for (uint32_t f = first; f < last && f < MAXFRAMES; f++) {
        if (!bmtest(f)) {
            bmset(f);
            fframes--;
        }
    }
}

void pmminit(uint32_t mbaddr) {
    for (int i = 0; i < 32768; i++) {
        bitmap[i] = 0xFFFFFFFF;
    }
    tframes = 0;
    fframes = 0;
    struct mb2mmaptag *tag = (struct mb2mmaptag *)mb2_find_tag(mbaddr, MB2TAGMMAP);
    if (tag == NULL) {
        panic("[pmm.c] No memory map found!");
    }
    uint32_t count = (tag->size - 16) / tag->entrysize;
    for (uint32_t i = 0; i < count; i++) {
        struct mb2mmapentry *e = (struct mb2mmapentry *)((uint8_t *)tag + 16 + i * tag->entrysize);
        if (e->type != MB2MMAPUSA) {
            continue;
        }
        uint64_t start = e->address;
        uint64_t end = e->address + e->len;
        if (start >= 0x100000000ULL) {
            continue;
        }
        if (end > 0x100000000ULL) {
            end = 0x100000000ULL;
        }
        uint32_t first = (uint32_t)((start + PAGESIZE - 1) / PAGESIZE);
        uint32_t last = (uint32_t)(end / PAGESIZE);
        for (uint32_t f = first; f < last; f++) {
            bmclear(f);
            fframes++;
            tframes++;
        }
    }
    uint32_t offsex = *(uint32_t *)mbaddr;
    reserve_range(0, 0x10000);
    reserve_range(kernel_start, kernel_end);
    reserve_range(mbaddr, offsex);
    hint = 0;
}

uint32_t allocframe() {
    if (fframes == 0) {
        return 0;
    }
    for (unsigned int i = 0; i < MAXFRAMES; i++) {
        uint32_t f = (hint + i) % MAXFRAMES;
        if (bmtest(f) == 0) {
            bmset(f);
            fframes--;
            hint = f + 1;
            return f * PAGESIZE;
        }
    }
    return 0;
}

void freeframe(uint32_t addr) {
    if ((addr & (PAGESIZE - 1)) != 0) {
        panic("[pmm.c] unaligned free");
    }
    uint32_t f = addr / PAGESIZE;
    if (f >= MAXFRAMES) {
        panic("[pmm.c] f >= MAXFRAMES");
    }
    if (bmtest(f) == 0) {
        panic("[pmm.c] double free");
    }
    bmclear(f);
    fframes++;
    if (f < hint) {
        hint = f;
    }
}

uint32_t totalframes() {
    return tframes;
}

uint32_t freeframes() {
    return fframes;
}