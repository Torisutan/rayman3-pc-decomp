#ifndef __TMR_SPECIF_TIMERPRV_H__
#define __TMR_SPECIF_TIMERPRV_H__

struct _stTimerCount;

unsigned int fn_ulTimerTickPerSecond(void);
unsigned int fn_ulTimerEventTickPerSecond(short wTimerType);
unsigned int fn_ulTimerWaitTicksPerSecond(void);
void fn_vTimerGetCounter(void* unused, struct _stTimerCount* p_stValue);
void fn_vTimerWait(unsigned int ulTicksToWait);

#endif
