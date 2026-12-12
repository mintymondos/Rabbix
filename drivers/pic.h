#pragma once

void pic_remap(void);
void pic_unmask(int irq);
void pic_mask(int irq);
void pic_send_eoi(int irq);
