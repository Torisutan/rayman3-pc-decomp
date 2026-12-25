#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "acp_base.h"
#include "HDL.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "TMR.h"
#include "SPO.h"
#include "MEC.h"
#include "HMU.h"
#include "PLD.h"
#include "ago.h"
#include "LDR/Specif/u_memory.h"

#define HIE_fn_vSetSuperObjectObjectAndType(_hSprObj, _hObj, _lType) \
{\
  HIE_M_vSetSuperObjectMember(_hSprObj, ulTypeOfLinkedObject, _hObj ? _lType : HIE_C_ulSuperObject);\
	HIE_M_vSetSuperObjectMember(_hSprObj, hLinkedObject.p_Void, _hObj);\
}

struct MOR_stMorphStruct_ {
    unsigned char bInUse;
    struct HIE_tdstSuperObject_* hActorSuperObject;
    short xStartIndexInObjectTable;
    short axEndIndexInObjectTable[10];
    unsigned char ucMorphType;
    unsigned char ucbMarkedForTermination;
    int iNbMillisecond;
    short xChannelIndex;
    unsigned char ucNbTarget;
    float axStart[10];
    float axEnd[10];
    float axCurrent[10];
    struct PO_tdstPhysicalObject_* pOriginalPhysicalObject;
    struct PO_tdstPhysicalObject_* pMorphedPhysicalObject;
};

struct MOR_stMorphStruct_ g_MorphTasksList[50];

struct MOR_DEntry_ {
    struct PO_tdstPhysicalObject_* hBaseObject;
    unsigned char _unknown_00[52];
};

struct MOR_DEntry_ D_7D5384[50];

#define MOR_M_CopyElement(size) ((void**)hObject2->d_stListOfElements)[hElement] = HMU_fn_p_vMalloc(size, 1); if (((void**)hObject2->d_stListOfElements)[hElement] == NULL) return NULL; ((short*)hObject2->d_xListOfElementsTypes)[hElement] = ((short*)hObject1->d_xListOfElementsTypes)[hElement]; memcpy(((void**)hObject2->d_stListOfElements)[hElement], ((void**)hObject1->d_stListOfElements)[hElement], size); break;

unsigned char __cdecl MOR_fn_bRemoveMorphedObjectFromHierarchy( struct HIE_tdstSuperObject_ *hSuperObject, struct PO_tdstPhysicalObject_ *p_stPhysicalObjectToRemove, struct PO_tdstPhysicalObject_ *p_stPhysicalObjectToPut);

__inline unsigned char MOR_fn_bReplaceMorphedObjectInHierarchy(struct HIE_tdstSuperObject_* hSuperObject, struct PO_tdstPhysicalObject_* p_stPhysicalObjectToRemove, struct PO_tdstPhysicalObject_* p_stPhysicalObjectToPut)
{
    struct HIE_tdstSuperObject_* hChild;

    if (hSuperObject->hLinkedObject.p_stPhysicalObject == p_stPhysicalObjectToRemove) {
        hSuperObject->ulTypeOfLinkedObject = (p_stPhysicalObjectToPut != NULL) ? 8 : 1;
        hSuperObject->hLinkedObject.p_stPhysicalObject = p_stPhysicalObjectToPut;
        return 1;
    }
    for (hChild = hSuperObject->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn) {
        if (MOR_fn_bRemoveMorphedObjectFromHierarchy(hChild, p_stPhysicalObjectToRemove, p_stPhysicalObjectToPut)) {
            return 1;
        }
    }
    return 0;
}

__inline unsigned int MOR_fn_bIsMorphOver(struct MOR_stMorphStruct_* mp, float* axRate)
{
    return mp->axCurrent[0] * axRate[0] > mp->axEnd[0] * axRate[0];
}

short MOR_fn_xStopMorph(struct HIE_tdstSuperObject_* _hActorSuperObject, short _xChannelIndex)
{
    short xMorphListIndex;
    short j;
    struct MOR_stMorphStruct_* mp = NULL;

    xMorphListIndex = fn_hMorphListIndex(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex);
    if (xMorphListIndex == -1 || g_MorphTasksList[xMorphListIndex].bInUse == FALSE)
        return -1;
    for (j = 0; j < 50; j++)
    {
        mp = &g_MorphTasksList[j];

        if (mp->bInUse && mp->hActorSuperObject == _hActorSuperObject && mp->xChannelIndex == _xChannelIndex)
            break;
        else
            mp = NULL;
    }

    if (mp == NULL)
        return -1;

    MOR_fn_bRemoveMorphedObjectFromHierarchy(mp->hActorSuperObject,
        mp->pMorphedPhysicalObject,
        fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(mp->hActorSuperObject, 3dData))->d_stObjectsTable[mp->axEndIndexInObjectTable[0]].h_Target);
    mp->bInUse = FALSE;
    fn_vPushAllocModeAccordingToObject(_hActorSuperObject);
    fn_vRemoveChannelFromMorphList(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex);
    GAM_fn_vPopAllocMode();

    return 0;
}

void MOR_fn_vCleanMorph(struct MOR_stMorphStruct_* mp)
{
	if (mp->bInUse == FALSE)
	{
		return;
	}

	memset(mp, 0, sizeof(struct MOR_stMorphStruct_));

	mp->bInUse = FALSE;
}

