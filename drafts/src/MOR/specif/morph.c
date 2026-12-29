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
#include "GLI/Specif/PC_DrawBuf.h"
#include "GLI.h"

__inline unsigned int MOR_fn_bIsMorphOver(struct MOR_stMorphStruct_* mp, float* axRate);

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

#define MOR_M_CopyElement(_type) \
        pNew->d_stListOfElements[i] = HMU_fn_p_vMalloc(sizeof(_type), 1); \
        if (pNew->d_stListOfElements[i] == NULL) \
            return NULL; \
        pNew->d_xListOfElementsTypes[i] = _pGeometricObjectToCopy->d_xListOfElementsTypes[i]; \
        *(_type *)pNew->d_stListOfElements[i] = *(_type *)_pGeometricObjectToCopy->d_stListOfElements[i]

unsigned char __cdecl MOR_fn_bRemoveMorphedObjectFromHierarchy( struct HIE_tdstSuperObject_ *hSuperObject, struct PO_tdstPhysicalObject_ *p_stPhysicalObjectToRemove, struct PO_tdstPhysicalObject_ *p_stPhysicalObjectToPut);
ACP_tdxHandleOfObject MOR_fn_xCopyGeometricObjectForMorph(struct GEO_tdstGeometricObject_ *_pGeometricObjectToCopy);

__inline unsigned int MOR_fn_bIsMorphOver(struct MOR_stMorphStruct_* mp, float* axRate)
{
    return mp->axCurrent[0] * axRate[0] > mp->axEnd[0] * axRate[0];
}

ACP_tdxIndex __cdecl MOR_fn_xPrepareMorph(struct HIE_tdstSuperObject_ *_hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, ACP_tdxIndex *_axEndIndexInObjectTable, unsigned char _ucNbTarget, int _iNbMillisecond, float *_axStart, float *_axEnd, unsigned char _ucMorphType, ACP_tdxIndex _xChannelIndex)
{
    ACP_tdxIndex xMorphListIndex;
    ACP_tdxIndex xFreePosition = -1;
    struct MOR_stMorphStruct_ *mp;
    struct PO_tdstPhysicalObject_ *pStartPhysicalObject;
    struct PO_tdstPhysicalObject_ *pEndPhysicalObject;
    struct PO_tdstPhysicalObject_ *pNewPhysicalObject;
    short j;
    unsigned char uc;

    _xStartIndexInObjectTable--;
    for (uc = 0; uc < _ucNbTarget; uc++)
        _axEndIndexInObjectTable[uc]--;

    xMorphListIndex = fn_hMorphListIndex(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex);
    if (xMorphListIndex != -1 && g_MorphTasksList[xMorphListIndex].bInUse == TRUE)
        return -1;

    for (j = 0; j < 50; j++)
    {
        if (g_MorphTasksList[j].bInUse == FALSE)
        {
            xFreePosition = j;
            break;
        }
    }
    if (xFreePosition == -1)
        return -1;

    pStartPhysicalObject = _hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xStartIndexInObjectTable].h_Target;
    for (uc = 0; uc < _ucNbTarget; uc++)
    {
        pEndPhysicalObject = _hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_axEndIndexInObjectTable[uc]].h_Target;
        if (GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet) != GLI_lGetVisualSetNumbertOfLOD(pEndPhysicalObject->_hVisualSet))
            return -1;
        for (j = 0; j < GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet); j++)
        {
            if (GLI_hGetVisualSetGeometricForADistance(pStartPhysicalObject->_hVisualSet, (float)j)->xNbPoints !=
                GLI_hGetVisualSetGeometricForADistance(pEndPhysicalObject->_hVisualSet, (float)j)->xNbPoints)
                return -1;
        }
    }

    mp = g_MorphTasksList + xFreePosition;
    mp->bInUse = TRUE;
    mp->xChannelIndex = _xChannelIndex;
    mp->hActorSuperObject = _hActorSuperObject;
    mp->xStartIndexInObjectTable = _xStartIndexInObjectTable;
    mp->iNbMillisecond = _iNbMillisecond;
    mp->ucNbTarget = _ucNbTarget;
    for (uc = 0; uc < mp->ucNbTarget; uc++)
    {
        mp->axEndIndexInObjectTable[uc] = _axEndIndexInObjectTable[uc];
        mp->axStart[uc] = _axStart[uc];
        mp->axEnd[uc] = _axEnd[uc];
        mp->axCurrent[uc] = _axStart[uc];
    }
    mp->ucMorphType = _ucMorphType;
    mp->pOriginalPhysicalObject = pStartPhysicalObject;
    fn_vPushAllocModeAccordingToObject(_hActorSuperObject);
    pNewPhysicalObject = (struct PO_tdstPhysicalObject_ *)HMU_fn_p_vMalloc(sizeof(struct PO_tdstPhysicalObject_), 1);
    mp->pMorphedPhysicalObject = pNewPhysicalObject;
    pNewPhysicalObject->_hVisualSet = GLI_p_stCreateTMPVisualSet(GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet));
    pNewPhysicalObject->_hVisualSet->xLastDistance = pStartPhysicalObject->_hVisualSet->xLastDistance;
    pNewPhysicalObject->_hVisualSet->xNbLodDefinitions = (ACP_tdxIndex)GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet);
    GAM_fn_vPopAllocMode();
    pNewPhysicalObject->_hCollideSet = pStartPhysicalObject->_hCollideSet;
    pEndPhysicalObject = _hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_axEndIndexInObjectTable[0]].h_Target;
    if (pEndPhysicalObject->_hCollideBoundingVolume != NULL && pStartPhysicalObject->_hCollideBoundingVolume != NULL)
    {
        if (pEndPhysicalObject->_hCollideBoundingVolume->xRadius < pStartPhysicalObject->_hCollideBoundingVolume->xRadius)
            pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;
        else
            pNewPhysicalObject->_hCollideBoundingVolume = pEndPhysicalObject->_hCollideBoundingVolume;
    }
    else if (pStartPhysicalObject->_hCollideBoundingVolume != NULL)
        pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;
    else if (pEndPhysicalObject->_hCollideBoundingVolume != NULL)
        pNewPhysicalObject->_hCollideBoundingVolume = pEndPhysicalObject->_hCollideBoundingVolume;

    if (pEndPhysicalObject->_hVisualBoundingVolume->xRadius < pStartPhysicalObject->_hVisualBoundingVolume->xRadius)
        pNewPhysicalObject->_hVisualBoundingVolume = pStartPhysicalObject->_hVisualBoundingVolume;
    else
        pNewPhysicalObject->_hVisualBoundingVolume = pEndPhysicalObject->_hVisualBoundingVolume;

    fn_vPushAllocModeAccordingToObject(_hActorSuperObject);
    for (j = 0; j < GLI_lGetVisualSetNumbertOfLOD(pNewPhysicalObject->_hVisualSet); j++)
    {
        pNewPhysicalObject->_hVisualSet->d_xThresholdsTable[j] = mp->pOriginalPhysicalObject->_hVisualSet->d_xThresholdsTable[j];
        pNewPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j].p_stGeometricObject = MOR_fn_xCopyGeometricObjectForMorph(mp->pOriginalPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j].p_stGeometricObject);
    }
    fn_vPutMorphElementInChannel(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex, xFreePosition);
    GAM_fn_vPopAllocMode();

    return xFreePosition;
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

