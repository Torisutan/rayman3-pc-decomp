#ifndef __HMU_SCR_HMU_PUBLIC_H__
#define __HMU_SCR_HMU_PUBLIC_H__

enum e_ucHMUStaticBlocks {
    E_ucHMUFirstMemoryBlock = 0,
    E_ucHMUFixNormalMemoryBlock = 0,
    E_ucHMUFixTempMemoryBlock = 1,
    E_ucHMULevelNormalMemoryBlock = 2,
    E_ucHMULevelTempMemoryBlock = 3,
    E_ucHMUTransition1NormalMemoryBlock = 4,
    E_ucHMUTransition1TempMemoryBlock = 5,
    E_ucHMUTransition2NormalMemoryBlock = 6,
    E_ucHMUTransition2TempMemoryBlock = 7,
    E_ucHMUBinaryMemoryBlock = 8,
    E_ucHMUMaxBlocksNb = 9,
};

struct HMU_tdstMemoryStructure_ {
    enum e_ucHMUStaticBlocks m_eActualNormalMemoryBlock;
    enum e_ucHMUStaticBlocks m_eActualTempMemoryBlock;
    unsigned char bUseDynamicMemory[9];
    unsigned char bIsInitialized[9];
    unsigned int u32NumberOfAllocation[9];
};

extern int g_a_p_stMmgModuleBlocksInfo[255];
extern unsigned char g_ucHMUModuleId;
extern struct HMU_tdstMemoryStructure_ HMU_g_stMemoryStructure;

void* HMU_fn_p_vMalloc(unsigned int u32Size, unsigned char bTempMalloc);
unsigned char HMU_fn_ucGetActualNormalMemoryBlockUsed(void);
unsigned char HMU_fn_ucGetActualTempMemoryBlockUsed(void);
unsigned char HMU_fn_ucGetFixNormalMemoryBlock(void);
unsigned char HMU_fn_ucGetLevelNormalMemoryBlock(void);
unsigned char HMU_fn_ucGetTransition1NormalMemoryBlock(void);
unsigned char HMU_fn_ucGetTransition2NormalMemoryBlock(void);
void HMU_fn_vDeleteLevelMemories(void);
void HMU_fn_vDeleteTransition1Memories(void);
void HMU_fn_vDeleteTransition2Memories(void);
void HMU_fn_vFirstInit(void);
void HMU_fn_vInitBinaryMemory(unsigned int _ulNormalMemSize);
void HMU_fn_vInitNormalFixMemory(unsigned int _ulNormalMemSize);
void HMU_fn_vInitNormalLevelMemory(unsigned int _ulNormalMemSize);
void HMU_fn_vInitNormalTransition1Memory(unsigned int _ulNormalMemSize);
void HMU_fn_vInitNormalTransition2Memory(unsigned int _ulNormalMemSize);
void HMU_fn_vInitTempFixMemory(unsigned int _ulTempMemSize);
void HMU_fn_vInitTempLevelMemory(unsigned int _ulTempMemSize);
void HMU_fn_vInitTempTransition1Memory(unsigned int _ulTempMemSize);
void HMU_fn_vInitTempTransition2Memory(unsigned int _ulTempMemSize);
void HMU_fn_vSetActualNormalMemoryBlock(unsigned char ucBlocNumber);
void HMU_fn_vSetActualTempMemoryBlock(unsigned char ucBlocNumber);
void HMU_fn_vSetMemoriesInBinaryMode(void);
void HMU_fn_vSetMemoriesInFixMode(void);
void HMU_fn_vSetMemoriesInLevelMode(void);
void HMU_fn_vSetMemoriesInTransition1Mode(void);
void HMU_fn_vSetMemoriesInTransition2Mode(void);

#endif
