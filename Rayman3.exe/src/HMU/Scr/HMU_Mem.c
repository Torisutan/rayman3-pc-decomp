#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "AI.h"
#include "ERM.h"
#include "HMU.h"
#include "MMG.h"
#include "SVG.h"
#include "LDR/Specif/u_memory.h"

void* fn_p_vGenRealloc(void* p_vMemBlock, unsigned long ulSize, unsigned char ucChannel);

struct sceGsStoreImage {
    unsigned char data[0x60];
};

unsigned char g_ucHMUModuleId = C_ucModuleNotInitialized;
unsigned int HMU_g_ulLastSndDirectAlloc;
void* HMU_g_p_vSndDirectSoundAlloc[1000];

void* FUN_0049aeb0(void* p_vPointer, unsigned int u32Size, unsigned char bTempMalloc)
{
    void* p_vReturn = NULL;
    enum e_ucHMUStaticBlocks eMemoryBlockUse;
    void* p_vBeginBloc;
    unsigned short uwBlocId;

    HMU_fn_vEnterCriticalSection();
    if (u32Size == 0)
    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(10, g_ucHMUModuleId, 0, 5, -1, 255, 255, NULL);
    }
    Mmg_fn_vWhereIs(p_vPointer, &uwBlocId, &p_vBeginBloc);
    if (uwBlocId != 0xFFFF)
    {
        eMemoryBlockUse = (enum e_ucHMUStaticBlocks)(uwBlocId & 0xFF);
        if (bTempMalloc)
            Mmg_fn_vDisableAllocationError();
        Mmg_fn_v_SetModeAlloc(g_ucHMUModuleId, eMemoryBlockUse, 0);
        p_vReturn = fn_p_vGenRealloc(p_vPointer, u32Size, 0);
    }
    else
    {
        if (bTempMalloc)
            eMemoryBlockUse = (enum e_ucHMUStaticBlocks)(HMU_fn_ucGetActualTempMemoryBlockUsed() & 0xFF);
        else
            eMemoryBlockUse = (enum e_ucHMUStaticBlocks)(HMU_fn_ucGetActualNormalMemoryBlockUsed() & 0xFF);
    }
    if (p_vReturn == NULL)
    {
        if (bTempMalloc)
        {
            if (!HMU_g_stMemoryStructure.bUseDynamicMemory[eMemoryBlockUse])
                HMU_g_stMemoryStructure.bUseDynamicMemory[eMemoryBlockUse] = 1;
            Mmg_fn_v_SetModeAlloc(g_ucHMUModuleId, 255, 0);
            p_vReturn = fn_p_vGenAlloc(u32Size, 0);
            if (p_vReturn == NULL)
            {
                Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(10, g_ucHMUModuleId, 0, 6, -1, 255, 255, NULL);
            }
            else
                memcpy(p_vReturn, p_vPointer, u32Size);
        }
        else
        {
            Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(10, g_ucHMUModuleId, 0, 8, -1, 255, 255, NULL);
        }
    }
    Mmg_fn_vEnableAllocationError();
    HMU_fn_vLeaveCriticalSection();
    return p_vReturn;
}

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

void* FUN_0049b2a0(void* p_vPointer, unsigned int u32Size)
{
    unsigned int i;
    unsigned char ucOldHMUTempBloc;
    void* p_vReturn = NULL;
    void* p_vBeginBloc;
    unsigned short uwBlocId;

    HMU_fn_vEnterCriticalSection();
    Mmg_fn_vWhereIs(p_vPointer, &uwBlocId, &p_vBeginBloc);
    if (!HMU_fn_bIsInitialized() || uwBlocId == 0xFFFF)
    {
        for (i = 0; i <= HMU_g_ulLastSndDirectAlloc; i++)
        {
            if (HMU_g_p_vSndDirectSoundAlloc[i] == p_vPointer)
            {
                HMU_g_p_vSndDirectSoundAlloc[i] = realloc(p_vPointer, u32Size);
                return HMU_g_p_vSndDirectSoundAlloc[i];
            }
        }
    }
    if (HMU_fn_bIsInitialized())
    {
        ucOldHMUTempBloc = (unsigned char)HMU_fn_ucGetActualTempMemoryBlockUsed();

        if (HMU_g_stMemoryStructure.bIsInitialized[1])
            HMU_fn_vSetActualTempMemoryBlock(1);
        else
            HMU_fn_vSetActualTempMemoryBlock(1);
        p_vReturn = FUN_0049aeb0(p_vPointer, u32Size, 1);
        HMU_fn_vSetActualTempMemoryBlock(ucOldHMUTempBloc);
    }
    HMU_fn_vLeaveCriticalSection();
    return p_vReturn;
}
