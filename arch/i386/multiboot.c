#include "multiboot2.h"
#include <stddef.h>
extern char kernel_start[];
extern char kernel_end[];

struct mb2tag *mb2_find_tag(uint32_t mbi_addr, uint32_t type) {
    uint32_t curs = mbi_addr + 8;
    for (;;) {
        struct mb2tag *tag = (struct mb2tag *)curs;
        if (tag->type == MB2TAGEND) { return NULL; }
        if (tag->type == type) { return tag; }
        curs += (tag->size + 7) & ~7u;
    }
}
