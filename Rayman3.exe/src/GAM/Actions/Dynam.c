#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "LDR/Specif/u_memory.h"
#include "MEC.h"
#include "TMP.h"

struct DNM_stAdvancedDynamics
{
	struct DNM_stDynamicsBaseBlock m_tdstDynamicsBaseBlock;
	struct DNM_stDynamicsAdvancedBlock m_tdstDynamicsAdvancedBlock;
};
struct DNM_stBaseDynamics
{
	struct DNM_stDynamicsBaseBlock m_tdstDynamicsBaseBlock;
};
struct DNM_stComplexDynamics
{
	struct DNM_stDynamicsBaseBlock m_tdstDynamicsBaseBlock;
	struct DNM_stDynamicsAdvancedBlock m_tdstDynamicsAdvancedBlock;
	struct DNM_stDynamicsComplexBlock m_tdstDynamicsComplexBlock;
};

struct tdstDynam_* __cdecl fn_h_DynamRealAlloc(void);
void __cdecl fn_v_DynamicAlloc(struct tdstDynam_* h_Dynam, enum eDynamicSize_ eSize, ACP_tdxBool bCollision, ACP_tdxBool bAlways);
struct DNM_stDynamics* fn_p_stDynamGetDynamics(struct tdstDynam_* h_Dynam);

unsigned int fn_ulCollSetSizeOf(void)
{
    return(sizeof(struct tdstCollSet_));
}

void __cdecl fn_vDynamAlloc(struct tdstEngineObject_ *p_stObject)
{

    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_Dynam != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_Dynam = fn_h_DynamRealAlloc();

	fn_v_DynamicAlloc ( p_stObject->h_Dynam, eDynamicSizeBase, FALSE, (ACP_tdxBool)fn_ucIsAnAlwaysObject(p_stObject)  );
}

struct tdstDynam_* __cdecl fn_h_DynamRealAlloc(void)
{
	struct tdstDynam_* h_Dynam;

	h_Dynam = (struct tdstDynam_*)M_p_GameMallocInHLM(fn_ulDynamSizeOf());
	fn_vDynamSetParsingDatas(h_Dynam,(struct DNM_stParsingDatas *)M_p_GameMallocInHLM(sizeof(struct DNM_stParsingDatas)));
	return(h_Dynam);
}

void __cdecl fn_v_DynamicAlloc(struct tdstDynam_* h_Dynam, enum eDynamicSize_ eSize,
                               ACP_tdxBool bCollision, ACP_tdxBool bAlways)
{
    struct DNM_stDynamics *p_stDynamic = NULL;


    if (bAlways)
    {
        switch (eSize)
        {
        case eDynamicSizeBase :
            p_stDynamic = (struct DNM_stDynamics *)TMP_M_p_Malloc(sizeof(struct DNM_stBaseDynamics));
            DNM_M_vDynamicsSetBaseSize (p_stDynamic);
            break;
        case eDynamicSizeAdvanced :
            p_stDynamic = (struct DNM_stDynamics *)TMP_M_p_Malloc(sizeof(struct DNM_stAdvancedDynamics));
            DNM_M_vDynamicsSetAdvancedSize (p_stDynamic);
            break;
        case eDynamicSizeComplex :
            p_stDynamic = (struct DNM_stDynamics *)TMP_M_p_Malloc(sizeof(struct DNM_stComplexDynamics));
            DNM_M_vDynamicsSetComplexSize (p_stDynamic);
            break;
        }
    }
    else
    {
        switch (eSize)
        {
        case eDynamicSizeBase :
            p_stDynamic = (struct DNM_stDynamics *)M_p_GameMallocInHLM(sizeof(struct DNM_stBaseDynamics));
            DNM_M_vDynamicsSetBaseSize (p_stDynamic);
            break;
        case eDynamicSizeAdvanced :
            p_stDynamic = (struct DNM_stDynamics *)M_p_GameMallocInHLM(sizeof(struct DNM_stAdvancedDynamics));
            DNM_M_vDynamicsSetAdvancedSize (p_stDynamic);
            break;
        case eDynamicSizeComplex :
            p_stDynamic = (struct DNM_stDynamics *)M_p_GameMallocInHLM(sizeof(struct DNM_stComplexDynamics));
            DNM_M_vDynamicsSetComplexSize (p_stDynamic);
            break;
        }
    }

    fn_vDynamSetDynamics ( h_Dynam, p_stDynamic );
    DNM_M_vDynamicsSetAlways ( p_stDynamic, bAlways );

    if (bCollision)
    {
        if (bAlways)
            DNM_M_DynamicsSetReport ( p_stDynamic, (struct DNM_stReport*)TMP_M_p_Malloc(sizeof(struct DNM_stReport)) );
        else
            DNM_M_DynamicsSetReport ( p_stDynamic, (struct DNM_stReport*)M_p_GameMallocInHLM(sizeof(struct DNM_stReport)) );
    }
    else
        DNM_M_DynamicsSetReport ( p_stDynamic, NULL );

    DNM_M_vDynamicsSetCollisionReport ( p_stDynamic, bCollision );
}

void fn_v_DynamicFree(struct tdstDynam_* h_Dynam)
{
    struct DNM_stDynamics* p_stDynamic;

    if ((p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
        return;

    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x40000) ? 1 : 0)
    {
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x4000) ? 1 : 0)
            HMU_fn_vFree((void**)&p_stDynamic->m_tdstDynamicsBaseBlock.m_pstReport, 1);
        HMU_fn_vFree((void**)&p_stDynamic, 1);
    }

    fn_vDynamSetDynamics(h_Dynam, NULL);
    p_stDynamic = NULL;
}

