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

void __cdecl fn_vInsertDsgvarOneDsgVarInSAI(char *p_MyVarAddr, enum tdeDsgVarTypeId_ eDsgVarType, SAI_tdeFlags eFlags);

#define AI_M_GetDsgVarModel(p_stMind)           ((p_stMind)->p_stAIModel->p_stDsgVar)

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

void __cdecl ReinitDesignerVariables(struct AI_tdstMind_ *p_stMind)
{
    if (p_stMind != NULL)
    {

        if (p_stMind->p_stDsgMem != NULL)
        {
            char         *ptrSrc = NULL;
            char         *ptrDst = p_stMind->p_stDsgMem->p_cDsgMemBuffer;
            unsigned char ucVarId;

            if (p_stMind->p_stDsgMem->p_cDsgMemBufferInit == NULL)
            {

                ptrSrc = AI_M_GetDsgVarModel(p_stMind)->p_cDsgMemDefaultInit;
            }
            else
            {

                ptrSrc = p_stMind->p_stDsgMem->p_cDsgMemBufferInit;
            }

            for (ucVarId = 0; ucVarId < AI_M_GetDsgVarModel(p_stMind)->ucNbDsgVar; ucVarId++)
            {
                unsigned long eDsgVarType = M_GetDsgVarType(p_stMind, ucVarId);
                enum tdeObjectTreeInit_ eFlags  = M_GetDsgVarInitType(p_stMind, ucVarId);

                if (eFlags != OTI_WhenGameStart)
                {

                    unsigned long ulMyVarOffset = M_GetDsgVarOffset(p_stMind, ucVarId);
                    unsigned long ulMyVarSize;

                    if (fn_GetDsgVarType(eDsgVarType) == E_vt_Array)
                    {
                        struct tdstArray_ *p_stArray = (struct tdstArray_ *)M_GetDsgVarAddrDefault(p_stMind, ucVarId);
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

void fn_vInsertOneDsgVarInSAI(void *p_vAddr, enum tdeDsgVarTypeId_ eDsgVarType, SAI_tdeFlags eFlags)
{
    switch (eDsgVarType)
    {
    case eDsgVarType_Comport:
    case eDsgVarType_Action:
    case eDsgVarType_GameMaterial:
    case eDsgVarType_VisualMaterial:
    case eDsgVarType_Perso:
    case eDsgVarType_WayPoint:
        SAI_fn_bInsertPointerInTable(p_vAddr, eFlags);
        break;
    case eDsgVarType_List:
    case eDsgVarType_IntegerArray:
    case eDsgVarType_FloatArray:
    case eDsgVarType_VectorArray:
    case eDsgVarType_PersoArray:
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

void __cdecl AI_fn_vInsertDsgVarInSAI(struct AI_tdstMind_ *p_stMind)
{
  if (p_stMind!=NULL)
  {

    if ( (AI_M_p_stGetDsgMem(p_stMind) != NULL) && (AI_M_p_stGetDsgVar(p_stMind)!=NULL) )
    {
	  unsigned char ucVarId;

      for (ucVarId=0;ucVarId<M_GetNbDsgVar(p_stMind);ucVarId++)
	  {
        SAI_tdeFlags eFlags=(SAI_tdeFlags)M_GetDsgVarSaveType(p_stMind,ucVarId);

		if (eFlags!=(SAI_tdeFlags) 0)
		{

          char *p_MyVarAddr=(char*) M_GetDsgVarAddr(p_stMind,ucVarId);
		  unsigned long eDsgVarType=M_GetDsgVarType(p_stMind,ucVarId);

		  if (fn_GetDsgVarType(eDsgVarType)==E_vt_Array)
		  {
			unsigned char ucIndex=0;
			struct tdstArray_ *p_stArray=(struct tdstArray_*) p_MyVarAddr;
			unsigned long eDsgVarTypeId=M_ARRAY_TYPE(p_stArray);

			for (ucIndex=0;ucIndex<M_ARRAY_SIZE(p_stArray);ucIndex++)
			{
				p_MyVarAddr=(char*) M_ARRAY_ELEMENT(p_stArray,ucIndex);
				fn_vInsertDsgvarOneDsgVarInSAI(p_MyVarAddr,eDsgVarTypeId,eFlags);
			}
		  }
		  else
		  {
			fn_vInsertDsgvarOneDsgVarInSAI(p_MyVarAddr,eDsgVarType,eFlags);
		  }
		}
	  }
	}
  }
}

void __cdecl fn_vReinitAIComport(struct AI_tdstMind_ *p_stMind)
{

    fn_vSetUltraOperatorPerso(NULL, NULL);

    if (p_stMind != NULL)
    {
        struct tdstIntelligence_ *p_stReflexOrIntelligence;

        if ((p_stReflexOrIntelligence = AI_M_p_stGetIntelligence(p_stMind)) != NULL)
        {
            fn_vReinitComport(p_stReflexOrIntelligence);
        }

        if ((p_stReflexOrIntelligence = AI_M_p_stGetReflex(p_stMind)) != NULL)
        {
            fn_vReinitComport(p_stReflexOrIntelligence);
        }
    }
}

void __cdecl fn_vReinitAI(struct AI_tdstMind_ *p_stMind)
{
    if (p_stMind != NULL)
    {
        fn_vReinitAIComport(p_stMind);
        ReinitDesignerVariables(p_stMind);
    }
}

void __cdecl fn_vReinitAIComportWithFlags(struct AI_tdstMind_ *p_stMind, enum tdeObjectTreeInit_ eObjIniType)
{
    eObjIniType = eObjIniType;
    fn_vReinitAIComport(p_stMind);
}

void __cdecl fn_vReinitAIWithFlags(struct AI_tdstMind_ *p_stMind, enum tdeObjectTreeInit_ eObjIniType)
{
    if (p_stMind != NULL)
    {

        fn_vReinitAIComportWithFlags(p_stMind, eObjIniType);

        fn_vReinitDesignerVariablesWithFlags(p_stMind, eObjIniType);
    }
}

char *__cdecl fn_p_cSimulateAllocDsgMemBuffer(char **p_ptr,
                                                 unsigned long ulSize)
{
    char *p_cDsgMemBuffer = NULL;
    p_cDsgMemBuffer = (char *)(*p_ptr);
    (*p_ptr) += ulSize * sizeof(char);

    memset(p_cDsgMemBuffer, 0, ulSize);
    return p_cDsgMemBuffer;
}

struct tdstDsgMem_ *__cdecl fn_p_stSimulateAllocDsgMem(
    char **p_ptr, struct tdstDsgVar_ **p_p_stDsgVar, unsigned long ulSize)
{
    struct tdstDsgMem_ *p_stDsgMem = NULL;
    p_stDsgMem = (struct tdstDsgMem_ *)(*p_ptr);
    memset(*p_ptr, 0, sizeof(struct tdstDsgMem_));
    (*p_ptr) += sizeof(struct tdstDsgMem_);

    p_stDsgMem->p_p_stDsgVar = p_p_stDsgVar;
    p_stDsgMem->p_cDsgMemBufferInit = NULL;

    p_stDsgMem->p_cDsgMemBuffer =
        fn_p_cSimulateAllocDsgMemBuffer(p_ptr, ulSize);
    return p_stDsgMem;
}

struct tdstActionTableEntry_ *__cdecl fn_p_stSimulateAllocActionTableEntry(
    char **p_ptr,
    unsigned char ucActionTableNbEntry)
{
    struct tdstActionTableEntry_ *p_stActionTableEntry = NULL;
    p_stActionTableEntry = (struct tdstActionTableEntry_ *)(*p_ptr);
    memset(*p_ptr, 0,
           ucActionTableNbEntry * sizeof(struct tdstActionTableEntry_));
    (*p_ptr) += (ucActionTableNbEntry * sizeof(struct tdstActionTableEntry_));
    return p_stActionTableEntry;
}

struct tdstActionTable_ *__cdecl fn_p_stSimulateAllocActionTable(
    char **p_ptr,
    unsigned char ucActionTableNbEntry)
{
    struct tdstActionTable_      *p_stActionTable = NULL;
    struct tdstActionTableEntry_ *p_stEntry       = NULL;
    unsigned char            ucNEntry;

    if (ucActionTableNbEntry != 0)
    {
        p_stActionTable = (struct tdstActionTable_ *)(*p_ptr);
        memset(*p_ptr, 0, sizeof(struct tdstActionTable_));
        (*p_ptr) += sizeof(struct tdstActionTable_);
    }
    else
    {
        return NULL;
    }

    p_stActionTable->ucNbEntries = ucActionTableNbEntry;
    p_stActionTable->p_stEntry =
        fn_p_stSimulateAllocActionTableEntry(p_ptr, ucActionTableNbEntry);

    p_stActionTable->ucNbEntriesUsed = 0;
    p_stActionTable->ucCurrentEntry  = 0;

    for (ucNEntry = 0, p_stEntry = p_stActionTable->p_stEntry;
         ucNEntry < ucActionTableNbEntry;
         ucNEntry++, p_stEntry++)
    {
        p_stEntry->bUseDefaultActionReturn = g_ucUseDefaultActionReturn;
        p_stEntry->ucNewActionReturn       = g_ucNewActionReturn;
    }

    return p_stActionTable;
}

struct tdstIntelligence_ *__cdecl fn_p_stSimulateAllocIntelligence(
    char **p_ptr, struct tdstScriptAI_ **p_p_stScriptAI,
    unsigned char ucActionTableNbEntry)
{
    struct tdstIntelligence_ *p_stIntelligence = NULL;

    if ((*p_p_stScriptAI)->ulNbComport != 0)
    {
        p_stIntelligence = (struct tdstIntelligence_ *)(*p_ptr);
        memset(*p_ptr, 0, sizeof(struct tdstIntelligence_));
        (*p_ptr) += sizeof(struct tdstIntelligence_);

        p_stIntelligence->p_p_stScriptAI = p_p_stScriptAI;

        p_stIntelligence->ulNoComportInit =
            (*p_p_stScriptAI)->ulNoComportInitDefault;

        p_stIntelligence->p_stActionTable =
            fn_p_stSimulateAllocActionTable(p_ptr, ucActionTableNbEntry);
    }

    return p_stIntelligence;
}

void __cdecl fn_vSimulateMindAllocationFromAnotherMind(struct AI_tdstMind_ *p_stMindSrc,
                                                       struct AI_tdstMind_ *p_stMindDst)
{
    if ((p_stMindSrc != NULL) && (p_stMindDst != NULL))
    {
        struct AI_tdstAIModel_      *p_stLoadedAIModel;
        struct AI_tdstMind_         *p_stLoadedMind = p_stMindDst;
        struct tdstScriptAI_    **p_p_stScriptAI = NULL;
        struct tdstIntelligence_ *p_stIntelligenceOrReflex = NULL;

        char *ptr = (char *)(p_stMindDst + 1);

        p_stLoadedAIModel = AI_M_p_stGetAIModel(p_stMindSrc);
        AI_M_SetAIModel(p_stLoadedMind, p_stLoadedAIModel);

        p_p_stScriptAI = &AI_M_p_stGetIntelligenceScriptAIModel(p_stLoadedAIModel);
        if (*p_p_stScriptAI != NULL)
        {
            p_stLoadedMind->p_stIntelligence = (struct tdstIntelligence_ *)
                fn_p_stSimulateAllocIntelligence(&ptr, p_p_stScriptAI,
                                                    (*p_p_stScriptAI)->ucActionTableNbEntry);
            p_stIntelligenceOrReflex = (struct tdstIntelligence_ *)p_stMindSrc->p_stIntelligence;
            if (p_stIntelligenceOrReflex != NULL)
            {
                p_stLoadedMind->p_stIntelligence->ulNoComportInit =
                    p_stIntelligenceOrReflex->ulNoComportInit;
            }
        }
        else
        {
            p_stLoadedMind->p_stIntelligence = NULL;
        }

        p_stIntelligenceOrReflex = (struct tdstIntelligence_ *)p_stMindSrc->p_stIntelligence;
        if (p_stIntelligenceOrReflex != NULL)
        {
            p_stLoadedMind->p_stIntelligence->ulNoComportInit =
                p_stIntelligenceOrReflex->ulNoComportInit;
        }

        p_p_stScriptAI = &AI_M_p_stGetReflexScriptAIModel(p_stLoadedAIModel);
        if (*p_p_stScriptAI != NULL)
        {
            p_stLoadedMind->p_stReflex = (struct tdstIntelligence_ *)
                fn_p_stSimulateAllocIntelligence(&ptr, p_p_stScriptAI,
                                                    (*p_p_stScriptAI)->ucActionTableNbEntry);

            p_stIntelligenceOrReflex = (struct tdstIntelligence_ *)p_stMindSrc->p_stReflex;
            if (p_stIntelligenceOrReflex != NULL)
            {
                p_stLoadedMind->p_stReflex->ulNoComportInit =
                    p_stIntelligenceOrReflex->ulNoComportInit;
            }
        }
        else
        {
            p_stLoadedMind->p_stReflex = NULL;
        }

        p_stLoadedMind->p_stDsgMem = NULL;
        if (AI_M_p_stGetDsgVar(p_stLoadedMind) != NULL)
        {
            if (AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize != 0)
            {
                p_stLoadedMind->p_stDsgMem =
                    fn_p_stSimulateAllocDsgMem(&ptr, &AI_M_p_stGetDsgVar(p_stLoadedMind),
                                                  AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize);
                *(p_stLoadedMind->p_stDsgMem->p_p_stDsgVar) = *(p_stMindSrc->p_stDsgMem->p_p_stDsgVar);

                if (p_stMindSrc->p_stDsgMem->p_cDsgMemBufferInit != NULL)
                {
                    p_stLoadedMind->p_stDsgMem->p_cDsgMemBufferInit =
                        fn_p_cSimulateAllocDsgMemBuffer(&ptr, AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize);

                    memcpy(p_stLoadedMind->p_stDsgMem->p_cDsgMemBufferInit,
                           p_stMindSrc->p_stDsgMem->p_cDsgMemBufferInit,
                           AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize);
                }
            }
        }

        p_stIntelligenceOrReflex = (struct tdstIntelligence_ *)p_stLoadedMind->p_stIntelligence;
        if (p_stIntelligenceOrReflex)
        {
            p_stIntelligenceOrReflex->p_stCurrentComport = (void *)p_stIntelligenceOrReflex->ulNoComportInit;
            p_stIntelligenceOrReflex->p_stPrevComport = p_stIntelligenceOrReflex->p_stCurrentComport;
        }
        p_stIntelligenceOrReflex = (struct tdstIntelligence_ *)p_stLoadedMind->p_stReflex;
        if (p_stIntelligenceOrReflex)
        {
            p_stIntelligenceOrReflex->p_stCurrentComport = (void *)p_stIntelligenceOrReflex->ulNoComportInit;
            p_stIntelligenceOrReflex->p_stPrevComport = p_stIntelligenceOrReflex->p_stCurrentComport;
        }
        if (p_stLoadedMind->p_stDsgMem != NULL)
        {

            if (p_stLoadedMind->p_stDsgMem->p_cDsgMemBufferInit == NULL)
            {

                memcpy(p_stLoadedMind->p_stDsgMem->p_cDsgMemBuffer,
                       AI_M_p_stGetDsgVar(p_stLoadedMind)->p_cDsgMemDefaultInit,
                       AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize);
            }
            else
            {

                memcpy(p_stLoadedMind->p_stDsgMem->p_cDsgMemBuffer,
                       p_stLoadedMind->p_stDsgMem->p_cDsgMemBufferInit,
                       AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize);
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
