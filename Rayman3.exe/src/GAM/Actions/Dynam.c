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

unsigned int fn_ulCollSetSizeOf(void)
{
    return(sizeof(struct tdstCollSet_));
}
