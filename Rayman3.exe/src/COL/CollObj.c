#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "Mat.h"
#include "COL.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"

static int gs_pstGeoObject;

static int gs_aGeoITElements[25];

short COL_xGetElementType(struct COL_tdstCollideObject_* hObject, short xElement)
{
    return *(short*)(hObject->d_xListOfElementsTypes + xElement * 2);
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

void COL_vGetNormalOfGeometricObjectElement(struct COL_tdstCollideObject_* hObject, short xElementIndex, short xDataElementIndex, struct MTH3D_tdstVector_* p_stNormal)
{
    struct COL_tdstElementIndexedTriangles_* param0;

    p_stNormal->xX = 0.0f; p_stNormal->xY = 0.0f; p_stNormal->xZ = 0.0f;

    switch (*(short*)(hObject->d_xListOfElementsTypes + xElementIndex * 2)) {
        case 1:
            param0 = *(struct COL_tdstElementIndexedTriangles_**)(hObject->d_stListOfElements + xElementIndex * 4);
            MTH3D_M_vCopyVector(p_stNormal, &param0->d_stListOfFacesNormals[xDataElementIndex]);
            break;
    }
}

struct MTH3D_tdstVector_* COL_fn_pGetMinPointOfParallelBox(struct COL_tdstParallelBox_* _p_stParallelBox)
{
    return (struct MTH3D_tdstVector_*)_p_stParallelBox;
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
