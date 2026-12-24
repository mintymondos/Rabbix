#include <stdint.h>
#include "paging.h"


extern void loadPageDirectory(unsigned int*);
extern void enablePaging();

// table count
#define Tabcnt 4
uint32_t pagedir[1024] __attribute__((aligned(4096)));
uint32_t pagetable[Tabcnt][1024] __attribute__((aligned(4096)));

void paginginit() {
    for (int i = 0; i < 1024; i++) {
        pagedir[i] = 0x2; 
    }
    for (unsigned int t = 0; t < Tabcnt; t++) {
        for(unsigned int i = 0; i < 1024; i++) {
            uint32_t address = (t * 1024u + i) * 0x1000u;
            if (t == 0 && i == 0) {
                pagetable[t][i] = 0;
            }
            else {
                pagetable[t][i] = address | 3u;
            }
        }
        pagedir[t] = ((uintptr_t)pagetable[t]) | 3u;
    }
    loadPageDirectory((unsigned int *)pagedir);
    enablePaging();
}
