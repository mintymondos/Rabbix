#pragma once
#include <stdint.h>
void gdtinit(void);
void tss_set_kernel_stack(uint32_t esp0);
