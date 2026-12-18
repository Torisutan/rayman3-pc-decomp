#include <stddef.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "acp_base.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "LST.h"
#include "PCS.h"
#include "PIC.h"

__inline struct tdstZoneSetList_* ZDX_hGetZoneSet(struct HIE_tdstSuperObject_* _hCharacter, unsigned char _ucType)
{
    return _hCharacter->hLinkedObject.p_stCharacter->h_CollSet ? fn_hGetCurrentZoneSetOfType(_ucType, _hCharacter->hLinkedObject.p_stCharacter->h_CollSet) : NULL;
}

__inline unsigned char fn_bIsCharacterInGeoObj(struct HIE_tdstSuperObject_* _hCharacter, struct COL_tdstCollideObject_* _hGeoObj, struct MAT_tdstTransformation_* _p_stMatrix)
{
    struct MTH3D_tdstVector_ stPoint;
    struct MAT_tdstTransformation_ stMatrix;

    if ((unsigned char)((_hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags & 4) ? 1 : 0) != 1)
        return 0;
    MAT_fn_vInvert(&stMatrix, _p_stMatrix);
    MAT_fn_vApplyOnVertex(&stPoint, &stMatrix, (struct MTH3D_tdstVector_*)&_hCharacter->hGlobalMatrix->stTransformMatrix.stCol_3);
    return INT_fn_bGetInclusionPointInCollideObject(&stPoint, _hGeoObj);
}

struct GMT_tdstGameMaterial_* fn_hIsTypeExistsInGeoObj(struct COL_tdstCollideObject_* _hGeoObj, unsigned short _wMaterialMask)
{
    short xIndex;
    short xIndexMax;
    struct GMT_tdstGameMaterial_* hGMT;
    short xNbElements;
    short xNbElementsMax;

    xNbElementsMax = COL_xGetCollideObjectNumberOfElementsMax(_hGeoObj);
    for (xNbElements = 0; xNbElements < xNbElementsMax; xNbElements++)
    {
        switch (COL_xGetElementType(_hGeoObj, xNbElements))
        {
        case 1:
            COL_vGetGameMaterialOfIndexedTriangles(_hGeoObj, xNbElements, &hGMT);
            if (GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(hGMT, _wMaterialMask))
            {
                return hGMT;
            }
            break;
        case 7:
        {
            xIndexMax = COL_lGetIndexedSphereNbSpheres(_hGeoObj, xNbElements);
            for (xIndex = 0; xIndex < xIndexMax; xIndex++)
            {
                hGMT = COL_hGetGameMaterialOfIndexedSphere(_hGeoObj, xNbElements, xIndex);
                if (GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(hGMT, _wMaterialMask))
                {
                    return hGMT;
                }
            }
            break;
        }
        case 8:
        {
            xIndexMax = COL_lGetAlignedBoxNbBoxes(_hGeoObj, xNbElements);
            for (xIndex = 0; xIndex < xIndexMax; xIndex++)
            {
                hGMT = COL_hGetGameMaterialOfIndexedAlignedBox(_hGeoObj, xNbElements, xIndex);
                if (GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(hGMT, _wMaterialMask))
                {
                    return hGMT;
                }
            }
            break;
        }
        case 0:
            break;
        }
    }
    return NULL;
}

void fn_vGetAllCharactersInContactWithThisZde(struct HIE_tdstSuperObject_* _hSuperObj, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, struct HIE_tdstSuperObject_** _hSuperObjTable, unsigned short* _p_uwNumber, unsigned short _wMaterialMask)
{
    int lCurrentNumberOfObjects;
    int lMaxNumberOfObjects;
    struct COL_tdstCollideObject_* hGeoObj;

    lMaxNumberOfObjects = *_p_uwNumber;
    lCurrentNumberOfObjects = 0;

    if (_ucModuleOrCharacter)
    {
        fn_vGetAllCharactersInContactWithThisModuleZde(_hSuperObj, _ucChannelNumber, _hSuperObjTable, _wMaterialMask, lMaxNumberOfObjects, &lCurrentNumberOfObjects);
    }
    else
    {
        hGeoObj = fn_hIsThisZoneActive(_hSuperObj, 2, _ucChannelNumber - 1);
        if (hGeoObj)
        {
            fn_vGetAllCharacterInContactWithThisGeoObj(_hSuperObj, hGeoObj, _hSuperObj->hGlobalMatrix, _hSuperObjTable, _wMaterialMask, lMaxNumberOfObjects, &lCurrentNumberOfObjects);
        }
    }
    *_p_uwNumber = lCurrentNumberOfObjects;
}

struct COL_tdstCollideObject_* fn_hMakeOneObjectFromManyZdx(unsigned char _ucZoneType, struct HIE_tdstSuperObject_* _hCharacter)
{
    return fn_hMakeOneObjectFromManyOthers(_ucZoneType, _hCharacter,
        (struct COL_tdstCollideObject_*)g_hCollisionGeoObj);
}

struct COL_tdstCollideObject_* fn_hStaticMakeOneObjectFromManyZdx(unsigned char _ucZoneType, struct HIE_tdstSuperObject_* _hCharacter)
{
    return fn_hMakeOneObjectFromManyOthers(_ucZoneType, _hCharacter,
        (struct COL_tdstCollideObject_*)g_hStaticCollisionGeoObj);
}

void fn_vFirstTimeInitCollisionGeometricObject(void)
{
    short hElement;

    COL_vCreateCollideObject((struct COL_tdstCollideObject_**)&g_hCollisionGeoObj, 30, 4);
    COL_vCreateElementSpheres((struct COL_tdstCollideObject_*)g_hCollisionGeoObj, &hElement, 10);
    COL_vCreateElementAlignedBoxes((struct COL_tdstCollideObject_*)g_hCollisionGeoObj, &hElement, 10);
    COL_vEndModifyObject((struct COL_tdstCollideObject_*)g_hCollisionGeoObj);

    COL_vCreateCollideObject((struct COL_tdstCollideObject_**)&g_hStaticCollisionGeoObj, 30, 4);
    COL_vCreateElementSpheres((struct COL_tdstCollideObject_*)g_hStaticCollisionGeoObj, &hElement, 10);
    COL_vCreateElementAlignedBoxes((struct COL_tdstCollideObject_*)g_hStaticCollisionGeoObj, &hElement, 10);
    COL_vEndModifyObject((struct COL_tdstCollideObject_*)g_hStaticCollisionGeoObj);
}

int fn_lGetZdxListNumberOfElements(unsigned char ucZoneType, struct HIE_tdstSuperObject_* hSuperObj)
{
    struct tdstZdxList_* hZdxList;
    hZdxList = CS_fn_hGetZdxList(ucZoneType, hSuperObj);
    return hZdxList ? hZdxList->hGeoZdxList.lNumberOfElementsSLk : 0;
}