short MOR_fn_xMorphing(struct HIE_tdstSuperObject_ *_hActorSuperObject, short _xStartIndexInObjectTable, short *_xEndIndexInObjectTable, unsigned char _ucNbTargets, float *_xRatio, short _xChannelIndex, unsigned char _ucMorphType)
{
    short xMorphListIndex;
    short j;
    unsigned char uc;
    ACP_tdxBool bCreateObject;
    ACP_tdxBool bNewMorph;
    struct MOR_stMorphStruct_ *mp;
    struct PO_tdstPhysicalObject_ *pStartPhysicalObject;
    struct PO_tdstPhysicalObject_ *pEndPhysicalObject;
    struct PO_tdstPhysicalObject_ *pNewPhysicalObject;

    pStartPhysicalObject = _hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xStartIndexInObjectTable].h_Target;
    for (uc = 0; uc < _ucNbTargets; uc++)
    {
        pEndPhysicalObject = _hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xEndIndexInObjectTable[uc]].h_Target;
        if (GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet) != GLI_lGetVisualSetNumbertOfLOD(pEndPhysicalObject->_hVisualSet))
            return -1;
        for (j = 0; j < GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet); j++)
        {
            if (pStartPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j].p_stGeometricObject->xNbPoints != pEndPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j].p_stGeometricObject->xNbPoints)
                return -1;
        }
    }
    xMorphListIndex = fn_hMorphListIndex(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex);

    if (xMorphListIndex == -1 || g_MorphTasksList[xMorphListIndex].bInUse == FALSE)
    {
        xMorphListIndex = -1;
        bNewMorph = TRUE;
        for (j = 0; j < 50; j++)
        {
            if (g_MorphTasksList[j].bInUse == FALSE && g_MorphTasksList[j].pOriginalPhysicalObject == pStartPhysicalObject)
            {
                xMorphListIndex = j;
                bCreateObject = FALSE;
                break;
            }
        }
        if (xMorphListIndex == -1)
        {
            for (j = 0; j < 50; j++)
            {
                if (g_MorphTasksList[j].bInUse == FALSE)
                {
                    xMorphListIndex = j;
                    bCreateObject = TRUE;
                    if (g_MorphTasksList[j].pMorphedPhysicalObject != NULL)
                        MOR_fn_vDeletePhysicalObject(g_MorphTasksList[j].pMorphedPhysicalObject);
                    memset(&g_MorphTasksList[j], 0, sizeof(struct MOR_stMorphStruct_));
                    break;
                }
            }
        }
        if (xMorphListIndex == -1)
            return -1;
    }
    else
    {
        bNewMorph = FALSE;
        bCreateObject = FALSE;
    }

    mp = &g_MorphTasksList[xMorphListIndex];
    mp->bInUse = TRUE;
    mp->xChannelIndex = _xChannelIndex;
    mp->hActorSuperObject = _hActorSuperObject;
    mp->xStartIndexInObjectTable = _xStartIndexInObjectTable;
    mp->iNbMillisecond = g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
    mp->ucNbTarget = _ucNbTargets;
    for (uc = 0; uc < _ucNbTargets; uc++)
    {
        mp->axEndIndexInObjectTable[uc] = _xEndIndexInObjectTable[uc];
        if (_xRatio[uc] <= 1.0f)
        {
            mp->axCurrent[uc] = mp->axStart[uc] = mp->axEnd[uc] = _xRatio[uc];
        }
        else
        {
            mp->axCurrent[uc] = mp->axStart[uc] = mp->axEnd[uc] = 1.0f;
        }
    }
    mp->ucMorphType = _ucMorphType;
    mp->pOriginalPhysicalObject = pStartPhysicalObject;

    if (bCreateObject)
    {
        fn_vPushAllocModeAccordingToObject(_hActorSuperObject);
        pNewPhysicalObject = (struct PO_tdstPhysicalObject_ *)HMU_fn_p_vMalloc(sizeof(struct PO_tdstPhysicalObject_), 1);
        mp->pMorphedPhysicalObject = pNewPhysicalObject;
        pNewPhysicalObject->_hVisualSet = GLI_p_stCreateTMPVisualSet(GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet));
        pNewPhysicalObject->_hVisualSet->xLastDistance = pStartPhysicalObject->_hVisualSet->xLastDistance;
        pNewPhysicalObject->_hVisualSet->xNbLodDefinitions = GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet);
        GAM_fn_vPopAllocMode();
        pNewPhysicalObject->_hCollideSet = pStartPhysicalObject->_hCollideSet;
        for (uc = 0; uc < _ucNbTargets; uc++)
        {
            pEndPhysicalObject = _hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xEndIndexInObjectTable[uc]].h_Target;
            if (pEndPhysicalObject->_hCollideBoundingVolume != NULL && pStartPhysicalObject->_hCollideBoundingVolume != NULL)
            {
                if (pEndPhysicalObject->_hCollideBoundingVolume->xRadius < pStartPhysicalObject->_hCollideBoundingVolume->xRadius)
                    pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;
                else
                    pNewPhysicalObject->_hCollideBoundingVolume = pEndPhysicalObject->_hCollideBoundingVolume;
            }
            else
                pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;

            if (pEndPhysicalObject->_hVisualBoundingVolume != NULL && pStartPhysicalObject->_hVisualBoundingVolume != NULL)
            {
                if (pEndPhysicalObject->_hVisualBoundingVolume->xRadius < pStartPhysicalObject->_hVisualBoundingVolume->xRadius)
                    pNewPhysicalObject->_hVisualBoundingVolume = pStartPhysicalObject->_hVisualBoundingVolume;
                else
                    pNewPhysicalObject->_hVisualBoundingVolume = pEndPhysicalObject->_hVisualBoundingVolume;
            }
            else
                pNewPhysicalObject->_hVisualBoundingVolume = pStartPhysicalObject->_hVisualBoundingVolume;
        }

        fn_vPushAllocModeAccordingToObject(_hActorSuperObject);
        for (j = 0; j < GLI_lGetVisualSetNumbertOfLOD(pNewPhysicalObject->_hVisualSet); j++)
        {
            pNewPhysicalObject->_hVisualSet->d_xThresholdsTable[j] = mp->pOriginalPhysicalObject->_hVisualSet->d_xThresholdsTable[j];
            pNewPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j].p_stGeometricObject = MOR_fn_xCopyGeometricObjectForMorph(mp->pOriginalPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j].p_stGeometricObject);
        }
        GAM_fn_vPopAllocMode();
    }

    if (bNewMorph)
    {
        fn_vPushAllocModeAccordingToObject(_hActorSuperObject);
        fn_vPutMorphElementInChannel(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex, xMorphListIndex);
        GAM_fn_vPopAllocMode();
    }
    return xMorphListIndex;
}

