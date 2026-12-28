#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "ERM.h"
#include "HMU.h"
#include "INO.h"
#include "MMG.h"
#include "LDR/Specif/u_memory.h"

unsigned char HMU_g_bInitialized = 0;
struct HMU_tdstMemoryStructure_ HMU_g_stMemoryStructure;

void HMU_fn_vFirstInit(void)
{
    HMU_fn_vCreateCriticalSection();
    HMU_fn_vEnterCriticalSection();

    if (g_ucHMUModuleId == 0xff) g_ucHMUModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_v_InitMmg(g_ucHMUModuleId, E_ucHMUMaxBlocksNb, 100000);
    Mmg_fn_cCheckAlignmentValidity();

    HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = E_ucHMUFixNormalMemoryBlock;
    HMU_g_stMemoryStructure.m_eActualTempMemoryBlock = E_ucHMUFixTempMemoryBlock;
    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUFixNormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUFixNormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUFixTempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUFixTempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMULevelNormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelNormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMULevelTempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelTempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUTransition1NormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition1NormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUTransition1TempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition1TempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUTransition2NormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition2NormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUTransition2TempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition2TempMemoryBlock] = 0;

    HMU_g_bInitialized = 1;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitNormalFixMemory(unsigned int _ulNormalMemSize)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vInitSpecificBlock(E_ucHMUFixNormalMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId], _ulNormalMemSize, 100000, 4, 13);

    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUFixNormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUFixNormalMemoryBlock] = 1;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitTempFixMemory(unsigned int _ulTempMemSize)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vInitSpecificBlock(E_ucHMUFixTempMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId], _ulTempMemSize, 100000, 4, 12);

    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUFixTempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUFixTempMemoryBlock] = 1;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitNormalLevelMemory(unsigned int _ulNormalMemSize)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vInitSpecificBlock(E_ucHMULevelNormalMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId], _ulNormalMemSize, 100000, 4, 13);

    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMULevelNormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelNormalMemoryBlock] = 1;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitTempLevelMemory(unsigned int _ulTempMemSize)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vInitSpecificBlock(E_ucHMULevelTempMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId], _ulTempMemSize, 100000, 4, 12);

    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMULevelTempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelTempMemoryBlock] = 1;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vDeleteLevelMemories(void)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vDeleteBlock(E_ucHMULevelNormalMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId]);
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelNormalMemoryBlock] = 0;

    Mmg_fn_vDeleteBlock(E_ucHMULevelTempMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId]);
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelTempMemoryBlock] = 0;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetMemoriesInFixMode(void)
{
    HMU_fn_vEnterCriticalSection();
    HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = E_ucHMUFixNormalMemoryBlock;
    HMU_g_stMemoryStructure.m_eActualTempMemoryBlock = E_ucHMUFixTempMemoryBlock;
    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetMemoriesInLevelMode(void)
{
    HMU_fn_vEnterCriticalSection();
    HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = E_ucHMULevelNormalMemoryBlock;
    HMU_g_stMemoryStructure.m_eActualTempMemoryBlock = E_ucHMULevelTempMemoryBlock;
    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetActualNormalMemoryBlock(unsigned char ucBlocNumber)
{
    HMU_fn_vEnterCriticalSection();
    HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = ucBlocNumber;
    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetActualTempMemoryBlock(unsigned char ucBlocNumber)
{
    HMU_fn_vEnterCriticalSection();
    HMU_g_stMemoryStructure.m_eActualTempMemoryBlock = ucBlocNumber;
    HMU_fn_vLeaveCriticalSection();
}

unsigned char HMU_fn_ucGetActualNormalMemoryBlockUsed(void)
{
    unsigned char ucReturn;
    HMU_fn_vEnterCriticalSection();
    ucReturn = HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock;
    HMU_fn_vLeaveCriticalSection();
    return ucReturn;
}

unsigned char HMU_fn_ucGetActualTempMemoryBlockUsed(void)
{
    unsigned char ucReturn;
    HMU_fn_vEnterCriticalSection();
    ucReturn = HMU_g_stMemoryStructure.m_eActualTempMemoryBlock;
    HMU_fn_vLeaveCriticalSection();
    return ucReturn;
}

unsigned char HMU_fn_ucGetFixNormalMemoryBlock(void)
{
    HMU_fn_vEnterCriticalSection();
    HMU_fn_vLeaveCriticalSection();
    return E_ucHMUFixNormalMemoryBlock;
}

unsigned char HMU_fn_ucGetLevelNormalMemoryBlock(void)
{
    HMU_fn_vEnterCriticalSection();
    HMU_fn_vLeaveCriticalSection();
    return 2;
}

void HMU_fn_vInitNormalTransition1Memory(unsigned int _ulNormalMemSize)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vInitSpecificBlock(E_ucHMUTransition1NormalMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId], _ulNormalMemSize, 100000, 4, 13);

    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUTransition1NormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition1NormalMemoryBlock] = 1;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitTempTransition1Memory(unsigned int _ulTempMemSize)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vInitSpecificBlock(E_ucHMUTransition1TempMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId], _ulTempMemSize, 100000, 4, 12);

    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUTransition1TempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition1TempMemoryBlock] = 1;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitNormalTransition2Memory(unsigned int _ulNormalMemSize)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vInitSpecificBlock(E_ucHMUTransition2NormalMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId], _ulNormalMemSize, 100000, 4, 13);

    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUTransition2NormalMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition2NormalMemoryBlock] = 1;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitTempTransition2Memory(unsigned int _ulTempMemSize)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vInitSpecificBlock(E_ucHMUTransition2TempMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId], _ulTempMemSize, 100000, 4, 12);

    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUTransition2TempMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition2TempMemoryBlock] = 1;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vDeleteTransition1Memories(void)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vDeleteBlock(E_ucHMUTransition1NormalMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId]);
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition1NormalMemoryBlock] = 0;

    Mmg_fn_vDeleteBlock(E_ucHMUTransition1TempMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId]);
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition1TempMemoryBlock] = 0;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vDeleteTransition2Memories(void)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vDeleteBlock(E_ucHMUTransition2NormalMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId]);
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition2NormalMemoryBlock] = 0;

    Mmg_fn_vDeleteBlock(E_ucHMUTransition2TempMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId]);
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUTransition2TempMemoryBlock] = 0;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetMemoriesInTransition1Mode(void)
{
    HMU_fn_vEnterCriticalSection();
    HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = E_ucHMUTransition1NormalMemoryBlock;
    HMU_g_stMemoryStructure.m_eActualTempMemoryBlock = E_ucHMUTransition1TempMemoryBlock;
    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetMemoriesInTransition2Mode(void)
{
    HMU_fn_vEnterCriticalSection();
    HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = E_ucHMUTransition2NormalMemoryBlock;
    HMU_g_stMemoryStructure.m_eActualTempMemoryBlock = E_ucHMUTransition2TempMemoryBlock;
    HMU_fn_vLeaveCriticalSection();
}

unsigned char HMU_fn_ucGetTransition1NormalMemoryBlock(void)
{
    HMU_fn_vEnterCriticalSection();
    HMU_fn_vLeaveCriticalSection();
    return 4;
}

unsigned char HMU_fn_ucGetTransition2NormalMemoryBlock(void)
{
    HMU_fn_vEnterCriticalSection();
    HMU_fn_vLeaveCriticalSection();
    return 6;
}

void HMU_fn_vInitBinaryMemory(unsigned int _ulNormalMemSize)
{
    HMU_fn_vEnterCriticalSection();

    Mmg_fn_vInitSpecificBlock(E_ucHMUBinaryMemoryBlock, g_ucHMUModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucHMUModuleId], _ulNormalMemSize, 100000, 4, 12);

    HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUBinaryMemoryBlock] = 0;
    HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUBinaryMemoryBlock] = 1;

    HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetMemoriesInBinaryMode(void)
{
    HMU_fn_vEnterCriticalSection();
    HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = E_ucHMUBinaryMemoryBlock;
    HMU_fn_vLeaveCriticalSection();
}

