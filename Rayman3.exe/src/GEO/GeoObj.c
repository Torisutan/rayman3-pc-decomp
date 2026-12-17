#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "Ago.h"
#include "GEO.h"
#include "HMU.h"
#include "IPT.h"
#include "LDR/Specif/u_memory.h"

void GEO_vSetPointOfObject(struct GEO_tdstGeometricObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, short xIndexOfPoint)
{
    hObject->d_stListOfPoints[xIndexOfPoint] = *p_stPoint;
}

void GEO_vGetPointOfObject(struct GEO_tdstGeometricObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, short xIndexOfPoint)
{
    *p_stPoint = hObject->d_stListOfPoints[xIndexOfPoint];
}

void GEO_vGetNormalOfGeometricObjectElement(struct GEO_tdstGeometricObject_* hObject, short xElementIndex, short xDataElementIndex, struct MTH3D_tdstVector_* p_stNormal)
{
    struct GEO_tdstElementFaceMapDescriptors_* param0;
    struct GEO_tdstElementIndexedTriangles_* param1;

    p_stNormal->xX = 0.0f; p_stNormal->xY = 0.0f; p_stNormal->xZ = 0.0f;

    switch (hObject->d_xListOfElementsTypes[xElementIndex]) {
        case 1:
            param1 = (struct GEO_tdstElementIndexedTriangles_*)hObject->d_stListOfElements[xElementIndex];
            MTH3D_M_vCopyVector(p_stNormal, &param1->d_stListOfFacesNormals[xDataElementIndex]);
            break;
        case 2:
            param0 = (struct GEO_tdstElementFaceMapDescriptors_*)hObject->d_stListOfElements[xElementIndex];
            MTH3D_M_vCopyVector(p_stNormal, &param0->d_stListOfFacesNormals[xDataElementIndex]);
            break;
    }
}

void GEO_vCreateElementIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short* p_hElement, short xNbFaces, short xNbElementUV, short xNbUVStages)
{
    short xElementToBuild;

    for (xElementToBuild = 0; xElementToBuild < hObject->xNbElements; xElementToBuild++)
    {
        if (hObject->d_xListOfElementsTypes[xElementToBuild] == 0)
            break;
    }
    if (xElementToBuild == hObject->xNbElements)
        return;
    hObject->d_xListOfElementsTypes[xElementToBuild] = 1;
    *p_hElement = xElementToBuild;
    hObject->d_stListOfElements[xElementToBuild] = GEO_p_stAllocElementIndexedTriangles(xNbFaces, xNbElementUV, xNbUVStages);
}
