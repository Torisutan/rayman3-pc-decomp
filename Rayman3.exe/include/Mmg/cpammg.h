#ifndef __MMG_CPAMMG_H__
#define __MMG_CPAMMG_H__

#include <windows.h>
#include <stddef.h>
#include <stdlib.h>

#include "acp_base.h"

struct DNM_stDynamics;
struct MTH3D_tdstVector_;

extern unsigned char g_ucMmgModuleId;
extern unsigned char g_ucErmNbOfModule;
extern unsigned char Mmg_g_bAllocationError;
extern CRITICAL_SECTION g_MmgCriticalSection;
extern unsigned char g_a_ucBlocksNbInModule[255];
extern int g_d_stCurrentModeInfo;

void* malloc(size_t size);
ACP_tdxBool MEC_fn_bWallNormal(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stNormal);
void Mmg_fn_vDeleteBlock(unsigned char ucBlockId, unsigned char ucMode, struct tdstBlockInfoPriv_* p_stMyBlocksInfo);
void Mmg_fn_vDisableAllocationError(void);
void Mmg_fn_vEnableAllocationError(void);
void Mmg_fn_vFirstInitMmgModule(unsigned char ucMaxNbChannel);
void Mmg_fn_vInitSpecificBlock(unsigned char _ucBlockId, unsigned char _ucModuleId, struct tdstBlockInfoPriv_* _p_stMyBlocksInfo, unsigned int _ulSize, unsigned int _ulMaxNbOfMalloc, unsigned char _ucAlignment, unsigned char _ucMode);
void Mmg_fn_vWhereIs(void* p_vPtr, unsigned short* p_uwModuleBlockId, void** pp_vBeginAdr);
void Mmg_fn_v_InitMmg(unsigned char ucModuleId, unsigned char ucMaxBlocksNb);
void Mmg_fn_v_SetModeAlloc(unsigned char ucModuleId, unsigned char ucNewMode, unsigned char ucChannel);
unsigned __int64* fn_p_vDynAlloc(unsigned int ulSize);
void* fn_p_vGenAlloc(unsigned int ulSize, unsigned char ucChannel);
void* fn_p_vStaAlloc(unsigned int ulSize, unsigned char ucChannel);
void fn_vGenFree(void* p_vMemBlock, unsigned char ucChannel);
void fn_vStaFree(void* p_vMemBlock, unsigned char ucChannel);

#define C_p_cBlockNotValidKey ((char *)(0XFFFFFFFF))
#define C_ucMmgDefaultChannel (0)
#define C_ulDefaultMaxNbDynamicMalloc (100000)
#define E_ucDynamic (0xFF)
#define Mmg_MEnterCriticalSection() EnterCriticalSection (&g_MmgCriticalSection)
#define Mmg_MLeaveCriticalSection() LeaveCriticalSection (&g_MmgCriticalSection)
#define Mmg_M_SetModeAlloc4Ch(ModuleAbreviation, ucNewMode, C_ucMmgDefaultChannel) Mmg_fn_v_SetModeAlloc(g_uc##ModuleAbreviation##ModuleId, ucNewMode, C_ucMmgDefaultChannel)
#define Mmg_M_UpdateLastError(uwMyErr, szPersonalTxt) Erm_M_UpdateLastError (Mmg, C_ucErmDefaultChannel, uwMyErr, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, szPersonalTxt);
#define Mmg_fn_p_vAlloc4Ch(ulSize, ucChannel) fn_p_vGenAlloc((ulSize), (ucChannel))
#define Mmg_fn_vFree4Ch(p_vMmgBlock, ucChannel) fn_vGenFree (p_vMmgBlock, ucChannel)
#define unitAlloc unsigned long

#endif
