#pragma once

#include <stdint.h>

#define PAGESIZE 4096u
#define MAXFRAMES 1048576u

extern char kernel_start;
extern char kernel_end;

void pmminit(uint32_t mbaddr);
void freeframe(uint32_t addr);
uint32_t allocframe();
uint32_t totalframes();
uint32_t freeframes();