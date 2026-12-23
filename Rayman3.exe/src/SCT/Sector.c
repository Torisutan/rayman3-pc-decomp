#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "acp_base.h"
#include "HDL.h"
#include "MAT.h"
#include "MTH.h"
#include "GEO.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"
#include "SCT.h"

struct SCT_tdstCommonVertices_ {
    short xVertexIndex;
    struct GEO_tdstGeometricObject_* hPhysicalObject;
};

#define MTH3D_M_vMiddleVector(_d, _a, _b) { MTH3D_M_vAddVector((_d), (_a), (_b)); (_d)->xX /= 2.0f; (_d)->xY /= 2.0f; (_d)->xZ /= 2.0f; }

__inline float MTH3D_M_xNormVector(struct MTH3D_tdstVector_* _p_stV)
{
    float xX, xY, xZ, xResult;
    xX = _p_stV->xX; xY = _p_stV->xY; xZ = _p_stV->xZ;
    xResult = xX * xX + xY * xY + xZ * xZ; xResult = (float)sqrt((double)(xResult));
    return xResult;
}

__inline int SECT_M_bIsInBorderBox(struct MTH3D_tdstVector_* _p_stPosition, struct SECT_tdstSector_* _hSector)
{
    struct MTH3D_tdstVector_ stMin;
    struct MTH3D_tdstVector_ stMax;
    MTH3D_M_vCopyVector(&stMin, &_hSector->stMinMaxPoints[0]);
    MTH3D_M_vCopyVector(&stMax, &_hSector->stMinMaxPoints[1]);
    if (_p_stPosition->xX < stMin.xX || _p_stPosition->xX > stMax.xX)
        return 0;
    if (_p_stPosition->xY < stMin.xY || _p_stPosition->xY > stMax.xY)
        return 0;
    if (_p_stPosition->xZ < stMin.xZ || _p_stPosition->xZ > stMax.xZ)
        return 0;
    return 1;
}

void SECT_fn_vSetHandleOfLightsInDNMLightsList(struct SECT_tdstListOfDNMLights_* hDNMLightsElement, GLI_tdxHandleToLight hDNMLights)
{
    hDNMLightsElement->hDNMLights = hDNMLights;
}

void SECT_fn_vIsolateCharListNode(struct SECT_tdstListOfSOCharacters_* hNode)
{
    LST2_M_DynamicIsolate(hNode);
}

void SECT_fn_vSetCharacterPointerInCharacterList(struct SECT_tdstListOfSOCharacters_* hCharacterElement, struct HIE_tdstSuperObject_* hSectorSuperObject)
{
    hCharacterElement->hPointerOfCharacter = hSectorSuperObject;
}

void SECT_fn_vGetMaxPointInBorder(struct SECT_tdstSector_* _hSector, struct MTH3D_tdstVector_* _p_stMaxPoint)
{
    MTH3D_M_vCopyVector(_p_stMaxPoint, &_hSector->stMinMaxPoints[1]);
}

struct SECT_tdstListOfSOCharacters_* SECT_fn_hCreateElementLstCharacter(void)
{
    struct SECT_tdstListOfSOCharacters_* hCharacterElement;

    hCharacterElement = (struct SECT_tdstListOfSOCharacters_ *)HMU_fn_p_vMalloc(sizeof(struct SECT_tdstListOfSOCharacters_), 0);
    LST2_M_DynamicInitElement(hCharacterElement);
    return hCharacterElement;
}

void SECT_fn_vGetCenterOfBorder (struct SECT_tdstSector_* _hSector,
								 struct MTH3D_tdstVector_			 *_p_stCenter)
{
    MTH3D_M_vAddVector(_p_stCenter, &_hSector->stMinMaxPoints[0], &_hSector->stMinMaxPoints[1]);
    MTH3D_M_vDivScalarVector(_p_stCenter, _p_stCenter, MTH_C_2);
}

struct SECT_tdstListOfDNMLights_* SECT_fn_hCreateElementLstDNMLights(void)
{
    struct SECT_tdstListOfDNMLights_* hDNMLightsElement;

    hDNMLightsElement = (struct SECT_tdstListOfDNMLights_ *)HMU_fn_p_vMalloc(sizeof(struct SECT_tdstListOfDNMLights_), 0);
    LST2_M_DynamicInitElement(hDNMLightsElement);
    return hDNMLightsElement;
}

BOOL SECT_fn_bIsInBorderBox (struct MTH3D_tdstVector_ *_p_stPosition, struct SECT_tdstSector_* _hSector)
{
    struct MTH3D_tdstVector_ stMin, stMax;

    SECT_fn_vGetMinPointInBorder(_hSector, &stMin);
    SECT_fn_vGetMaxPointInBorder(_hSector, &stMax);

    if ((_p_stPosition->xX < stMin.xX) || (_p_stPosition->xX > stMax.xX))
        return FALSE;

    if ((_p_stPosition->xY < stMin.xY) || (_p_stPosition->xY > stMax.xY))
        return FALSE;

    if ((_p_stPosition->xZ < stMin.xZ) || (_p_stPosition->xZ > stMax.xZ))
        return FALSE;

    return TRUE;
}