void* HMU_fn_p_vMalloc(unsigned int u32Size, unsigned char bTempMalloc)
{
    void* p_vReturn;
    enum e_ucHMUStaticBlocks eMemoryBlockUse;

    HMU_fn_vEnterCriticalSection();
    if (bTempMalloc)
    {
        eMemoryBlockUse = HMU_fn_ucGetActualTempMemoryBlockUsed();
    }
    else
    {
        eMemoryBlockUse = HMU_fn_ucGetActualNormalMemoryBlockUsed();
    }
    if (u32Size == 0)
    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(10, g_ucHMUModuleId, 0, 4, -1, 255, 255, NULL);
    }
    if (bTempMalloc)
    {
        Mmg_fn_vDisableAllocationError();
    }
    Mmg_fn_v_SetModeAlloc(g_ucHMUModuleId, eMemoryBlockUse, 0);
    p_vReturn = fn_p_vGenAlloc(u32Size, 0);
    if (p_vReturn == NULL)
    {
        if (bTempMalloc)
        {
            if (!HMU_g_stMemoryStructure.bUseDynamicMemory[eMemoryBlockUse])
            {
                HMU_g_stMemoryStructure.bUseDynamicMemory[eMemoryBlockUse] = 1;
            }
            Mmg_fn_v_SetModeAlloc(g_ucHMUModuleId, 255, 0);
            p_vReturn = fn_p_vGenAlloc(u32Size, 0);
            if (p_vReturn == NULL)
            {
                Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(10, g_ucHMUModuleId, 0, 6, -1, 255, 255, NULL);
            }
        }
        else
        {
            Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(10, g_ucHMUModuleId, 0, 8, -1, 255, 255, NULL);
        }
    }
    Mmg_fn_vEnableAllocationError();
    if (!bTempMalloc && p_vReturn != NULL)
    {
        memset(p_vReturn, 0, u32Size);
    }
    HMU_g_stMemoryStructure.u32NumberOfAllocation[eMemoryBlockUse]++;
    HMU_fn_vLeaveCriticalSection();
    return p_vReturn;
}
