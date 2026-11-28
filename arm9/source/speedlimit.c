//Speed limiter, see speedlimit.h
//
//Each SNES frame is given a DS screen refresh as its due time, and the emulation only waits when it
//finishes before it. Unlike waiting for the next refresh on every frame ("vblank full"), a frame
//which took too long costs no extra wait, so slow scenes don't drop to half speed.

#include "typedefsTGDS.h"
#include "InterruptsARMCores_h.h"
#include "gfx.h"
#include "speedlimit.h"

//Times are in fifths of a DS refresh (60Hz). A NTSC frame lasts one refresh, a PAL one (50Hz) 6/5
#define TICKS_PER_REFRESH	5
#define TICKS_PER_NTSC		5
#define TICKS_PER_PAL		6

//How late the game may be and still catch up. Any further delay is forgotten, so there is no
//burst of fast frames after a slow scene or a menu
#define MAX_LATE			(1*TICKS_PER_REFRESH)
//Further ahead than this means the refresh counter was restarted
#define MAX_EARLY			(3*TICKS_PER_REFRESH)

static unsigned int due = 0;

//DSFrame is increased by the VBlank interrupt
static unsigned int SpeedLimit_now()
{
	return (unsigned int)*(volatile int *)&GFX.DSFrame * TICKS_PER_REFRESH;
}

void SpeedLimit_endFrame(int ntsc)
{
	unsigned int now = SpeedLimit_now();
	int ahead;
	
	due += ntsc ? TICKS_PER_NTSC : TICKS_PER_PAL;
	ahead = (int)(due - now);
	if (ahead > MAX_EARLY)
		due = now;
	else if (ahead < -MAX_LATE)
		due = now - MAX_LATE;
	
	while ((int)(due - SpeedLimit_now()) > 0)
		HaltUntilIRQ(); //sleeps until the next interrupt, VBlank included
}
