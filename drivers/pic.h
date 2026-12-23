#pragma once

void picremap(void);
void pic_unmask(int irq);
void pic_mask(int irq);
void pic_send_eoi(int irq);
