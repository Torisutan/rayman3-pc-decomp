#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "HMU.h"
#include "GEO.h"

void GEO_xGrowSphereWithPoint( struct MTH3D_tdstVector_ *p_stOutCenter, MTH_tdxReal *p_xOutRadius, struct MTH3D_tdstVector_ *p_stInCenter, MTH_tdxReal xInRadius, struct MTH3D_tdstVector_ *p_stPoint);
void GEO_xMergeSpheres( struct MTH3D_tdstVector_ *p_stOutCenter, MTH_tdxReal *p_xOutRadius, struct MTH3D_tdstVector_ *p_stCenterA, MTH_tdxReal xRadiusA, struct MTH3D_tdstVector_ *p_stCenterB, MTH_tdxReal xRadiusB);

static int gs_pstGeoObject;

static int gs_aGeoITElements[25];

short COL_xGetParallelBoxIndexOfElement(struct COL_tdstCollideObject_* hObject, short xIndexElement);
void COL_fn_vAddObjectToSphere( struct COL_tdstCollideObject_ *_hGeometricObject, struct MTH3D_tdstVector_ *_p_stSphereCenter, MTH_tdxReal *_p_xSphereRadius);

struct MTH3D_tdstVector_* COL_fn_pGetMinPointOfParallelBox(struct COL_tdstParallelBox_* _p_stParallelBox)
{
    return (struct MTH3D_tdstVector_*)_p_stParallelBox;
}

void COL_fn_vUpdateMinMaxBoxWithPoint(struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, struct MTH3D_tdstVector_* p_stPoint)
{
    struct MTH3D_tdstVector_* p_stPointToTest = p_stPoint;

    if (p_stPointToTest->xX < p_stMinPoint->xX)
    {
        p_stMinPoint->xX = p_stPointToTest->xX;
    }
    else if (p_stPointToTest->xX > p_stMaxPoint->xX)
    {
        p_stMaxPoint->xX = p_stPointToTest->xX;
    }
    if (p_stPointToTest->xY < p_stMinPoint->xY)
    {
        MTH3D_M_vSetYofVector(p_stMinPoint, MTH3D_M_xGetYofVector(p_stPointToTest));
    }
    else if (p_stPointToTest->xY > p_stMaxPoint->xY)
    {
        MTH3D_M_vSetYofVector(p_stMaxPoint, MTH3D_M_xGetYofVector(p_stPointToTest));
    }
    if (p_stPointToTest->xZ < p_stMinPoint->xZ)
    {
        MTH3D_M_vSetZofVector(p_stMinPoint, MTH3D_M_xGetZofVector(p_stPointToTest));
    }
    else if (p_stPointToTest->xZ > p_stMaxPoint->xZ)
    {
        MTH3D_M_vSetZofVector(p_stMaxPoint, MTH3D_M_xGetZofVector(p_stPointToTest));
    }
}

struct COL_tdstCollideObject_* FUN_005551d0(short xNbPoints, short xNbElements)
{
    struct COL_tdstCollideObject_* hObject;

    hObject = (struct COL_tdstCollideObject_*)HMU_fn_p_vMalloc(sizeof(struct COL_tdstCollideObject_), 0);
    hObject->xNbElements = xNbElements;
    hObject->xNbPoints = xNbPoints;
    hObject->d_xListOfElementsTypes = (short*)HMU_fn_p_vMalloc(xNbElements * sizeof(short), 0);
    hObject->d_stListOfElements = (void**)HMU_fn_p_vMalloc(xNbElements * sizeof(void*), 0);
    hObject->d_stListOfPoints = (struct MTH3D_tdstVector_*)HMU_fn_p_vMalloc(xNbPoints * sizeof(struct MTH3D_tdstVector_), 0);
    return hObject;
}

