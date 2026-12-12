#pragma once
#include <stdint.h>
#define MB2TAGEND 0
#define MB2TAGMOD 3
#define MB2TAGMMAP 6
#define MB2MMAPUSA 1

struct mb2tag {
    uint32_t type;
    uint32_t size;

} __attribute__((packed));

struct mb2mmaptag {
    uint32_t type;
    uint32_t size;
    uint32_t entrysize;
    uint32_t entrybytes;
} __attribute__((packed));

struct mb2mmapentry {
    uint64_t address;
    uint64_t len;
    uint32_t type;
    uint32_t zero;
} __attribute__((packed));

struct mb2tag *mb2_find_tag(uint32_t mbi_addr, uint32_t type);
