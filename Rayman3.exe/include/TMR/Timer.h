#ifndef __TMR_TIMER_H__
#define __TMR_TIMER_H__

#include "TMR/Struct.h"

struct _stTimerCount;

struct _tdstTimer {
    short m_wTimerType;
    short m_wTimerState;
    struct _stTimerCount m_stTimerCount_InitValue;
    struct _stTimerCount m_stTimerCount_LastValue;
    struct _stTimerCount m_stTimerCount_TotalValue;
    unsigned int m_ulEventId;
    void (*m_p_fn_vEventCallback)(void);
};

extern unsigned char g_ucIndex1;
extern unsigned char g_ucIndex2;
extern unsigned char g_ucNbRLIUse;
extern float g_xPercent;
extern short TimerLibOk;
extern struct _tdstTimer a_stTimerTab[16];
extern unsigned char g_ucTmrModuleId;

void HIE_vSetCharactereRLI(unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, float xPercent);
short __stdcall TMR_fn_wCreateTimer(short wTimerType);
short __stdcall TMR_fn_wReadTimer(short wTimerHandle, struct _stTimerCount* p_stTimerCount);
short __stdcall TMR_fn_wResetTimer(short wTimerHandle);
short __stdcall TMR_fn_wSetTimerValue(short wTimerHandle, struct _stTimerCount* p_stValue);
short __stdcall TMR_fn_wStartTimer(short wTimerHandle);
short __stdcall TMR_fn_wWait(unsigned int ulTimeToWait);
short __stdcall TMR_fn_wInitLibrary(void);

#define C_uwTimerMaxCount       16
#define C_wTimerError			      32767
#define C_wTimerEvent           5
#define C_wTimerFrequencyMedium	1
#define C_wTimerPaused          4
#define C_wTimerReady           1
#define C_wTimerRunning         2
#define C_wTimerStop            3
#define C_wTimerUnused          0

#endif
