#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "MMG.h"
#include "SVG.h"
#include "LDR/Specif/u_memory.h"

struct sceGsStoreImage {
    unsigned char data[0x60];
};

void HMU_fn_vFree(void** p_vPointer, unsigned char bTempMalloc)
{
    void* p_vBeginBloc;
    unsigned short uwBlocId;
    enum e_ucHMUStaticBlocks eMemoryBlockUse;

    HMU_fn_vEnterCriticalSection();
    if (!HMU_fn_bIsInitialized())
    {
        HMU_fn_vLeaveCriticalSection();
        return;
    }
    Mmg_fn_vWhereIs(*p_vPointer, &uwBlocId, &p_vBeginBloc);
    if (uwBlocId == 0xFFFF)
    {
        if (bTempMalloc)
            eMemoryBlockUse = (enum e_ucHMUStaticBlocks)(HMU_fn_ucGetActualTempMemoryBlockUsed() & 0xFF);
        else
            eMemoryBlockUse = (enum e_ucHMUStaticBlocks)(HMU_fn_ucGetActualNormalMemoryBlockUsed() & 0xFF);
        Mmg_fn_v_SetModeAlloc(g_ucHMUModuleId, 0xFF, 0);
    }
    else
    {
        eMemoryBlockUse = (enum e_ucHMUStaticBlocks)(uwBlocId & 0xFF);
        if (!HMU_g_stMemoryStructure.bIsInitialized[eMemoryBlockUse])
        {
            HMU_fn_vLeaveCriticalSection();
            return;
        }
        Mmg_fn_v_SetModeAlloc(g_ucHMUModuleId, (unsigned char)eMemoryBlockUse, 0);
    }
    HMU_g_stMemoryStructure.u32NumberOfAllocation[eMemoryBlockUse]--;
    fn_vGenFree(*p_vPointer, 0);
    *p_vPointer = NULL;
    HMU_fn_vLeaveCriticalSection();
}

void* HMU_fn_pvSndMalloc(unsigned int u32Size)
{
    unsigned int i;
    unsigned char ucOldHMUTempBloc;
    void* p_vReturn;
    static unsigned char bFirstTime = 1;

    HMU_fn_vEnterCriticalSection();
    if (bFirstTime)
    {
        memset(HMU_g_p_vSndDirectSoundAlloc, 0, sizeof(HMU_g_p_vSndDirectSoundAlloc));
        HMU_g_ulLastSndDirectAlloc = 0;
        bFirstTime = 0;
    }
    if (!HMU_fn_bIsInitialized())
    {
        p_vReturn = malloc(u32Size);

        for (i = 0; i < 1000 && HMU_g_p_vSndDirectSoundAlloc[i] != NULL; i++) ;
        if (i != 1000)
        {
            HMU_g_p_vSndDirectSoundAlloc[i] = p_vReturn;
            HMU_g_ulLastSndDirectAlloc = (i > HMU_g_ulLastSndDirectAlloc) ? i : HMU_g_ulLastSndDirectAlloc;
        }
        else
        {
            Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(10, g_ucHMUModuleId, 0, 9, -1, 255, 255, 0);
        }
    }
    else
    {
        ucOldHMUTempBloc = (unsigned char)HMU_fn_ucGetActualTempMemoryBlockUsed();

        if (HMU_g_stMemoryStructure.bIsInitialized[1])
            HMU_fn_vSetActualTempMemoryBlock(1);
        else
            HMU_fn_vSetActualTempMemoryBlock(1);
        p_vReturn = HMU_fn_p_vMalloc(u32Size, 1);
        HMU_fn_vSetActualTempMemoryBlock(ucOldHMUTempBloc);
    }
    HMU_fn_vLeaveCriticalSection();
    return p_vReturn;
}

void HMU_fn_vSndFree(void** p_vPointer)
{
    unsigned char bDirectFreeDone;
    unsigned int i;
    unsigned char ucOldHMUTempBloc;
    void* p_vBeginBloc;
    unsigned short uwBlocId;

    bDirectFreeDone = 0;
    HMU_fn_vEnterCriticalSection();
    Mmg_fn_vWhereIs(*p_vPointer, &uwBlocId, &p_vBeginBloc);
    if (HMU_fn_bIsInitialized() && uwBlocId != 0xFFFF)
    {

    }
    else
    {
        for (i = 0; i <= HMU_g_ulLastSndDirectAlloc && !bDirectFreeDone; i++)
        {
            if (HMU_g_p_vSndDirectSoundAlloc[i] == *p_vPointer)
            {
                free(*p_vPointer);
                *p_vPointer = NULL;
                HMU_g_p_vSndDirectSoundAlloc[i] = NULL;
                bDirectFreeDone = 1;
            }
        }
    }
    if (HMU_fn_bIsInitialized() && !bDirectFreeDone)
    {
        ucOldHMUTempBloc = (unsigned char)HMU_fn_ucGetActualTempMemoryBlockUsed();

        if (HMU_g_stMemoryStructure.bIsInitialized[1])
            HMU_fn_vSetActualTempMemoryBlock(1);
        else
            HMU_fn_vSetActualTempMemoryBlock(1);
        HMU_fn_vFree(p_vPointer, 1);
        HMU_fn_vSetActualTempMemoryBlock(ucOldHMUTempBloc);
    }
    HMU_fn_vLeaveCriticalSection();
}
