#ifndef __AI_AIBASE_DSGMEM_H__
#define __AI_AIBASE_DSGMEM_H__

#include "AI/AIGame/EnumVar.h"
#include "GAM/InitEnum.h"

struct AI_tdstMind_;
struct tdstGetSetParam_;

struct tdstDsgMem_ {
    struct tdstDsgVar_** p_p_stDsgVar;
    int p_cDsgMemBufferInit;
    int p_cDsgMemBuffer;
};

struct tdstDsgVarInfo_ {
    unsigned int ulOffsetInDsgMem;
    enum tdeDsgVarTypeId_ eDsgVarTypeId;
    unsigned short eSaveType;
    enum tdeObjectTreeInit_ eInitType;
};

struct tdstDsgVar_ {
    int p_cDsgMemDefaultInit;
    struct tdstDsgVarInfo_* p_stDsgVarInfo;
    unsigned int ulSize;
    unsigned char ucNbDsgVar;
};

#define DSG_VAR_INFO_FIELD(mind, id, field, type) \
    (*(type*)((char*)&(*(mind)->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo->field + (id) * (int)sizeof(struct tdstDsgVarInfo_)))

unsigned char fn_ucGetDsgVar(unsigned char ucId, unsigned char ucIndex, struct AI_tdstMind_* p_stPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVar0To255(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVar0To65535(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarAction(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarArray(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarBoolean(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarCaps(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarComport(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarFloat(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarGameMaterial(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarGraph(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarInput(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarInteger(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarLight(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarList(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarPerso(void* pMyVarAddr, unsigned char unused, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarPositiveInteger(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarSOLinks(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarSoundEvent(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarSuperObject(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarText(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarVector(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarVisualMaterial(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVarWayPoint(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVar_128To127(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetDsgVar_32768To32767(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVar(unsigned char ucId, unsigned char ucIndex, struct AI_tdstMind_* p_stPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVar0To255(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVar0To65535(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarAction(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarArray(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarBoolean(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarCaps(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarComport(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarFloat(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarGameMaterial(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarGraph(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarInput(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarInteger(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarLight(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarList(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarPerso(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarPositiveInteger(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarSOLinks(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarSoundEvent(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarSuperObject(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarText(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarVector(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarVisualMaterial(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVarWayPoint(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVar_128To127(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetDsgVar_32768To32767(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam);
unsigned int fn_ulSizeOfDsgVar(enum tdeDsgVarTypeId_ eDsgVarTypeId, unsigned char ucNbElt);

#define M_GetDsgMemBuffer(p_stMind)        (AI_M_p_stGetDsgMem(p_stMind)->p_cDsgMemBuffer)
#define M_GetDsgMemDefaultInit(p_stMind)       (AI_M_GetDsgVarModel(p_stMind)->p_cDsgMemDefaultInit)
#define M_GetDsgVar(p_stMind)              (*(AI_M_p_stGetDsgMem(p_stMind)->p_p_stDsgVar))
#define M_GetDsgVarAddr(p_stMind,ucId)     (M_GetDsgMemBuffer(p_stMind)+M_GetDsgVarOffset(p_stMind,ucId))
#define M_GetDsgVarAddrDefault(p_stMind,ucId)  (M_GetDsgMemDefaultInit(p_stMind)+M_GetDsgVarOffset(p_stMind,ucId))
#define M_GetDsgVarInfo(p_stMind,ucId)     (&(M_GetDsgVar(p_stMind)->p_stDsgVarInfo[ucId]))
#define M_GetDsgVarInitType(p_stMind,ucId) (M_GetDsgVarInfo(p_stMind,ucId)->eInitType)
#define M_GetDsgVarOffset(p_stMind,ucId)   (M_GetDsgVarInfo(p_stMind,ucId)->ulOffsetInDsgMem)
#define M_GetDsgVarSaveType(p_stMind,ucId) (M_GetDsgVarInfo(p_stMind,ucId)->eSaveType)
#define M_GetDsgVarType(p_stMind,ucId)     (M_GetDsgVarInfo(p_stMind,ucId)->eDsgVarTypeId)
#define M_GetNbDsgVar(p_stMind)                (AI_M_GetDsgVarModel(p_stMind)->ucNbDsgVar)

#endif
