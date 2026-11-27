//Skipping of wait loops: the CPU time a game spends only waiting doesn't need to be emulated
#ifndef __idleloop_h__
#define __idleloop_h__

//Values of CFG.WaitSkip
#define WAIT_SKIP_OFF			0
#define WAIT_SKIP_SAFE			1	//only loops proven to do nothing but wait
#define WAIT_SKIP_AGGRESSIVE	2	//SnemulDS original detector, may cut loops which are working

//Values of CPU_speedhack, used by the CPU core (bit 0 is the cycle reduction hack)
#define SPEEDHACK_ORIGINAL_SKIP	2
#define SPEEDHACK_SAFE_SKIP		4

#ifdef __cplusplus
extern "C" {
#endif

extern void	IdleLoop_setMode(int mode);
//Called by the CPU core after a short backward branch. Returns 1 if the loop can be skipped
extern int	IdleLoop_check(const unsigned char *loop, unsigned int length, unsigned int flags, unsigned int regD);

#ifdef __cplusplus
}
#endif

#endif
