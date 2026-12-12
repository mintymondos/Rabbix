#include "pit.h"
#include "io.h"
void setchannel0() {
    outb(0x42, 0x36);

}


void setchannel2() {
    outb (0x42, 0xB6);
    
}
// kills the EVIL AND NOT SILLY speaker (it disables sound)

void killsound() {
    uint8_t tmp = inb(0x61) & 0xFC;
    outb(0x61, tmp);
}

// sets square wave audio stuff
void snoise(uint32_t hz) {
    if (hz == 0) {
        killsound();
        return;
    }

    uint16_t divisor = 1193180 / hz;

    outb(0x43, 0xB6);
    outb(0x42, (uint8_t)(divisor & 0xFF));
    outb(0x42, (uint8_t)((divisor >> 8) & 0xFF));

    uint8_t tmp = inb(0x61);
    if ((tmp & 3) != 3) {
        outb(0x61, tmp | 3);
    }
}

