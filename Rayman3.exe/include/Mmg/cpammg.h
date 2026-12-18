#ifndef __MMG_CPAMMG_H__
#define __MMG_CPAMMG_H__

#include <stddef.h>
#include <stdlib.h>

#include "RND/RND_Main.h"
#include "acp_base.h"

struct DNM_stDynamics;
struct MTH3D_tdstVector_;
struct _stCriticalSection;

extern unsigned char g_ucMmgModuleId;
extern unsigned char g_ucErmNbOfModule;
extern unsigned char Mmg_g_bAllocationError;
extern struct _stCriticalSection g_MmgCriticalSection;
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
void PS2_fn_vEnterCriticalSection(struct _stCriticalSection* p_stCS);
void PS2_fn_vLeaveCriticalSection(struct _stCriticalSection* p_stCS);
unsigned __int64* fn_p_vDynAlloc(unsigned int ulSize);
void* fn_p_vGenAlloc(unsigned int ulSize, unsigned char ucChannel);
void* fn_p_vStaAlloc(unsigned int ulSize, unsigned char ucChannel);
void fn_vGenFree(void* p_vMemBlock, unsigned char ucChannel);
void fn_vStaFree(void* p_vMemBlock, unsigned char ucChannel);

#endif