short MOR_fn_xMorphing2(struct HIE_tdstSuperObject_ *_hActorSuperObject, short _xStartIndexInObjectTable, short *_xEndIndexInObjectTable, unsigned char _ucNbTargets, float *_xRatio, short _xChannelIndex, unsigned char _ucMorphType)
{
    short xMorphListIndex;
    short j;
    unsigned char uc;
    ACP_tdxBool bCreateObject;
    ACP_tdxBool bNewMorph;
    struct MOR_stMorphStruct_ *mp;
    struct PO_tdstPhysicalObject_ *pStartPhysicalObject;
    struct PO_tdstPhysicalObject_ *pEndPhysicalObject;
    struct PO_tdstPhysicalObject_ *pNewPhysicalObject;

    pStartPhysicalObject = _hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xStartIndexInObjectTable].h_Target;
    xMorphListIndex = fn_hMorphListIndex(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex);

    if (xMorphListIndex == -1 || g_MorphTasksList[xMorphListIndex].bInUse == FALSE || g_MorphTasksList[xMorphListIndex].pOriginalPhysicalObject != pStartPhysicalObject)
    {
        xMorphListIndex = -1;
        bNewMorph = TRUE;
        for (j = 0; j < 50; j++)
        {
            if (g_MorphTasksList[j].bInUse == FALSE && g_MorphTasksList[j].pOriginalPhysicalObject == pStartPhysicalObject)
            {
                xMorphListIndex = j;
                bCreateObject = FALSE;
                break;
            }
        }
        if (xMorphListIndex == -1)
        {
            for (j = 0; j < 50; j++)
            {
                if (g_MorphTasksList[j].bInUse == FALSE)
                {
                    xMorphListIndex = j;
                    bCreateObject = TRUE;
                    if (g_MorphTasksList[j].pMorphedPhysicalObject != NULL)
                        MOR_fn_vDeletePhysicalObject(g_MorphTasksList[j].pMorphedPhysicalObject);
                    memset(&g_MorphTasksList[j], 0, sizeof(struct MOR_stMorphStruct_));
                    break;
                }
            }
        }
        if (xMorphListIndex == -1)
            return -1;
    }
    else
    {
        bNewMorph = FALSE;
        bCreateObject = FALSE;
    }

    mp = &g_MorphTasksList[xMorphListIndex];
    mp->bInUse = TRUE;
    mp->xChannelIndex = _xChannelIndex;
    mp->hActorSuperObject = _hActorSuperObject;
    mp->xStartIndexInObjectTable = _xStartIndexInObjectTable;
    mp->iNbMillisecond = g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
    mp->ucNbTarget = _ucNbTargets;
    for (uc = 0; uc < _ucNbTargets; uc++)
    {
        mp->axEndIndexInObjectTable[uc] = _xEndIndexInObjectTable[uc];
        if (_xRatio[uc] <= 1.0f)
        {
            mp->axCurrent[uc] = mp->axStart[uc] = mp->axEnd[uc] = _xRatio[uc];
        }
        else
        {
            mp->axCurrent[uc] = mp->axStart[uc] = mp->axEnd[uc] = 1.0f;
        }
    }
    mp->ucMorphType = _ucMorphType;
    mp->pOriginalPhysicalObject = pStartPhysicalObject;

    if (bCreateObject)
    {
        fn_vPushAllocModeAccordingToObject(_hActorSuperObject);
        pNewPhysicalObject = (struct PO_tdstPhysicalObject_ *)HMU_fn_p_vMalloc(sizeof(struct PO_tdstPhysicalObject_), 1);
        mp->pMorphedPhysicalObject = pNewPhysicalObject;
        pNewPhysicalObject->_hVisualSet = GLI_p_stCreateTMPVisualSet(GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet));
        pNewPhysicalObject->_hVisualSet->xLastDistance = pStartPhysicalObject->_hVisualSet->xLastDistance;
        pNewPhysicalObject->_hVisualSet->xNbLodDefinitions = GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet);
        GAM_fn_vPopAllocMode();
        pNewPhysicalObject->_hCollideSet = pStartPhysicalObject->_hCollideSet;
        for (uc = 0; uc < _ucNbTargets; uc++)
        {
            pEndPhysicalObject = _hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xEndIndexInObjectTable[uc]].h_Target;
            if (pEndPhysicalObject->_hCollideBoundingVolume != NULL && pStartPhysicalObject->_hCollideBoundingVolume != NULL)
            {
                if (pEndPhysicalObject->_hCollideBoundingVolume->xRadius < pStartPhysicalObject->_hCollideBoundingVolume->xRadius)
                    pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;
                else
                    pNewPhysicalObject->_hCollideBoundingVolume = pEndPhysicalObject->_hCollideBoundingVolume;
            }
            else
                pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;

            if (pEndPhysicalObject->_hVisualBoundingVolume != NULL && pStartPhysicalObject->_hVisualBoundingVolume != NULL)
            {
                if (pEndPhysicalObject->_hVisualBoundingVolume->xRadius < pStartPhysicalObject->_hVisualBoundingVolume->xRadius)
                    pNewPhysicalObject->_hVisualBoundingVolume = pStartPhysicalObject->_hVisualBoundingVolume;
                else
                    pNewPhysicalObject->_hVisualBoundingVolume = pEndPhysicalObject->_hVisualBoundingVolume;
            }
            else
                pNewPhysicalObject->_hVisualBoundingVolume = pStartPhysicalObject->_hVisualBoundingVolume;
        }

        fn_vPushAllocModeAccordingToObject(_hActorSuperObject);
        for (j = 0; j < GLI_lGetVisualSetNumbertOfLOD(pNewPhysicalObject->_hVisualSet); j++)
        {
            pNewPhysicalObject->_hVisualSet->d_xThresholdsTable[j] = mp->pOriginalPhysicalObject->_hVisualSet->d_xThresholdsTable[j];
            pNewPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j].p_stGeometricObject = MOR_fn_xCopyGeometricObjectForMorph(mp->pOriginalPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j].p_stGeometricObject);
        }
        GAM_fn_vPopAllocMode();
    }

    if (bNewMorph)
    {
        fn_vPushAllocModeAccordingToObject(_hActorSuperObject);
        fn_vPutMorphElementInChannel(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex, xMorphListIndex);
        GAM_fn_vPopAllocMode();
    }
    return xMorphListIndex;
}

