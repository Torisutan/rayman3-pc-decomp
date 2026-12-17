#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "GEO.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"

struct SCT_tdstCommonVertices_ {
    short xVertexIndex;
    struct GEO_tdstGeometricObject_* hPhysicalObject;
};

#undef MTH3D_M_vAddVector
#define MTH3D_M_vAddVector(_d, _a, _b) { (_d)->xX = (_a)->xX + (_b)->xX; (_d)->xY = (_a)->xY + (_b)->xY; (_d)->xZ = (_a)->xZ + (_b)->xZ; }

#undef MTH3D_M_vMulScalarVector
#define MTH3D_M_vMulScalarVector(_d, _s, _a) { (_d)->xX = (_s) * (_a)->xX; (_d)->xY = (_s) * (_a)->xY; (_d)->xZ = (_s) * (_a)->xZ; }

#define MTH3D_M_vMiddleVector(_d, _a, _b) { (_d)->xX = (_a)->xX + (_b)->xX; (_d)->xY = (_a)->xY + (_b)->xY; (_d)->xZ = (_a)->xZ + (_b)->xZ; (_d)->xX /= 2.0f; (_d)->xY /= 2.0f; (_d)->xZ /= 2.0f; }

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
    ((int*)&stMin)[0] = ((int*)&_hSector->stMinMaxPoints[0])[0]; ((int*)&stMin)[1] = ((int*)&_hSector->stMinMaxPoints[0])[1]; ((int*)&stMin)[2] = ((int*)&_hSector->stMinMaxPoints[0])[2];
    ((int*)&stMax)[0] = ((int*)&_hSector->stMinMaxPoints[1])[0]; ((int*)&stMax)[1] = ((int*)&_hSector->stMinMaxPoints[1])[1]; ((int*)&stMax)[2] = ((int*)&_hSector->stMinMaxPoints[1])[2];
    if (_p_stPosition->xX < stMin.xX || _p_stPosition->xX > stMax.xX)
        return 0;
    if (_p_stPosition->xY < stMin.xY || _p_stPosition->xY > stMax.xY)
        return 0;
    if (_p_stPosition->xZ < stMin.xZ || _p_stPosition->xZ > stMax.xZ)
        return 0;
    return 1;
}

void SECT_fn_vGetMaxPointInBorder(struct SECT_tdstSector_* _hSector, struct MTH3D_tdstVector_* _p_stMaxPoint)
{
    ((unsigned int*)_p_stMaxPoint)[0] = ((unsigned int*)&_hSector->stMinMaxPoints[1])[0];
    ((unsigned int*)_p_stMaxPoint)[1] = ((unsigned int*)&_hSector->stMinMaxPoints[1])[1];
    ((unsigned int*)_p_stMaxPoint)[2] = ((unsigned int*)&_hSector->stMinMaxPoints[1])[2];
}

struct SECT_tdstListOfSOCharacters_* SECT_fn_hCreateElementLstCharacter(void)
{
    struct SECT_tdstListOfSOCharacters_* hCharacterElement;

    hCharacterElement = (struct SECT_tdstListOfSOCharacters_ *)HMU_fn_p_vMalloc(sizeof(struct SECT_tdstListOfSOCharacters_), 0);
    hCharacterElement->hNextBrotherDyn = NULL;
    hCharacterElement->hPrevBrotherDyn = NULL;
    hCharacterElement->hFatherDyn = NULL;
    return hCharacterElement;
}

void SECT_fn_vSetCharacterPointerInCharacterList(struct SECT_tdstListOfSOCharacters_* hCharacterElement, struct HIE_tdstSuperObject_* hSectorSuperObject)
{
    hCharacterElement->hPointerOfCharacter = hSectorSuperObject;
}

struct SECT_tdstListOfDNMLights_* SECT_fn_hCreateElementLstDNMLights(void)
{
    struct SECT_tdstListOfDNMLights_* hDNMLightsElement;