void fn_vLastDeinitMorphTaskList(void)
{
    short i;
    struct MOR_stMorphStruct_* mp;

    for (i = 0; i < 50; i++)
    {
        mp = &g_MorphTasksList[i];
        if (fn_bDoTransition())
        {
            if (mp->bInUse && fn_bIsInFix(M_GetEngineObject(mp->hActorSuperObject)))
                continue;
            if (mp->pMorphedPhysicalObject)
                MOR_fn_vDeletePhysicalObject(mp->pMorphedPhysicalObject);
            memset(mp, 0, sizeof(struct MOR_stMorphStruct_));
        }
        else
        {
            if (mp->pMorphedPhysicalObject)
                MOR_fn_vDeletePhysicalObject(mp->pMorphedPhysicalObject);
            memset(mp, 0, sizeof(struct MOR_stMorphStruct_));
        }
    }
}

ACP_tdxBool MOR_fn_bIsChannelMorphed(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xChannelIndex)
{
    short i;
    struct MOR_stMorphStruct_* mp;
    int bEveryTargetIsFinishedMorphing;
    unsigned char j;

    for (i = 0; i < 50; i++) {
        mp = &g_MorphTasksList[i];
        if (!mp->bInUse) continue;
        if (mp->hActorSuperObject != _hActorSuperObject) continue;
        if (mp->xChannelIndex != _xChannelIndex) continue;
        bEveryTargetIsFinishedMorphing = 1;
        for (j = 0; j < mp->ucNbTarget && bEveryTargetIsFinishedMorphing; j++) {
            if ((mp->axEnd[j] - mp->axCurrent[j]) * (mp->axEnd[j] - mp->axStart[j]) > 0.0f) {
                bEveryTargetIsFinishedMorphing = 0;
            }
        }
        if (mp->ucMorphType == 3 || !bEveryTargetIsFinishedMorphing) {
            return 1;
        }
        return 0;
    }
    return 0;
}

unsigned char MOR_fn_bIsCharacterMorphed(struct HIE_tdstSuperObject_* _hActorSuperObject)
{
    short i;
    struct MOR_stMorphStruct_* mp;

    for (i = 0; i < 50; i++)
    {
        mp = &g_MorphTasksList[i];
        if (mp->bInUse && mp->hActorSuperObject == _hActorSuperObject)
            return 1;
    }
    return 0;
}

short MOR_fn_xGetMorphTaskIndex(struct HIE_tdstSuperObject_* _hActorSuperObject, short _xChannelIndex)
{
    short i;
    struct MOR_stMorphStruct_* mp;

    for (i = 0; i < 50; i++)
    {
        mp = &g_MorphTasksList[i];
        if (mp->bInUse && mp->hActorSuperObject == _hActorSuperObject && mp->xChannelIndex == _xChannelIndex)
            return i;
    }
    return -1;
}

void MOR_fn_vRemoveAllMorphedObjects(void)
{
    short i;
    struct MOR_stMorphStruct_* mp;

    for (i = 0; i < 50; i++)
    {
        mp = &g_MorphTasksList[i];
        if (mp->bInUse)
        {
            MOR_fn_bRemoveMorphedObjectFromHierarchy(mp->hActorSuperObject, mp->pMorphedPhysicalObject, mp->pOriginalPhysicalObject);
            fn_vPushAllocModeAccordingToObject(mp->hActorSuperObject);
            if (mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_StandardGame)
                fn_vRemoveChannelFromMorphList(mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, mp->xChannelIndex);
            GAM_fn_vPopAllocMode();
            MOR_fn_vDeletePhysicalObject(mp->pMorphedPhysicalObject);
            MOR_fn_vCleanMorph(mp);
        }
    }
}

unsigned char __cdecl MOR_fn_bRemoveMorphedObjectFromHierarchy(
    struct HIE_tdstSuperObject_ *hSuperObject, struct PO_tdstPhysicalObject_ *p_stPhysicalObjectToRemove,
    struct PO_tdstPhysicalObject_ *p_stPhysicalObjectToPut)
{
    struct HIE_tdstSuperObject_* hChildSuperObject;
    ACP_tdxIndex i;

    if (HIE_fn_hGetSuperObjectObject(hSuperObject) == p_stPhysicalObjectToRemove)
    {
        HIE_fn_vSetSuperObjectObjectAndType(hSuperObject, p_stPhysicalObjectToPut, HIE_C_ulPO);
        return TRUE;
    }

    HIE_M_ForEachChildOf(hSuperObject, hChildSuperObject, i)
    {
        if (MOR_fn_bRemoveMorphedObjectFromHierarchy(hChildSuperObject,
                p_stPhysicalObjectToRemove, p_stPhysicalObjectToPut))
            return TRUE;
    }

    return FALSE;
}

struct PO_tdstPhysicalObject_* MOR_fn_hGetMorphedObject(ACP_tdxIndex _xIndex)
{
    return g_MorphTasksList[(int)_xIndex].pMorphedPhysicalObject;
}

void MOR_fn_vDoMorph(ACP_tdxIndex _xIndex)
{
    struct MOR_stMorphStruct_* mp;

    mp = &g_MorphTasksList[_xIndex];
    if (mp->ucMorphType != 5)
        MOR_fn_vMorphTo(mp);
    else
        MOR_fn_vMorphTo2(mp);
}
