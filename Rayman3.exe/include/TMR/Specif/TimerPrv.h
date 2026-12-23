#ifndef __TMR_SPECIF_TIMERPRV_H__
#define __TMR_SPECIF_TIMERPRV_H__

struct _stTimerCount;

extern short TMR_g_wErmOK;
extern unsigned int a3_ulEventFrequency[3];
extern unsigned int a3_ulTimerFrequency[3];
extern short wTimerCount;

unsigned int fn_ulTimerTickPerSecond(void);
unsigned int fn_ulTimerEventTickPerSecond(short wTimerType);
unsigned int fn_ulTimerWaitTicksPerSecond(void);
void fn_vTimerGetCounter(void* unused, struct _stTimerCount* p_stValue);
void fn_vTimerWait(unsigned int ulTicksToWait);

#endif
