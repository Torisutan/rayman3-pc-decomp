#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "GEO.h"
#include "GLD.h"
#include "GLI.h"
#include "MAT.h"
#include "IPO.h"
#include "MEC.h"
#include "PO.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/light_st.h"
#include "SCT.h"
#include "SPO.h"

static int bNotCreateDefaultMaterial;

__inline void SCT_vSubVec3(struct MTH3D_tdstVector_* _p_stR, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    MTH3D_M_vSubVector(_p_stR, _p_stA, _p_stB);
}

void SCT_fn_vFindAllMirrorsInVisibleSector(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, struct HIE_tdstSuperObject_** p_hHandleOfMirror, struct GEO_tdstGeometricObject_** p_hHandleOfGometricMirror, struct HIE_tdstSuperObject_** p_hSectorOfMirror, short* p_shNbOfMirrors)
{
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hGraphicElement;
    short xI;
    short i;
    short shTempNbOfMirrors;

    *p_shNbOfMirrors = 0;
    if (fn_bIsTransitionInProgress())
        return;

    if (!(_hSprObjSector->lDrawModeMask & 0x10000000))
        HIE_fn_hFindAllMirrorsInHierarchy(_p_stVpt, _hSprObjSector, p_hHandleOfMirror, p_hHandleOfGometricMirror, p_shNbOfMirrors, 6);

    for (i = 0; i < *p_shNbOfMirrors; i++)
        p_hSectorOfMirror[i] = _hSprObjSector;

    for (xI = _hSprObjSector->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction.lNumberOfElementsSLk,
         hGraphicElement = _hSprObjSector->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction.hFirstElementSLk;
         xI > 0; hGraphicElement = hGraphicElement->hNextBrotherSLk, xI--)
    {
        shTempNbOfMirrors = *p_shNbOfMirrors;
        if (!(hGraphicElement->hPointerOfSectorSO->lDrawModeMask & 0x10000000))
            HIE_fn_hFindAllMirrorsInHierarchy(_p_stVpt, hGraphicElement->hPointerOfSectorSO, p_hHandleOfMirror, p_hHandleOfGometricMirror, p_shNbOfMirrors, 6);

        for (i = shTempNbOfMirrors; i < *p_shNbOfMirrors; i++)
            p_hSectorOfMirror[i] = hGraphicElement->hPointerOfSectorSO;
    }
}

void FUN_005008c0(struct HIE_tdstSuperObject_* _hCamera, float _xX, float _xY, float _xZ)
{
    struct MTH3D_tdstVector_ stPosition;

    fn_vReputCharacterSuperObjectAtTheWorld(_hCamera);
    MTH3D_M_vSetVectorElements(&stPosition, _xX, _xY, _xZ);
    {
        struct MAT_tdstTransformation_* hMatrix = _hCamera->hLocalMatrix;

        if (hMatrix->eType == 1)
            hMatrix->eType = 2;
        MTH3D_M_vCopyVector((struct MTH3D_tdstVector_*)&hMatrix->stTransformMatrix.stCol_3, &stPosition);
        hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
    }
    MAT_fn_vCompose(_hCamera->hGlobalMatrix, _hCamera->hFatherDyn->hGlobalMatrix, _hCamera->hLocalMatrix);
}

int fn_iZCompare(void* arg1, void* arg2)
{
    float x;
    x = ((struct MTH3D_tdstVector_*)arg2)->xZ -
        ((struct MTH3D_tdstVector_*)arg1)->xZ;
    return x;
}

void SCT_fn_vDoPreClippingForPortal(struct HIE_tdstSuperObject_* _hSector)
{
    struct HIE_tdstSuperObject_* hChild;
    long i;

    LST2_M_DynamicForEachElementOf(_hSector, hChild, i)
    {
        if (hChild->ulTypeOfLinkedObject & 0x40)
            SCT_fn_vPreClippingForOnePortal(hChild);
        else
            SCT_fn_vDoPreClippingForPortal(hChild);
    }
}

void SCT_fn_vInitMirrorFlagForAllSectors(struct HIE_tdstSuperObject_* _hStaticRoot)
{
    struct HIE_tdstSuperObject_* hSector;
    long i;

    LST2_M_DynamicForEachElementOf(_hStaticRoot, hSector, i)
    {
        if (HIE_fn_bFindMirrorInHierarchy(hSector))
        {
            hSector->lDrawModeMask &= ~0x10000000;
            SCT_fn_vDoPreClippingForPortal(hSector);
        }
    }
}