#define MTH3D_M_vInterpolAddVector(VectDest, t, VectA, VectB) \
{ \
    (VectDest)->xX += ((VectB)->xX - (VectA)->xX) * (t); \
    (VectDest)->xY += ((VectB)->xY - (VectA)->xY) * (t); \
    (VectDest)->xZ += ((VectB)->xZ - (VectA)->xZ) * (t); \
}

void MOR_fn_vMorphTo(struct MOR_stMorphStruct_* mp)
{
    float xMorphRatio;
    short i;
    short j;
    short k;
    struct PO_tdstPhysicalObject_* phy1;
    struct PO_tdstPhysicalObject_* hMorphedPO;
    struct GEO_tdstGeometricObject_* geo1;
    struct GEO_tdstGeometricObject_* geo2;
    struct GEO_tdstGeometricObject_* geo3;
    struct MTH3D_tdstVector_ stTmp;

    hMorphedPO = mp->pMorphedPhysicalObject;
    phy1 = (struct PO_tdstPhysicalObject_*)mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[mp->xStartIndexInObjectTable].h_Target;

    if (mp->ucNbTarget == 1 && mp->axCurrent[0] == 1.0f)
    {
        for (i = 0; i < GLI_lGetVisualSetNumbertOfLOD(phy1->_hVisualSet); i++)
        {
            geo3 = hMorphedPO->_hVisualSet->d_p_stLodDefinitions[i].p_stGeometricObject;
            memcpy(geo3->d_stListOfPoints, ((struct PO_tdstPhysicalObject_*)mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[mp->axEndIndexInObjectTable[0]].h_Target)->_hVisualSet->d_p_stLodDefinitions[i].p_stGeometricObject->d_stListOfPoints, geo3->xNbPoints * sizeof(struct MTH3D_tdstVector_));
        }
        return;
    }
    for (i = 0; i < mp->ucNbTarget;)
    {
        if (mp->axCurrent[i] != 0.0f)
            break;
        if (++i == mp->ucNbTarget)
        {
            for (i = 0; i < GLI_lGetVisualSetNumbertOfLOD(phy1->_hVisualSet); i++)
            {
                geo3 = hMorphedPO->_hVisualSet->d_p_stLodDefinitions[i].p_stGeometricObject;
                memcpy(geo3->d_stListOfPoints, phy1->_hVisualSet->d_p_stLodDefinitions[i].p_stGeometricObject->d_stListOfPoints, geo3->xNbPoints * sizeof(struct MTH3D_tdstVector_));
            }
            return;
        }
    }
    for (i = 0; i < GLI_lGetVisualSetNumbertOfLOD(phy1->_hVisualSet); i++)
    {
        geo1 = phy1->_hVisualSet->d_p_stLodDefinitions[i].p_stGeometricObject;
        geo3 = hMorphedPO->_hVisualSet->d_p_stLodDefinitions[i].p_stGeometricObject;
        memcpy(geo3->d_stListOfPoints, geo1->d_stListOfPoints, geo3->xNbPoints * sizeof(struct MTH3D_tdstVector_));
        geo3->xBoudingSphereRadius = geo1->xBoudingSphereRadius;
        MTH3D_M_vCopyVector(&geo3->xBoudingSphereCenter, &geo1->xBoudingSphereCenter);
        for (k = 0; k < mp->ucNbTarget; k++)
        {
            geo2 = ((struct PO_tdstPhysicalObject_*)mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[mp->axEndIndexInObjectTable[k]].h_Target)->_hVisualSet->d_p_stLodDefinitions[i].p_stGeometricObject;
            xMorphRatio = mp->axCurrent[k];
            if (xMorphRatio != 0.0f)
            {
                geo3->xBoudingSphereRadius += xMorphRatio * (geo2->xBoudingSphereRadius - geo1->xBoudingSphereRadius);
                MTH3D_M_vSubVector(&stTmp, &geo2->xBoudingSphereCenter, &geo1->xBoudingSphereCenter);
                MTH3D_M_vMulScalarVector(&stTmp, xMorphRatio, &stTmp);
                MTH3D_M_vAddVector(&geo3->xBoudingSphereCenter, &geo3->xBoudingSphereCenter, &stTmp);
                for (j = 0; j < geo3->xNbPoints; j++)
                    MTH3D_M_vInterpolAddVector(&geo3->d_stListOfPoints[j], xMorphRatio, &geo1->d_stListOfPoints[j], &geo2->d_stListOfPoints[j]);
            }
        }
    }
}

