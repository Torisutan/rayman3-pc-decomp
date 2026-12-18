#include <stddef.h>
#include <string.h>
#include "MAT.h"
#include "MTH.h"
#include "GAM.h"
#include "acp_base.h"
#include "AI.h"
#include "ActParam.h"
#include "COL.h"
#include "ERM.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "MEC.h"
#include "SAI.h"
#include "LDR/Specif/u_memory.h"

__inline struct tdstIntelligence_* fn_p_stSimulateAllocIntelligence(char** p_ptr, struct tdstScriptAI_** p_p_stScriptAI)
{
    struct tdstIntelligence_* p_stIntelligence;
    unsigned char ucActionTableNbEntry;

    ucActionTableNbEntry = (*p_p_stScriptAI)->ucActionTableNbEntry;
    p_stIntelligence = NULL;
    if ((*p_p_stScriptAI)->ulNbComport != 0)
    {
        p_stIntelligence = (struct tdstIntelligence_*)*p_ptr;
        memset(*p_ptr, 0, sizeof(struct tdstIntelligence_));
        *p_ptr += sizeof(struct tdstIntelligence_);
        p_stIntelligence->p_p_stScriptAI = p_p_stScriptAI;
        p_stIntelligence->ulNoComportInit = (*p_p_stScriptAI)->ulNoComportInitDefault;
        p_stIntelligence->p_stActionTable = fn_p_stSimulateAllocActionTable(p_ptr, ucActionTableNbEntry);
    }
    return p_stIntelligence;
}

__inline char* fn_p_cSimulateAllocBuffer(char** p_ptr, unsigned int ulSize)
{
    char* p_cBuffer;

    p_cBuffer = *p_ptr;
    *p_ptr += ulSize;
    memset(p_cBuffer, 0, ulSize);
    return p_cBuffer;
}

__inline struct tdstDsgMem_* fn_p_stSimulateAllocDsgMem(char** p_ptr, struct tdstDsgVar_** p_p_stDsgVar, unsigned int ulSize)
{
    struct tdstDsgMem_* p_stDsgMem;

    p_stDsgMem = (struct tdstDsgMem_*)*p_ptr;
    memset(*p_ptr, 0, sizeof(struct tdstDsgMem_));
    *p_ptr += sizeof(struct tdstDsgMem_);
    p_stDsgMem->p_p_stDsgVar = p_p_stDsgVar;
    p_stDsgMem->p_cDsgMemBufferInit = 0;
    p_stDsgMem->p_cDsgMemBuffer = (int)fn_p_cSimulateAllocBuffer(p_ptr, ulSize);
    return p_stDsgMem;
}

static __inline void fn_vReinitComports(struct AI_tdstMind_* p_stMind)
{
    fn_vSetUltraOperatorPerso(NULL, NULL);
    if (p_stMind)
    {
        if (p_stMind->p_stIntelligence)
            fn_vReinitComport(p_stMind->p_stIntelligence);
        if (p_stMind->p_stReflex)
            fn_vReinitComport(p_stMind->p_stReflex);
    }
}

__inline void fn_vInsertOneDsgVarInSAI(void* p_vAddr, enum tdeDsgVarTypeId_ eDsgVarType, unsigned short eFlags)
{
    switch (eDsgVarType)
    {
    case eDsgVarType_WayPoint:
    case eDsgVarType_Comport:
    case eDsgVarType_Action:
    case eDsgVarType_Perso:
    case eDsgVarType_GameMaterial:
    case eDsgVarType_VisualMaterial:
        SAI_fn_bInsertPointerInTable(p_vAddr, eFlags);
        break;
    case eDsgVarType_List:
    case eDsgVarType_PersoArray:
    case eDsgVarType_VectorArray:
    case eDsgVarType_FloatArray:
    case eDsgVarType_IntegerArray:
    case eDsgVarType_WayPointArray:
    case eDsgVarType_GraphArray:
    case eDsgVarType_TextArray:
    case eDsgVarType_SoundEventArray:
        break;
    default:
        SAI_fn_bInsertArrayInTable(p_vAddr, fn_ulSizeOfDsgVar(eDsgVarType, 0), eFlags);
        break;
    }
}

struct AI_tdstMind_* fn_pstAllocMind(void)
{
    extern void* HMU_fn_p_vMalloc(unsigned int u32Size,
                                  unsigned char bTempMalloc);
    struct AI_tdstMind_* p_stMind;

