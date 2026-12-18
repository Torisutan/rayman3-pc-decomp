#ifndef __VID_SPECIF_MAIN_H__
#define __VID_SPECIF_MAIN_H__

extern int SND_g_iEnoughSound;
extern volatile int _gp;
extern void* a7_p_vBuffers64_Pointers[8];
extern unsigned int controller_val;
extern int defaultTh;
extern int g_start_it;
extern int videoDecTh;

void ErrMessage(char* message);
int GAM_fn_iGetCurrentLanguageNb(void);
void defMain(void);
void fn_vAllocBuffers64(void);
void initAll(char* bsfilename, float fVolume);
unsigned int movie(char* name, int interruptable, float fVolume);
int sceMpegInit(void);
void switchThread(void);

#endif
