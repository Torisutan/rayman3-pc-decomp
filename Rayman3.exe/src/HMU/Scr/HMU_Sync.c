#include "AI.h"
#include "RND.h"
#include "HMU.h"
#include "IPT.h"
#include "MMG.h"

unsigned char HMU_g_bHMU_CS_Created = 0;
CRITICAL_SECTION g_stHMU_CS;

void HMU_fn_vCreateCriticalSection(void)
{
    if (!HMU_g_bHMU_CS_Created)
    {
        InitializeCriticalSection(&g_stHMU_CS);
        HMU_g_bHMU_CS_Created = 1;
    }
}

void HMU_fn_vEnterCriticalSection(void)
{
    if (!HMU_g_bHMU_CS_Created)
    {
        HMU_fn_vCreateCriticalSection();
    }
    EnterCriticalSection(&g_stHMU_CS);
}

void HMU_fn_vLeaveCriticalSection(void)
{
    LeaveCriticalSection(&g_stHMU_CS);
}

unsigned char HMU_fn_bIsInitialized(void)
{
    return HMU_g_bInitialized;
}