    p_stMind = HMU_fn_p_vMalloc(sizeof(struct AI_tdstMind_), 0);
    p_stMind->p_stAIModel = NULL;
    p_stMind->p_stIntelligence = NULL;
    p_stMind->p_stReflex = NULL;
    p_stMind->p_stDsgMem = NULL;
    p_stMind->bDoingIntel = 0;

    return p_stMind;
}

void AI_fn_vFirstInit(void)
{
    if (g_ucAIModuleId == 255)
        g_ucAIModuleId = Erm_fn_ucInitErrMsg();
}

ACP_tdxBool fn_bDoIntelligencePerso(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct AI_tdstMind_* p_stPerso;
    p_stPerso = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    p_stPerso->bDoingIntel = 1;

    if (p_stPerso->p_stIntelligence != NULL)
        return fn_bIntelligenceEngine(p_SuperObjPerso, p_stPerso->p_stIntelligence);

    return 0;
}

ACP_tdxBool fn_bDoReflexPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct AI_tdstMind_* p_stPerso;

    p_stPerso = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    p_stPerso->bDoingIntel = 0;
    if (p_stPerso->p_stReflex != NULL) {
        return fn_bIntelligenceEngine(p_SuperObjPerso, p_stPerso->p_stReflex);
    }
    return 0;
}

void fn_vReinitDesignerVariablesWithFlags(struct AI_tdstMind_* p_stMind, enum tdeObjectTreeInit_ eObjIniType)
{
    if (p_stMind != NULL)
    {
        if (p_stMind->p_stDsgMem != NULL)
        {
            char* ptrSrc = NULL;
            char* ptrDst = (char*)p_stMind->p_stDsgMem->p_cDsgMemBuffer;
            unsigned char ucVarId;

            if (p_stMind->p_stDsgMem->p_cDsgMemBufferInit == NULL)
            {
                ptrSrc = (char*)p_stMind->p_stAIModel->p_stDsgVar->p_cDsgMemDefaultInit;
            }
            else
            {
                ptrSrc = (char*)p_stMind->p_stDsgMem->p_cDsgMemBufferInit;
            }

            for (ucVarId = 0; ucVarId < p_stMind->p_stAIModel->p_stDsgVar->ucNbDsgVar; ucVarId++)
            {
                enum tdeDsgVarTypeId_ eDsgVarType = (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].eDsgVarTypeId;

                if (eDsgVarType == eDsgVarType_List)
                {
                    struct tdstList_* p_stDstList = (struct tdstList_*)(ptrDst + (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem);
                    struct tdstList_* p_stSrcList = (struct tdstList_*)(ptrSrc + (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem);

                    p_stDstList->p_hTabElt = p_stSrcList->p_hTabElt;
                    p_stDstList->ucNbElt = 0;
                    p_stDstList->ucMaxSize = p_stSrcList->ucMaxSize;
                }
                else
                {
                    enum tdeObjectTreeInit_ eFlags = (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].eInitType;

                    if (eObjIniType <= eFlags)
                    {
                        unsigned int ulMyVarOffset = (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem;
                        unsigned int ulMyVarSize;

                        if (fn_GetDsgVarType(eDsgVarType) == 42)
                        {
                            struct tdstArray_* p_stArray = (struct tdstArray_*)((char*)p_stMind->p_stAIModel->p_stDsgVar->p_cDsgMemDefaultInit + (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem);
                            ulMyVarSize = fn_ulSizeOfDsgVar(eDsgVarType, p_stArray->ucMaxSize);
                        }
                        else
                            ulMyVarSize = fn_ulSizeOfDsgVar(eDsgVarType, 0);
                        memcpy(ptrDst + ulMyVarOffset, ptrSrc + ulMyVarOffset, ulMyVarSize);
                    }
                }
            }
        }
    }
}

unsigned char fn_ucIsRuleInActionTable(struct tdstIntelligence_* p_stIntelligence, unsigned char ucNumRule)
{

    unsigned char ucNbEntries;
    unsigned char ucCurrentEntry;
    struct tdstActionTableEntry_* p_stEntry;

    ucNbEntries = p_stIntelligence->p_stActionTable->ucNbEntries;

    if (p_stIntelligence->p_stActionTable->ucNbEntriesUsed ? 1 : 0)
    {
        p_stEntry = p_stIntelligence->p_stActionTable->p_stEntry;
        for (ucCurrentEntry = 0; ucCurrentEntry < ucNbEntries; ucCurrentEntry++, p_stEntry++)
        {
            if (p_stEntry->bUsed)
            {
                if (p_stEntry->ucNumRule == ucNumRule)
                {
                    return ucCurrentEntry;
                }
            }
        }
    }
    return ucNbEntries;
}
