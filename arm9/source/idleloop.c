//Safe wait loop detection, see idleloop.h
//
//A loop is only skipped if all it does is to load and compare values from memory which only
//changes between the CPU runs the main loop asks for (interrupts, new scanline). Running it again
//gives the same result, so the rest of the run can be skipped without changing what the game does.

#include "idleloop.h"

#define FLAG_M	0x80	//8 bit accumulator
#define FLAG_X	0x40	//8 bit index registers

extern unsigned int CPU_speedhack;

void IdleLoop_setMode(int mode)
{
	if (mode == WAIT_SKIP_SAFE)
		CPU_speedhack = SPEEDHACK_SAFE_SKIP;
	else if (mode == WAIT_SKIP_AGGRESSIVE)
		CPU_speedhack = SPEEDHACK_ORIGINAL_SKIP;
	else
		CPU_speedhack = 0;
}

//RAM, including its mirror in the first 8KB. I/O ports are above it, the last byte is left out
//as 16 bit reads also take the next one
__attribute__((section(".itcm")))
static int isPlainLowAddress(unsigned int address)
{
	return address < 0x1FFF;
}

//Size in bytes of a direct page or absolute instruction reading harmless memory, or 0
__attribute__((section(".itcm")))
static unsigned int memoryReadSize(const unsigned char *code, unsigned int regD)
{
	unsigned int address, bank;
	switch (code[0])
	{
	case 0xA5: case 0xA6: case 0xA4:	//LDA, LDX, LDY direct page
	case 0xC5: case 0xE4: case 0xC4:	//CMP, CPX, CPY
	case 0x24: case 0x25:				//BIT, AND
		address = ((regD >> 16) + code[1]) & 0xFFFF;
		return isPlainLowAddress(address) ? 2 : 0;
	case 0xAD: case 0xAE: case 0xAC:	//LDA, LDX, LDY absolute
	case 0xCD: case 0xEC: case 0xCC:	//CMP, CPX, CPY
	case 0x2C: case 0x2D:				//BIT, AND
		address = code[1] | (code[2] << 8);
		//$4210 is the NMI flag: only set between runs, and reading it twice changes nothing
		return (isPlainLowAddress(address) || address == 0x4210) ? 3 : 0;
	case 0xAF: case 0xCF:				//LDA, CMP long
		address = code[1] | (code[2] << 8);
		bank = code[3];
		if (bank == 0x7E || bank == 0x7F)
			return 4;
		return ((bank & 0x7F) < 0x40 && isPlainLowAddress(address)) ? 4 : 0;
	}
	return 0;
}

//loop = first instruction of the loop, length = bytes between it and the branch closing it
__attribute__((section(".itcm")))
int IdleLoop_check(const unsigned char *loop, unsigned int length, unsigned int flags, unsigned int regD)
{
	unsigned int first, second = 0;
	unsigned char op, next;
	
	if (length == 0)
		return 1;	//a branch to itself, waiting for an interrupt
	
	op = loop[0];
	//the loop must begin loading or comparing: AND alone is not accepted
	if (op == 0x25 || op == 0x2D)
		return 0;
	first = memoryReadSize(loop, regD);
	if (first == 0 || first > length)
		return 0;
	if (first == length)
		return 1;
	
	//one more instruction, which must give the same result every time
	next = loop[first];
	if (op == 0xA5 || op == 0xAD || op == 0xAF)	//after LDA
	{
		if (next == 0xC9 || next == 0x29 || next == 0x89)	//CMP, AND, BIT immediate
			second = (flags & FLAG_M) ? 2 : 3;
		else if (next == 0xC5 || next == 0xCD || next == 0x25 || next == 0x2D || next == 0x24 || next == 0x2C)
			second = memoryReadSize(loop+first, regD);
	}
	else if (((op == 0xA6 || op == 0xAE) && next == 0xE0) ||	//LDX, CPX immediate
			 ((op == 0xA4 || op == 0xAC) && next == 0xC0))		//LDY, CPY immediate
		second = (flags & FLAG_X) ? 2 : 3;
	
	return second != 0 && first + second == length;
}
