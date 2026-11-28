//Speed limiter: keeps the game from running faster than on the console
#ifndef __speedlimit_h__
#define __speedlimit_h__

#ifdef __cplusplus
extern "C" {
#endif

//Call once per SNES frame. Waits only if the game is ahead of its normal speed
extern void	SpeedLimit_endFrame(int ntsc);

#ifdef __cplusplus
}
#endif

#endif
