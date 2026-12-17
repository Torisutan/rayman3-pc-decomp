#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "HMU.h"

static int gs_pstGeoObject;

static int gs_aGeoITElements[25];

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
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xZ;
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
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xZ;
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
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xZ;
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

struct MTH3D_tdstVector_* COL_fn_pGetMinPointOfParallelBox(struct COL_tdstParallelBox_* _p_stParallelBox)
{
    return (struct MTH3D_tdstVector_*)_p_stParallelBox;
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
    ((int*)_p_stSphereCenter)[0] = ((int*)p_stCenter)[0];
    ((int*)_p_stSphereCenter)[1] = ((int*)p_stCenter)[1];
    ((int*)_p_stSphereCenter)[2] = ((int*)p_stCenter)[2];
    *_p_xSphereRadius = p_stOneSphere->xRadius;
}