void FUN_00555230(struct COL_tdstCollideObject_ *hObject)
{
    ACP_tdxIndex i;
    ACP_tdxIndex xNb;

    xNb = hObject->xNbElements;
    for (i = 0; i < xNb; i++)
        hObject->d_xListOfElementsTypes[i] = GEO_C_xElementNULL;

    hObject->p_stOctree = NULL;
    hObject->xNbParallelBoxes = 0;
    hObject->d_stListOfParallelBoxes = NULL;
    hObject->xBoudingSphereRadius = 0.0f;
    hObject->xBoudingSphereCenter.xX = 0.0f;
    hObject->xBoudingSphereCenter.xY = 0.0f;
    hObject->xBoudingSphereCenter.xZ = 0.0f;
}

void COL_vCreateObjectListOfParallelBox(struct COL_tdstCollideObject_* hObject, short xNumberOfParallelBoxes)
{
    short xIndex;

    hObject->xNbParallelBoxes = xNumberOfParallelBoxes;
    if (hObject->xNbParallelBoxes != 0)
    {
        if (hObject->d_stListOfParallelBoxes == NULL)
        {
            hObject->d_stListOfParallelBoxes = (struct COL_tdstParallelBox_*)HMU_fn_p_vMalloc(hObject->xNbParallelBoxes * sizeof(struct COL_tdstParallelBox_), 0);
            for (xIndex = 0; xIndex < hObject->xNbParallelBoxes; xIndex++)
            {
                hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xX = 3.402822e38f; hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xY = 3.402822e38f; hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xZ = 3.402822e38f;
                hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xX = -3.402822e38f; hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xY = -3.402822e38f; hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xZ = -3.402822e38f;
            }
        }
    }
}

void COL_vComputeObjectParallelBox(struct COL_tdstCollideObject_* hObject, short xParallelBox)
{
    struct COL_tdstElementIndexedTriangles_* p_stETIT;
    struct COL_tdstElementSpheres_* p_stES;
    struct COL_tdstElementAlignedBoxes_* p_stEAB;
    short xIndexElement;
    short xIndexInElement;
    struct MTH3D_tdstVector_* p_stMinPoint;
    struct MTH3D_tdstVector_* p_stMaxPoint;
    struct COL_tdstParallelBox_* hParallelBox;
    int bInit;

    hParallelBox = hObject->d_stListOfParallelBoxes + xParallelBox;
    p_stMinPoint = (struct MTH3D_tdstVector_*)&hParallelBox->stMinPoint;
    p_stMaxPoint = (struct MTH3D_tdstVector_*)&hParallelBox->stMaxPoint;

    bInit = 0;

    for (xIndexElement = 0; xIndexElement < hObject->xNbElements; xIndexElement++)
    {
        if (COL_xGetParallelBoxIndexOfElement(hObject, xIndexElement) == xParallelBox)
        {
            switch (((short*)hObject->d_xListOfElementsTypes)[xIndexElement])
            {
            case 1:
                p_stETIT = ((struct COL_tdstElementIndexedTriangles_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stETIT->xNbFaces)
                {
                    MTH3D_M_vCopyVector(p_stMinPoint, &hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]]);
                    MTH3D_M_vCopyVector(p_stMaxPoint, &hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]]);
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stETIT->xNbFaces; xIndexInElement++)
                {
                    COL_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[xIndexInElement].a3_xIndex[0]]);
                    COL_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[xIndexInElement].a3_xIndex[1]]);
                    COL_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[xIndexInElement].a3_xIndex[2]]);
                }
                break;

            case 7:
                p_stES = ((struct COL_tdstElementSpheres_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stES->xNbSpheres)
                {
                    MTH3D_M_vCopyVector(p_stMinPoint, &hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint]);
                    MTH3D_M_vCopyVector(p_stMaxPoint, &hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint]);
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stES->xNbSpheres; xIndexInElement++)
                {
                    COL_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[xIndexInElement].xCenterPoint]);
                }
                break;

            case 8:
                p_stEAB = ((struct COL_tdstElementAlignedBoxes_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stEAB->xNbAlignedBoxes)
                {
                    MTH3D_M_vCopyVector(p_stMinPoint, &hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint]);
                    MTH3D_M_vCopyVector(p_stMaxPoint, &hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint]);
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stEAB->xNbAlignedBoxes; xIndexInElement++)
                {
                    COL_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[xIndexInElement].xMinPoint]);
                    COL_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[xIndexInElement].xMaxPoint]);
                }
                break;
            }
        }
    }
}