    hDNMLightsElement = (struct SECT_tdstListOfDNMLights_ *)HMU_fn_p_vMalloc(sizeof(struct SECT_tdstListOfDNMLights_), 0);
    hDNMLightsElement->hNextBrotherDyn = NULL;
    hDNMLightsElement->hPrevBrotherDyn = NULL;
    hDNMLightsElement->hFatherDyn = NULL;
    return hDNMLightsElement;
}

void SECT_fn_vSetHandleOfLightsInDNMLightsList(struct SECT_tdstListOfDNMLights_* hDNMLightsElement, struct GLI_tdstLight_* hDNMLights)
{
    hDNMLightsElement->hDNMLights = hDNMLights;
}

void SECT_fn_vIsolateCharListNode(struct SECT_tdstListOfSOCharacters_* hNode)
{
    if (hNode->hNextBrotherDyn) hNode->hNextBrotherDyn->hPrevBrotherDyn = hNode->hPrevBrotherDyn; if (hNode->hPrevBrotherDyn) hNode->hPrevBrotherDyn->hNextBrotherDyn = hNode->hNextBrotherDyn; if (hNode->hFatherDyn) { hNode->hFatherDyn->lNumberOfElementsDyn--; if (hNode->hFatherDyn->hFirstElementDyn == hNode) hNode->hFatherDyn->hFirstElementDyn = hNode->hNextBrotherDyn; if (hNode->hFatherDyn->hLastElementDyn == hNode) hNode->hFatherDyn->hLastElementDyn = hNode->hPrevBrotherDyn; } hNode->hNextBrotherDyn = NULL; hNode->hPrevBrotherDyn = NULL; hNode->hFatherDyn = NULL;
}

void SECT_fn_vAddTailCharListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfSOCharacters_* hNode)
{
    if (hNode->hNextBrotherDyn) hNode->hNextBrotherDyn->hPrevBrotherDyn = hNode->hPrevBrotherDyn; if (hNode->hPrevBrotherDyn) hNode->hPrevBrotherDyn->hNextBrotherDyn = hNode->hNextBrotherDyn; if (hNode->hFatherDyn) { hNode->hFatherDyn->lNumberOfElementsDyn--; if (hNode->hFatherDyn->hFirstElementDyn == hNode) hNode->hFatherDyn->hFirstElementDyn = hNode->hNextBrotherDyn; if (hNode->hFatherDyn->hLastElementDyn == hNode) hNode->hFatherDyn->hLastElementDyn = hNode->hPrevBrotherDyn; } hNode->hNextBrotherDyn = NULL; hNode->hPrevBrotherDyn = NULL; hNode->hFatherDyn = NULL; hNode->hNextBrotherDyn = NULL; hNode->hPrevBrotherDyn = hSector->hLinkedObject.p_stSector->stListOfCharacters.hLastElementDyn; hNode->hFatherDyn = &hSector->hLinkedObject.p_stSector->stListOfCharacters; if (hSector->hLinkedObject.p_stSector->stListOfCharacters.hFirstElementDyn == NULL) hSector->hLinkedObject.p_stSector->stListOfCharacters.hFirstElementDyn = hNode; else hSector->hLinkedObject.p_stSector->stListOfCharacters.hLastElementDyn->hNextBrotherDyn = hNode; hSector->hLinkedObject.p_stSector->stListOfCharacters.hLastElementDyn = hNode; hSector->hLinkedObject.p_stSector->stListOfCharacters.lNumberOfElementsDyn++;
}

