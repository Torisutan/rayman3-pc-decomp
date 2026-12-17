#ifndef __TMR_TIMER_H__
#define __TMR_TIMER_H__

#include "TMR/Timer.h"

extern unsigned char g_ucIndex1;
extern unsigned char g_ucIndex2;
extern unsigned char g_ucNbRLIUse;
extern float g_xPercent;
extern short TimerLibOk;
extern struct _tdstTimer a_stTimerTab[16];
extern unsigned char g_ucTmrModuleId;

void HIE_vSetCharactereRLI(unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, float xPercent);

#endif