void fn_vDynamFree(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_Dynam) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
    fn_v_DynamicFree(p_stObject->h_Dynam);
}

void fn_vDynamInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    fn_vPushAllocModeAccordingToEngineObject(p_stObject);

    switch (eObjectInit)
    {
    case OTI_WhenGameStart:
    case OTI_MapLoaded:
    case OTI_ReinitTheMap:
    case OTI_LoadSavedGame:
    case OTI_PlayerDead:
        if (!g_cInitializingTransitionSPO)
        {
            DNM_fn_vInitBaseMechanic(p_stObject->h_Dynam->p_stDynamics);
            memset(p_stObject->h_Dynam->p_stParsingDatas, 0, sizeof(struct DNM_stParsingDatas));
        }
        break;
    case OTI_AlwaysCreated:
        break;
    }

    GAM_fn_vPopAllocMode();
}

void fn_vDynamDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_Dynam) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }

    switch (eObjectInit)
    {
    case OTI_ReinitTheMap:
        break;
    case OTI_MapLoaded:
    {
        struct DNM_stDynamics* p_stDynamic = p_stObject->h_Dynam->p_stDynamics;

        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x40000) ? 1 : 0)
        {
            fn_v_DynamicFree(p_stObject->h_Dynam);
        }
        break;
    }
    case OTI_AlwaysCreated:
        break;
    case OTI_PlayerDead:
        break;
    }
}

struct DNM_stDynamics* fn_p_stDynamGetDynamics(struct tdstDynam_* h_Dynam)
{
    return h_Dynam->p_stDynamics;
}

struct DNM_stParsingDatas* fn_p_stDynamGetParsingDatas(struct tdstDynam_* h_Dynam)
{
    return h_Dynam->p_stParsingDatas;
}

void __cdecl fn_vDynamCopyClone(struct tdstEngineObject_ *_p_stObjectDest,
                                    struct tdstEngineObject_ *_p_stObjectSrc)
{
    struct tdstDynam_ *hDest, *hSrc;
    struct DNM_stDynamics *p_stSrcDynamic, *p_stDestDynamic;
    enum eDynamicSize_ eSize;
    unsigned char bAlloc = 1;
    unsigned char bAlways;

    hDest = _p_stObjectDest->h_Dynam;
    hSrc  = _p_stObjectSrc->h_Dynam;
    p_stSrcDynamic  = hSrc ->p_stDynamics;
    p_stDestDynamic = hDest->p_stDynamics;
    if (!p_stSrcDynamic) return;

	bAlways = (ACP_tdxBool) fn_ucIsAnAlwaysObject (_p_stObjectDest);


    if (DNM_M_bDynamicsIsComplexSize(p_stSrcDynamic))
        eSize = eDynamicSizeComplex;
    else if (DNM_M_bDynamicsIsAdvancedSize(p_stSrcDynamic))
        eSize = eDynamicSizeAdvanced;
    else
        eSize = eDynamicSizeBase;

    if (p_stDestDynamic) {

        switch (eSize) {
        case eDynamicSizeComplex:
            bAlloc = (unsigned char)!DNM_M_bDynamicsIsComplexSize(p_stDestDynamic);
            break;
        case eDynamicSizeAdvanced:
            bAlloc = (unsigned char)!DNM_M_bDynamicsIsAdvancedSize(p_stDestDynamic);
            break;
        case eDynamicSizeBase:
            bAlloc = (unsigned char)!DNM_M_bDynamicsIsBaseSize(p_stDestDynamic);
            break;
        }


        if (DNM_M_bDynamicsIsCollisionReport(p_stSrcDynamic) !=
            DNM_M_bDynamicsIsCollisionReport(p_stDestDynamic))
            bAlloc = 1;

		if (bAlloc) fn_v_DynamicFree (hDest);
    }

    if (bAlloc)
        fn_v_DynamicAlloc(hDest, (int)eSize,
            (unsigned char)DNM_M_bDynamicsIsCollisionReport(p_stSrcDynamic),
            bAlways);


    DNM_fn_vDynamicsCopyClone(hDest->p_stDynamics, hSrc->p_stDynamics);
    memcpy(hDest->p_stParsingDatas, hSrc->p_stParsingDatas,
           sizeof(struct DNM_stParsingDatas));
    hDest->eUsedMechanics = hSrc->eUsedMechanics;



    DNM_M_vDynamicsSetAlways(hDest->p_stDynamics, bAlways);
}

void fn_vDynamSetUsedMechanics(struct tdstDynam_* h_Dynam, int eUsedMechanics)
{
    h_Dynam->eUsedMechanics = eUsedMechanics;
}

struct DNM_stDynamics* fn_p_stDynamGetDynamicsSO(struct HIE_tdstSuperObject_* hSupObj)
{
    struct DNM_stDynamics* p_stDynamics = NULL;

    if (hSupObj->hLinkedObject.p_stCharacter != NULL)
    {
        if (hSupObj->hLinkedObject.p_stCharacter->h_Dynam != NULL)
            p_stDynamics = fn_p_stDynamGetDynamics(hSupObj->hLinkedObject.p_stCharacter->h_Dynam);
    }
    return p_stDynamics;
}