void FUN_00555670(struct COL_tdstCollideObject_ *hObject)
{
    ACP_tdxIndex xIndex;

    if (hObject->xNbParallelBoxes == 0) return;
    if (hObject->d_stListOfParallelBoxes == NULL)
        COL_vCreateObjectListOfParallelBox(hObject, hObject->xNbParallelBoxes);
    for (xIndex = 0; xIndex < hObject->xNbParallelBoxes; xIndex++)
        COL_vComputeObjectParallelBox(hObject, xIndex);
}

void COL_vEndModifyObject(struct COL_tdstCollideObject_* hObject)
{
    FUN_00555670(hObject);

    hObject->xBoudingSphereCenter = hObject->d_stListOfPoints[0];
    hObject->xBoudingSphereRadius = 0.0f;
    COL_fn_vAddObjectToSphere(hObject, &hObject->xBoudingSphereCenter, &hObject->xBoudingSphereRadius);
}

short COL_xGetElementType(struct COL_tdstCollideObject_* hObject, short xElement)
{
    return hObject->d_xListOfElementsTypes[xElement];
}

void COL_vSetPointOfObject(struct COL_tdstCollideObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, short xIndexOfPoint)
{
    hObject->d_stListOfPoints[xIndexOfPoint] = *p_stPoint;
}

void COL_vGetPointOfObject(struct COL_tdstCollideObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, short xIndexOfPoint)
{
    *p_stPoint = hObject->d_stListOfPoints[xIndexOfPoint];
}

void COL_vCreateCollideObject(struct COL_tdstCollideObject_ **p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    *p_hObject = FUN_005551d0(xNbPoints, xNbElements);
    FUN_00555230(*p_hObject);
}

short COL_xGetCollideObjectNumberOfPoints(struct COL_tdstCollideObject_* hObject)
{
    return hObject->xNbPoints;
}

short COL_xGetCollideObjectNumberOfElementsMax(struct COL_tdstCollideObject_* hObject)
{
    return hObject->xNbElements;
}

short COL_xGetParallelBoxIndexOfElement(struct COL_tdstCollideObject_* hObject, short xIndexElement)
{
    switch (((short*)hObject->d_xListOfElementsTypes)[xIndexElement])
    {
    case 1:
        return ((struct COL_tdstElementIndexedTriangles_**)hObject->d_stListOfElements)[xIndexElement]->xIndexOfParallelBox;
    case 7:
        return ((struct COL_tdstElementAlignedBoxes_**)hObject->d_stListOfElements)[xIndexElement]->xIndexOfParallelBox;
    case 8:
        return ((struct COL_tdstElementSpheres_**)hObject->d_stListOfElements)[xIndexElement]->xIndexOfParallelBox;
    }
    return -1;
}

void COL_vGetNormalOfGeometricObjectElement(
    struct COL_tdstCollideObject_ *hObject,
    ACP_tdxIndex           xElementIndex,
    ACP_tdxIndex           xDataElementIndex,
    struct MTH3D_tdstVector_      *p_stNormal)
{
    struct COL_tdstElementIndexedTriangles_ *p_stElementIndexedTriangles;

    MTH3D_M_vNullVector ( p_stNormal );

    switch ( hObject->d_xListOfElementsTypes[xElementIndex] )
    {
    case GEO_C_xElementIndexedTriangles :
        p_stElementIndexedTriangles = (struct COL_tdstElementIndexedTriangles_ *)(hObject->d_stListOfElements[xElementIndex]);
        MTH3D_M_vCopyVector ( p_stNormal, (p_stElementIndexedTriangles->d_stListOfFacesNormals + xDataElementIndex) );
        break;
    }
}