void SECT_fn_vAddHeadCharListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfSOCharacters_* hNode)
{
    if (hNode->hNextBrotherDyn) hNode->hNextBrotherDyn->hPrevBrotherDyn = hNode->hPrevBrotherDyn; if (hNode->hPrevBrotherDyn) hNode->hPrevBrotherDyn->hNextBrotherDyn = hNode->hNextBrotherDyn; if (hNode->hFatherDyn) { hNode->hFatherDyn->lNumberOfElementsDyn--; if (hNode->hFatherDyn->hFirstElementDyn == hNode) hNode->hFatherDyn->hFirstElementDyn = hNode->hNextBrotherDyn; if (hNode->hFatherDyn->hLastElementDyn == hNode) hNode->hFatherDyn->hLastElementDyn = hNode->hPrevBrotherDyn; } hNode->hNextBrotherDyn = NULL; hNode->hPrevBrotherDyn = NULL; hNode->hFatherDyn = NULL; hNode->hPrevBrotherDyn = NULL; hNode->hNextBrotherDyn = hSector->hLinkedObject.p_stSector->stListOfCharacters.hFirstElementDyn; hNode->hFatherDyn = &hSector->hLinkedObject.p_stSector->stListOfCharacters; if (hSector->hLinkedObject.p_stSector->stListOfCharacters.hLastElementDyn == NULL) hSector->hLinkedObject.p_stSector->stListOfCharacters.hLastElementDyn = hNode; else hSector->hLinkedObject.p_stSector->stListOfCharacters.hFirstElementDyn->hPrevBrotherDyn = hNode; hSector->hLinkedObject.p_stSector->stListOfCharacters.hFirstElementDyn = hNode; hSector->hLinkedObject.p_stSector->stListOfCharacters.lNumberOfElementsDyn++;
}

void SECT_fn_vIsolateDNMLightsListNode(struct SECT_tdstListOfDNMLights_* hNode)
{
    if (hNode->hNextBrotherDyn) hNode->hNextBrotherDyn->hPrevBrotherDyn = hNode->hPrevBrotherDyn; if (hNode->hPrevBrotherDyn) hNode->hPrevBrotherDyn->hNextBrotherDyn = hNode->hNextBrotherDyn; if (hNode->hFatherDyn) { hNode->hFatherDyn->lNumberOfElementsDyn--; if (hNode->hFatherDyn->hFirstElementDyn == hNode) hNode->hFatherDyn->hFirstElementDyn = hNode->hNextBrotherDyn; if (hNode->hFatherDyn->hLastElementDyn == hNode) hNode->hFatherDyn->hLastElementDyn = hNode->hPrevBrotherDyn; } hNode->hNextBrotherDyn = NULL; hNode->hPrevBrotherDyn = NULL; hNode->hFatherDyn = NULL;
}

void SECT_fn_vAddTailDNMLightsListNode(struct HIE_tdstSuperObject_* hSector, struct SECT_tdstListOfDNMLights_* hNode)
{
    if (hNode->hNextBrotherDyn) hNode->hNextBrotherDyn->hPrevBrotherDyn = hNode->hPrevBrotherDyn; if (hNode->hPrevBrotherDyn) hNode->hPrevBrotherDyn->hNextBrotherDyn = hNode->hNextBrotherDyn; if (hNode->hFatherDyn) { hNode->hFatherDyn->lNumberOfElementsDyn--; if (hNode->hFatherDyn->hFirstElementDyn == hNode) hNode->hFatherDyn->hFirstElementDyn = hNode->hNextBrotherDyn; if (hNode->hFatherDyn->hLastElementDyn == hNode) hNode->hFatherDyn->hLastElementDyn = hNode->hPrevBrotherDyn; } hNode->hNextBrotherDyn = NULL; hNode->hPrevBrotherDyn = NULL; hNode->hFatherDyn = NULL; hNode->hNextBrotherDyn = NULL; hNode->hPrevBrotherDyn = hSector->hLinkedObject.p_stSector->stListOfDNMLights.hLastElementDyn; hNode->hFatherDyn = &hSector->hLinkedObject.p_stSector->stListOfDNMLights; if (hSector->hLinkedObject.p_stSector->stListOfDNMLights.hFirstElementDyn == NULL) hSector->hLinkedObject.p_stSector->stListOfDNMLights.hFirstElementDyn = hNode; else hSector->hLinkedObject.p_stSector->stListOfDNMLights.hLastElementDyn->hNextBrotherDyn = hNode; hSector->hLinkedObject.p_stSector->stListOfDNMLights.hLastElementDyn = hNode; hSector->hLinkedObject.p_stSector->stListOfDNMLights.lNumberOfElementsDyn++;
}

unsigned char SECT_fn_bIsThisSectorVirtual(struct HIE_tdstSuperObject_* _hSprObjSector)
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
