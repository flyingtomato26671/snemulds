#define MIXBUFSIZE 64
#define MIXRATE 30000

//Samples per Timer2 IRQ
#define APU_SAMPLES_PER_TICK (MIXBUFSIZE - 1)

//SPC700 speed in PocketSPC v0.9 mode: cycle budget (as taken by ApuExecute) per audio sample. Higher = faster.
//473 matches ~13000 slices/s of 1092, measured on Mega Man X while the music sounded right
#define APU_UNITS_PER_SAMPLE 473

//Max time the SPC700 may catch up after the ARM7 falls behind: 16 Timer2 periods (~34ms)
#define APU_MAX_BACKLOG_SAMPLES (APU_SAMPLES_PER_TICK * 16)
#define APU_MAX_BACKLOG_UNITS (APU_MAX_BACKLOG_SAMPLES * APU_UNITS_PER_SAMPLE)