struct MTH3D_tdstVector_* COL_fn_pGetMaxPointOfParallelBox(struct COL_tdstParallelBox_* _p_stParallelBox)
{
    return &_p_stParallelBox->stMaxPoint;
}

void COL_fn_vGetInfoFromGeometricSphere(struct MTH3D_tdstVector_* _p_stSphereCenter, float* _p_xSphereRadius, struct COL_tdstCollideObject_* _hBoundingVolume)
{
    struct COL_tdstIndexedSphere_* p_stOneSphere;
    struct MTH3D_tdstVector_* p_stCenter;
    p_stOneSphere = (*(struct COL_tdstElementSpheres_***)&_hBoundingVolume->d_stListOfElements)[0]->d_stListOfSpheres;
    p_stCenter = &_hBoundingVolume->d_stListOfPoints[p_stOneSphere->xCenterPoint];
    MTH3D_M_vCopyVector(_p_stSphereCenter, p_stCenter);
    *_p_xSphereRadius = p_stOneSphere->xRadius;
}

void COL_fn_vAddObjectToSphere(
    struct COL_tdstCollideObject_ *_hGeometricObject,
    struct MTH3D_tdstVector_      *_p_stSphereCenter,
    MTH_tdxReal           *_p_xSphereRadius)
{
    long              i, lElementCounter;
    struct MTH3D_tdstVector_ *p_stVertex;
    struct MTH3D_tdstVector_  stSphereCenterLocal;
    MTH_tdxReal       xSphereRadiusLocal;

    p_stVertex = _hGeometricObject->d_stListOfPoints;
    for (i = 0; i < _hGeometricObject->xNbPoints; i++, p_stVertex++)
        GEO_xGrowSphereWithPoint(_p_stSphereCenter, _p_xSphereRadius, _p_stSphereCenter, *_p_xSphereRadius, p_stVertex);

    for (lElementCounter = 0; lElementCounter < _hGeometricObject->xNbElements; lElementCounter++)
    {
        switch (_hGeometricObject->d_xListOfElementsTypes[lElementCounter])
        {
        case GEO_C_xElementSpheres:
            {
                struct COL_tdstElementSpheres_ *p_stLocalElementSphere = (struct COL_tdstElementSpheres_ *)_hGeometricObject->d_stListOfElements[lElementCounter];
                for (i = 0; i < p_stLocalElementSphere->xNbSpheres; i++)
                {
                    stSphereCenterLocal = _hGeometricObject->d_stListOfPoints[p_stLocalElementSphere->d_stListOfSpheres[i].xCenterPoint];
                    xSphereRadiusLocal = p_stLocalElementSphere->d_stListOfSpheres[i].xRadius;
                    GEO_xMergeSpheres(_p_stSphereCenter, _p_xSphereRadius, _p_stSphereCenter, *_p_xSphereRadius, &stSphereCenterLocal, xSphereRadiusLocal);
                }
            }
            break;
        }
    }
}

struct COL_tdstCollideObject_* COL_fn_hTransformTableOfObjectInOneObjectForGAM(struct COL_tdstCollideObject_* _hGeoObj, struct COL_tdstCollideObject_** a_hTableOfGeoObj, short xNbOfObjects)
{
    short xNbPoints;
    short xNbP;
    struct COL_tdstElementSpheres_* p_stESTarget;
    struct COL_tdstIndexedSphere_* p_stISTarget;
    struct COL_tdstIndexedSphere_* p_stISTargetEnd;
    struct COL_tdstIndexedSphere_* param0;
    struct COL_tdstElementAlignedBoxes_* p_stEBTarget;
    struct COL_tdstIndexedAlignedBox_* p_stIBTarget;
    struct COL_tdstIndexedAlignedBox_* p_stIBTargetEnd;
    struct COL_tdstCollideObject_** p_hGeoObjInTableAtIndex;
    struct COL_tdstCollideObject_** p_hGeoObjInTableEnd;
    short xNbSubElt;
    void** p_hCurrentElementSource;
    void** p_hCurrentElementSourceEnd;
    short* p_xCurrentElementTypeSource;
    unsigned int ulSize;

