#pragma once
#include <stdint.h>

extern volatile uint32_t tickss;

void pit_init(uint32_t hz);
uint32_t pit_ticks(void);
void sleep(uint32_t ms);
void waituntiltime(int time, uint32_t hz);