void FUN_00503320(struct MOR_stMorphStruct_ *mp)
{
    long i;

    for (i = 0; i < GLI_lGetVisualSetNumbertOfLOD(mp->pMorphedPhysicalObject->_hVisualSet); i++)
        GLI_vApplyChangesToObjectVertices(mp->pMorphedPhysicalObject->_hVisualSet->d_p_stLodDefinitions[i].p_stGeometricObject, 0);
}

void MOR_fn_vMorphTo2(struct MOR_stMorphStruct_ *mp)
{
    MTH_tdxReal xMorphRatio;
    short i;
    short k;
    unsigned long j;
    struct PO_tdstPhysicalObject_ *phy1;
    struct PO_tdstPhysicalObject_ *hMorphedPO;
    struct GEO_tdstGeometricObject_ *geo1;
    struct GEO_tdstGeometricObject_ *geo3;
    struct MOR_stMorphObject_ *param0;

    hMorphedPO = mp->pMorphedPhysicalObject;
    phy1 = mp->pOriginalPhysicalObject;
    for (i = 0; i < GLI_lGetVisualSetNumbertOfLOD(phy1->_hVisualSet); i++)
    {
        geo1 = phy1->_hVisualSet->d_p_stLodDefinitions[i].p_stGeometricObject;
        geo3 = hMorphedPO->_hVisualSet->d_p_stLodDefinitions[i].p_stGeometricObject;
        memcpy(geo3->d_stListOfPoints, geo1->d_stListOfPoints, geo3->xNbPoints * sizeof(struct MTH3D_tdstVector_));
        geo3->xBoudingSphereRadius = geo1->xBoudingSphereRadius;
        MTH3D_M_vCopyVector(&geo3->xBoudingSphereCenter, &geo1->xBoudingSphereCenter);
        for (k = 0; k < mp->ucNbTarget; k++)
        {
            param0 = mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[mp->axEndIndexInObjectTable[k]].h_Target->_hVisualSet->d_p_stLodDefinitions[i].p_stMorphObject;
            xMorphRatio = mp->axCurrent[k];
            for (j = 0; j < param0->ulNbVectors; j++)
            {
                MTH3D_M_vMulAddVector(&geo3->d_stListOfPoints[param0->d_stMorphVector[j].xVertexIndex], xMorphRatio, &param0->d_stMorphVector[j].stDeformationVector, &geo3->d_stListOfPoints[param0->d_stMorphVector[j].xVertexIndex]);
            }
        }
    }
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

void GEO_fn_vMorphAddInMainLoop(void)
{
    float axTmp[10];
    float axRate[10];
    float xDeltaTime;
    short i;
    struct MOR_stMorphStruct_* mp;
    float* p_xRate;
    short j;

    for (i = 0; i < 50; i++)
    {
        mp = &g_MorphTasksList[i];
        if (!mp->bInUse)
            continue;
        if (mp->iNbMillisecond == 0)
            continue;
        if (mp->ucMorphType == 4)
            continue;
        p_xRate = axRate;
        for (j = 0; j < mp->ucNbTarget; j++)
        {
            p_xRate[j] = (mp->axEnd[j] - mp->axStart[j]) / (float)mp->iNbMillisecond;
            xDeltaTime = (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
            mp->axCurrent[j] += xDeltaTime * p_xRate[j];
        }
        switch (mp->ucMorphType)
        {
        case 1:
            if (MOR_fn_bIsMorphOver(mp, axRate))
            {
                fn_vPushAllocModeAccordingToObject(mp->hActorSuperObject);
                fn_vRemoveChannelFromMorphList(((struct tdstEngineObject_*)mp->hActorSuperObject->hLinkedObject.p_stCharacter)->h_3dData->hMorphChannelList, mp->xChannelIndex);
                GAM_fn_vPopAllocMode();
                MOR_fn_vDeletePhysicalObject(mp->pMorphedPhysicalObject);
                MOR_fn_vCleanMorph(mp);
            }
            else
            {
                MOR_fn_vMorphTo(mp);
                FUN_00503320(mp);
            }
            break;
        case 2:
            if (MOR_fn_bIsMorphOver(mp, axRate))
            {
                memcpy(mp->axCurrent, mp->axEnd, mp->ucNbTarget * sizeof(float));
                mp->iNbMillisecond = 0;
            }
            MOR_fn_vMorphTo(mp);
            FUN_00503320(mp);
            break;
        case 3:
            if (MOR_fn_bIsMorphOver(mp, axRate))
            {
                memcpy(axTmp, mp->axStart, mp->ucNbTarget * sizeof(float));
                memcpy(mp->axStart, mp->axEnd, mp->ucNbTarget * sizeof(float));
                memcpy(mp->axCurrent, mp->axEnd, mp->ucNbTarget * sizeof(float));
                memcpy(mp->axEnd, axTmp, mp->ucNbTarget * sizeof(float));
                mp->ucMorphType = 2;
            }
            MOR_fn_vMorphTo(mp);
            FUN_00503320(mp);
            break;
        }
    }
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

void MOR_fn_vRemoveMorph2(struct HIE_tdstSuperObject_* hSuperObject)
{
    short i;
    struct MOR_stMorphStruct_* mp;

    for (i = 0; i < 50; i++)
    {
        mp = &g_MorphTasksList[i];

        if (mp->bInUse && mp->hActorSuperObject == hSuperObject && mp->ucMorphType == 5)
        {
            mp->bInUse = 0;
            fn_vRemoveChannelFromMorphList(((struct tdstEngineObject_*)mp->hActorSuperObject->hLinkedObject.p_stCharacter)->h_3dData->hMorphChannelList, mp->xChannelIndex);

            MOR_fn_bRemoveMorphedObjectFromHierarchy(mp->hActorSuperObject, mp->pMorphedPhysicalObject, ((struct tdstEngineObject_*)mp->hActorSuperObject->hLinkedObject.p_stCharacter)->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[mp->xStartIndexInObjectTable].h_Target);
        }
    }
}

ACP_tdxHandleOfObject MOR_fn_xCopyGeometricObjectForMorph(struct GEO_tdstGeometricObject_ *_pGeometricObjectToCopy)
{
    struct GEO_tdstGeometricObject_ *pNew;
    short xNbPoints = _pGeometricObjectToCopy->xNbPoints;
    short xNbElements = _pGeometricObjectToCopy->xNbElements;
    short xNbEdges = _pGeometricObjectToCopy->xNbEdges;
    short i;

    if (xNbEdges == 0)
        GEO_vCreateTMPGeometricObject((ACP_tdxHandleOfObject *)&pNew, xNbPoints, xNbElements);
    else
        GEO_vCreateTMPGeometricObjectWithEdges((ACP_tdxHandleOfObject *)&pNew, xNbPoints, xNbElements, xNbEdges);
    if (pNew == NULL)
        return NULL;

    pNew->xBoudingSphereRadius = _pGeometricObjectToCopy->xBoudingSphereRadius;
    pNew->xBoudingSphereCenter = _pGeometricObjectToCopy->xBoudingSphereCenter;
    memcpy(pNew->d_stListOfPoints, _pGeometricObjectToCopy->d_stListOfPoints, xNbPoints * sizeof(struct MTH3D_tdstVector_));
    memcpy(pNew->d_stListOfPointsNormals, _pGeometricObjectToCopy->d_stListOfPointsNormals, xNbPoints * sizeof(struct MTH3D_tdstVector_));
    memcpy(pNew->d_xListOfElementsTypes, _pGeometricObjectToCopy->d_xListOfElementsTypes, xNbElements * sizeof(ACP_tdxIndex));
    pNew->d_stListOfEdgesDI = _pGeometricObjectToCopy->d_stListOfEdgesDI;
    pNew->xNbEdgesDI = _pGeometricObjectToCopy->xNbEdgesDI;
    if (xNbEdges != 0)
        memcpy(pNew->d_stListOfEdges, _pGeometricObjectToCopy->d_stListOfEdges, xNbEdges * sizeof(struct GEO_tdstEdge_));

    for (i = 0; i < xNbElements; i++)
    {
        switch (_pGeometricObjectToCopy->d_xListOfElementsTypes[i])
        {
        case GEO_C_xElementNULL:
            break;
        case GEO_C_xElementPoints:
            MOR_M_CopyElement(struct GEO_tdstElementPoints_);
            break;
        case GEO_C_xElementLines:
            MOR_M_CopyElement(struct GEO_tdstElementLines_);
            break;
        case GEO_C_xElementFaceMapDescriptors:
            MOR_M_CopyElement(struct GEO_tdstElementFaceMapDescriptors_);
            break;
        case GEO_C_xElementSprites:
            MOR_M_CopyElement(struct GEO_tdstElementSprite_);
            break;
        case GEO_C_xElementSpheres:
            MOR_M_CopyElement(struct GEO_tdstElementSpheres_);
            break;
        case GEO_C_xElementAlignedBoxes:
            MOR_M_CopyElement(struct GEO_tdstElementAlignedBoxes_);
            break;
        case GEO_C_xElementCones:
            MOR_M_CopyElement(struct GEO_tdstIndexedCone_);
            break;
        case GEO_C_xElementTMeshes:
            MOR_M_CopyElement(struct GEO_tdstElementTMeshes_);
            break;
        case GEO_C_xElementIndexedTriangles:
            MOR_M_CopyElement(struct GEO_tdstElementIndexedTriangles_);
            break;
        case 12:
            MOR_M_CopyElement(struct GEO_tdstElementTMeshes_);
            break;
        case 13:
            MOR_M_CopyElement(struct GEO_tdstIndexedCone_);
            break;
        default:
            pNew->d_stListOfElements[i] = NULL;
            break;
        }
        if (_pGeometricObjectToCopy->d_xListOfElementsTypes[i] == GEO_C_xElementIndexedTriangles)
        {
            ((struct GEO_tdstElementIndexedTriangles_ *)pNew->d_stListOfElements[i])->p_xSpecialValue = 0;
            ((struct GEO_tdstElementIndexedTriangles_ *)pNew->d_stListOfElements[i])->d_stListOfFacesEdges = ((struct GEO_tdstElementIndexedTriangles_ *)_pGeometricObjectToCopy->d_stListOfElements[i])->d_stListOfFacesEdges;
            ((struct GEO_tdstElementIndexedTriangles_ *)pNew->d_stListOfElements[i])->d_stListOfFacesAdjacent = ((struct GEO_tdstElementIndexedTriangles_ *)_pGeometricObjectToCopy->d_stListOfElements[i])->d_stListOfFacesAdjacent;
        }
    }
    FUN_00489280(pNew, _pGeometricObjectToCopy);

    return pNew;
}
