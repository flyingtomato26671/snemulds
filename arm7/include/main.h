#ifndef __main7_h__
#define __main7_h__

typedef void (*type_void)();
#include "spcdefs.h"

#endif


#ifdef __cplusplus
extern "C" {
#endif

extern int sampleRateDivider;
extern volatile int soundCursor;
extern bool paused;
extern bool SPC_disable;
extern void SetupSoundSPC();
extern void StopSoundSPC();
extern int PocketSPCVersion;
extern volatile uint32 apuTimer2Ticks;
extern volatile bool apuClockReset;
extern volatile uint32 diagApuUnitsRun;
extern volatile uint32 diagApuUnitsDropped;
extern volatile uint32 diagApuMaxBacklog;
extern volatile uint32 diagTimer2Count;

#ifdef __cplusplus
}
#endif