    p_stESTarget = ((struct COL_tdstElementSpheres_**)_hGeoObj->d_stListOfElements)[0];
    p_stEBTarget = ((struct COL_tdstElementAlignedBoxes_**)_hGeoObj->d_stListOfElements)[1];

    p_stISTarget = p_stESTarget->d_stListOfSpheres;
    p_stIBTarget = p_stEBTarget->d_stListOfAlignedBoxes;

    p_stESTarget->xNbSpheres = 0;
    p_stEBTarget->xNbAlignedBoxes = 0;

    xNbPoints = 0;
    p_hGeoObjInTableEnd = a_hTableOfGeoObj + xNbOfObjects;
    for (p_hGeoObjInTableAtIndex = a_hTableOfGeoObj; p_hGeoObjInTableAtIndex < p_hGeoObjInTableEnd; p_hGeoObjInTableAtIndex++)
    {
        xNbP = (*p_hGeoObjInTableAtIndex)->xNbPoints;
        ulSize = xNbP * sizeof(struct MTH3D_tdstVector_);
        if (ulSize)
        {
            memcpy(_hGeoObj->d_stListOfPoints + xNbPoints, (*p_hGeoObjInTableAtIndex)->d_stListOfPoints, ulSize);

            p_hCurrentElementSource = (void**)(*p_hGeoObjInTableAtIndex)->d_stListOfElements;
            p_hCurrentElementSourceEnd = p_hCurrentElementSource + (*p_hGeoObjInTableAtIndex)->xNbElements;
            p_xCurrentElementTypeSource = (short*)(*p_hGeoObjInTableAtIndex)->d_xListOfElementsTypes;

            for (; p_hCurrentElementSource < p_hCurrentElementSourceEnd; p_hCurrentElementSource++, p_xCurrentElementTypeSource++)
            {
                switch (*p_xCurrentElementTypeSource)
                {
                case 7:
                    xNbSubElt = ((struct COL_tdstElementSpheres_*)*p_hCurrentElementSource)->xNbSpheres;
                    memcpy(p_stISTarget, ((struct COL_tdstElementSpheres_*)*p_hCurrentElementSource)->d_stListOfSpheres, xNbSubElt * sizeof(struct COL_tdstIndexedSphere_));
                    if (xNbPoints)
                    {
                        p_stISTargetEnd = p_stISTarget + xNbSubElt;
                        param0 = p_stISTarget;
                        while (param0 < p_stISTargetEnd)
                        {
                            param0->xCenterPoint += xNbPoints;
                            param0++;
                        }
                    }
                    p_stISTarget += xNbSubElt;
                    p_stESTarget->xNbSpheres += xNbSubElt;
                    break;

                case 8:
                    xNbSubElt = ((struct COL_tdstElementAlignedBoxes_*)*p_hCurrentElementSource)->xNbAlignedBoxes;
                    memcpy(p_stIBTarget, ((struct COL_tdstElementAlignedBoxes_*)*p_hCurrentElementSource)->d_stListOfAlignedBoxes, xNbSubElt * sizeof(struct COL_tdstIndexedAlignedBox_));
                    if (xNbPoints)
                    {
                        p_stIBTargetEnd = p_stIBTarget + xNbSubElt;
                        while (p_stIBTarget < p_stIBTargetEnd)
                        {
                            p_stIBTarget->xMinPoint += xNbPoints;
                            p_stIBTarget->xMaxPoint += xNbPoints;
                            p_stIBTarget++;
                        }
                    }
                    else
                    {
                        p_stIBTarget += xNbSubElt;
                    }
                    p_stEBTarget->xNbAlignedBoxes += xNbSubElt;
                    break;
                }
            }
            xNbPoints += xNbP;
        }
    }
    _hGeoObj->xNbPoints = xNbPoints;
    return _hGeoObj;
}
