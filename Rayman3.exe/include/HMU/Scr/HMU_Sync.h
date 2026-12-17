#ifndef __HMU_SCR_HMU_SYNC_H__
#define __HMU_SCR_HMU_SYNC_H__

#include "RND/RND_Main.h"

extern unsigned char HMU_g_bInitialized;
extern unsigned char HMU_g_bHMU_CS_Created;
extern struct _stCriticalSection g_stHMU_CS;

unsigned char HMU_fn_bIsInitialized(void);
void HMU_fn_vEnterCriticalSection(void);
void HMU_fn_vLeaveCriticalSection(void);

#endif
