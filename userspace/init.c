#include "init.h"
#include "../helpers/kprintf.h" // for kprintf duh
#include "../helpers/rabbix.h" // for the RABBIX ascii
#include "../drivers/8025.h" // for terminal printing, however kprintf + terminal_setcolor works just fine.

// example songs (usees 8254aud.c)
#include "../funstuff/paperdolls.h" // play_fkgl();
#include "../funstuff/fukounagirl.h" // play_pd();
#include "../funstuff/buddyholly.h" // play_weez();

// PIT (LEGACY STUFF)
#include "../drivers/pit.h" // for accessing the PIT timer, which is stored in the tickss variable
#include "../drivers/8254aud.h" // for accessing channel 2 of the PTI (for square audio stuffy stuff!!!!)


/* none of these #includes are 100% ABSOLUTELY REQUIRED for a 
Rabbix-based operating system but they're really nice to have */

/* if there is already code in the init_us function just delete it 
EXCEPT for the return 1; */

const char *distroname = "Rabbix"; // your distro's name
int bannercolor = 15; // set this to a number between 1 and 15 (if its set to 0 your distribution's banner will look as if its not there!)
int init_us(void) {
    play_fkgl();
    return 1;
}
