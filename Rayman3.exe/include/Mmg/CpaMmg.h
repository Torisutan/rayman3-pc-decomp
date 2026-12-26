#ifndef __MMG_CPAMMG_H__
#define __MMG_CPAMMG_H__

#include <windows.h>
#include <stddef.h>
#include <stdlib.h>

struct tdstBlockInfo_ {
    int p_cBeginBlock;
    int p_cEndBlock;
    int p_cFirstFree;
    int p_cMaxMem;
};

extern unsigned char g_ucMmgModuleId;
extern unsigned char g_ucErmNbOfModule;
extern struct tdstBlockInfoPriv_* g_a_p_stMmgModuleBlocksInfo[255];
extern unsigned char Mmg_g_bAllocationError;
extern CRITICAL_SECTION g_MmgCriticalSection;
extern unsigned char g_a_ucBlocksNbInModule[255];
extern int g_d_p_stMmgModuleDynInfo;
extern struct tdstCurrentModeInfo_* g_d_stCurrentModeInfo;

void Mmg_fn_cCheckAlignmentValidity(void);
void* malloc(size_t size);
void Mmg_fn_vDeleteBlock(unsigned char ucBlockId, unsigned char ucMode, struct tdstBlockInfoPriv_* p_stMyBlocksInfo);
void Mmg_fn_vDisableAllocationError(void);
void Mmg_fn_vEnableAllocationError(void);
void Mmg_fn_vFirstInitMmgModule(unsigned char ucMaxNbChannel);
void Mmg_fn_vInitSpecificBlock(unsigned char _ucBlockId, unsigned char _ucModuleId, struct tdstBlockInfoPriv_* _p_stMyBlocksInfo, unsigned int _ulSize, unsigned int _ulMaxNbOfMalloc, unsigned char _ucAlignment, unsigned char _ucMode);
void Mmg_fn_vWhereIs(void* p_vPtr, unsigned short* p_uwModuleBlockId, void** pp_vBeginAdr);
void Mmg_fn_v_InitMmg(unsigned char ucModuleId, unsigned char ucMaxBlocksNb);
void Mmg_fn_v_SetModeAlloc(unsigned char ucModuleId, unsigned char ucNewMode, unsigned char ucChannel);
void* fn_p_vDynAlloc(unsigned long ulSize, unsigned char ucChannel);
void* fn_p_vGenAlloc(unsigned int ulSize, unsigned char ucChannel);
void* fn_p_vStaAlloc(unsigned int ulSize, unsigned char ucChannel);
void fn_vGenFree(void* p_vMemBlock, unsigned char ucChannel);
void fn_vStaFree(void* p_vMemBlock, unsigned char ucChannel);

#define C_BlockWithFreeFlag 0
#define C_BlockWithoutFreeFlag 1
#define C_Check_AlignementFlag 4
#define C_Check_OverflowFlag 8
#define C_FillTheBlockWithCleanKeyFlag 2
#define C_p_cBlockNotValidKey ((char *)(0XFFFFFFFF))
#define C_ucFalse (0)
#define C_ucMmgDefaultChannel (0)
#define C_ucMmgDefaultGroup (0)
#define C_ucTrue (0xFF)
#define C_ulDefaultMaxNbDynamicMalloc (100000)
#define C_uwAllocSize (4)
#define C_uwShiftAllocSize (2)
#define E_ucDynamic (0xFF)
#define Mmg_MCreateCriticalSection() InitializeCriticalSection (&g_MmgCriticalSection)
#define Mmg_MEnterCriticalSection() EnterCriticalSection (&g_MmgCriticalSection)
#define Mmg_MLeaveCriticalSection() LeaveCriticalSection (&g_MmgCriticalSection)
#define Mmg_M_BigBoundSize(ulSize, ucAlignment) \
 \
        \
				 \
                if ( (ulSize) & (unsigned long)(ucAlignment-1)) {\
				 \
                  \
                  \
                (ulSize) = ((ulSize) & (~((unsigned long)(ucAlignment-1)))) + ucAlignment;\
                }
#define Mmg_M_InitMmg(ModuleName) Mmg_M_InitMmgV5_1_0(ModuleName, C_ulDefaultMaxNbDynamicMalloc)
#define Mmg_M_InitMmgV5_1_0(ModuleName, ulMaxNbDynamicMalloc) Mmg_fn_v_InitMmg(g_uc##ModuleName##ModuleId, E_uc##ModuleName##MaxBlocksNb, ulMaxNbDynamicMalloc)
#define Mmg_M_PrintBlockStatisticWithModuleId(ucModuleId, ucBlockId) \
	Mmg_fn_vPrintBlockStatistic (ucModuleId, g_a_p_stMmgModuleBlocksInfo[ucModuleId], ucBlockId);
#define Mmg_M_SetModeAlloc4Ch(ModuleAbreviation, ucNewMode, C_ucMmgDefaultChannel) Mmg_fn_v_SetModeAlloc(g_uc##ModuleAbreviation##ModuleId, ucNewMode, C_ucMmgDefaultChannel)
#define Mmg_M_UpdateLastError(uwMyErr, szPersonalTxt) Erm_M_UpdateLastError (Mmg, C_ucErmDefaultChannel, uwMyErr, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, szPersonalTxt);
#define Mmg_M_UpdateLastErrorWithCurrentModeInfo(uwMyErr, szPersonalTxt, ucChannel) Erm_M_UpdateLastError (Mmg, C_ucErmDefaultChannel, uwMyErr, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, szPersonalTxt);
#define Mmg_M_UpdateLastErrorWithModuleIdAnducModeReference(ucModuleId, ucMode, uwMyErr, szPersonalTxt) Erm_M_UpdateLastError (Mmg, C_ucErmDefaultChannel, uwMyErr, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, szPersonalTxt);
#define Mmg_M_ucIsStaticMode(ucChannel) ((g_d_stCurrentModeInfo[ucChannel]).ucMode!= E_ucDynamic)
#define Mmg_fn_p_vAlloc4Ch(ulSize, ucChannel) fn_p_vGenAlloc((ulSize), (ucChannel))
#define Mmg_fn_vFree4Ch(p_vMmgBlock, ucChannel) fn_vGenFree (p_vMmgBlock, ucChannel)
#define __CPAMMG_EXTERN extern
#define unitAlloc unsigned long

#endif