void SECT_fn_vIsolateDNMLightsListNode(struct SECT_tdstListOfDNMLights_* hNode)
{
    LST2_M_DynamicIsolate(hNode);
}

void SECT_fn_vAddTailCharListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfSOCharacters_* hNode)
{
    LST2_M_DynamicAddTail(&hSector->hLinkedObject.p_stSector->stListOfCharacters, hNode);
}

void SECT_fn_vAddHeadCharListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfSOCharacters_* hNode)
{
    LST2_M_DynamicAddHead(&hSector->hLinkedObject.p_stSector->stListOfCharacters, hNode);
}

void SECT_fn_vAddTailDNMLightsListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfDNMLights_* hNode)
{
    LST2_M_DynamicAddTail(&hSector->hLinkedObject.p_stSector->stListOfDNMLights, hNode);
}

ACP_tdxBool SECT_fn_bIsThisSectorVirtual(struct HIE_tdstSuperObject_* _hSprObjSector)
{
    return ((struct SECT_tdstSector_ *)_hSprObjSector->hLinkedObject.p_stSector)->xVirtual;
}

char fn_cGetSectorCameraType(struct HIE_tdstSuperObject_* _hSprObjSector)
{
    return ((struct SECT_tdstSector_ *)_hSprObjSector->hLinkedObject.p_stSector)->cCameraType;
}

int SECT_fn_cSetWantedActivity(struct HIE_tdstSuperObject_* _hSectorObject, char _cWantedActivity)
{
    struct SECT_tdstSector_* hSector;

    hSector = _hSectorObject->hLinkedObject.p_stSector;
    if (_cWantedActivity == -1)
        return 0;
    if (hSector->cWantedActivity == _cWantedActivity)
        return 0;
    switch (hSector->cWantedActivity)
    {
    case -1:
        hSector->cWantedActivity = _cWantedActivity;
        break;
    case 0:
        if (_cWantedActivity == 1)
        {
            hSector->cWantedActivity = _cWantedActivity;
        }
        break;
    }
    if (_cWantedActivity == 1 && !hSector->ucInList)
    {
        SECT_fn_vAddSectorInList(_hSectorObject);
    }
    return 1;
}

int SECT_fn_bIsSectorNewlyActive(struct HIE_tdstSuperObject_* _hSectorObject)
{
    struct SECT_tdstSector_* param0 = _hSectorObject->hLinkedObject.p_stSector;
    return (param0->cWantedActivity == 1) && (param0->cCurrentActivity != param0->cWantedActivity);
}

int SECT_fn_bIsSectorNewlyInactive(struct HIE_tdstSuperObject_* _hSectorObject)
{
    struct SECT_tdstSector_* param0 = _hSectorObject->hLinkedObject.p_stSector;
    return (param0->cWantedActivity == 0) && (param0->cCurrentActivity != param0->cWantedActivity);
}

struct HIE_tdstSuperObject_* SECT_fn_hResolveSectorNextActivity(struct HIE_tdstSuperObject_* _hSectorObject)
{
    struct SECT_tdstSector_* hSector;
    struct HIE_tdstSuperObject_* hNextSector;

    hSector = _hSectorObject->hLinkedObject.p_stSector;
    if (!hSector->ucInList)
        return NULL;
    hNextSector = hSector->h_NextSectorInList;
    if (SECT_fn_bIsSectorNewlyActive(_hSectorObject))
        SECT_fn_vActivateSector(_hSectorObject);
    else if (SECT_fn_bIsSectorNewlyInactive(_hSectorObject))
    {
        SECT_fn_vDesactivateSector(_hSectorObject);
        SECT_fn_vRemoveSectorFromList(_hSectorObject);
    }
    hSector->cWantedActivity = -1;
    return hNextSector;
}

void SECT_fn_vInitActivationSector(struct HIE_tdstSuperObject_* hSectorRoot)
{
    struct HIE_tdstSuperObject_* hCurrentSector;
    struct SECT_tdstSector_* param0;

    hCurrentSector = hSectorRoot->hFirstElementDyn;
    if (hCurrentSector)
    {
        do
        {
            param0 = hCurrentSector->hLinkedObject.p_stSector;
            param0->cCurrentActivity = -1;
            param0->ucInList = 0;
            param0->h_PreviousSectorInList = 0;
            param0->h_NextSectorInList = 0;
            hCurrentSector = hCurrentSector->hNextBrotherDyn;
        } while (hCurrentSector);
    }
    SECT_fnvInitGlobalsForActivity();
}

float fn_xGetSectorZFar(struct HIE_tdstSuperObject_* _hSprObjSector)
{
    return ((struct SECT_tdstSector_ *)_hSprObjSector->hLinkedObject.p_stSector)->xZFar;
}

struct MTH3D_tdstVector_* SECT_fn_p_stGetMinPointInBorder(struct SECT_tdstSector_* _hSector)
{
    return &_hSector->stMinMaxPoints[0];
}

struct MTH3D_tdstVector_* SECT_fn_p_stGetMaxPointInBorder(struct SECT_tdstSector_* _hSector)
{
    return &_hSector->stMinMaxPoints[1];
}
