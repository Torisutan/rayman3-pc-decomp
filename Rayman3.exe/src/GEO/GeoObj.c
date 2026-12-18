#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MAT.h"
#include "MTH.h"
#include "acp_base.h"
#include "COL.h"
#include "GEO.h"
#include "HMU.h"
#include "IPT.h"
#include "ago.h"
#include "LDR/Specif/u_memory.h"

void GEO_vSetPointOfObject(struct GEO_tdstGeometricObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint)
{
    hObject->d_stListOfPoints[xIndexOfPoint] = *p_stPoint;
}

void GEO_vGetPointOfObject(struct GEO_tdstGeometricObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint)
{
    *p_stPoint = hObject->d_stListOfPoints[xIndexOfPoint];
}

void GEO_vGetNormalOfGeometricObjectElement(struct GEO_tdstGeometricObject_* hObject, ACP_tdxIndex xElementIndex, ACP_tdxIndex xDataElementIndex, struct MTH3D_tdstVector_* p_stNormal)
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

void GEO_vCreateObjectListOfParallelBox(struct GEO_tdstGeometricObject_* hObject, ACP_tdxIndex xNumberOfParallelBoxes)
{
    short xIndex;

    hObject->xNbParallelBoxes = xNumberOfParallelBoxes;
    if (hObject->xNbParallelBoxes != 0)
    {
        if (hObject->d_stListOfParallelBoxes == NULL)
        {
            hObject->d_stListOfParallelBoxes = (struct GEO_tdstParallelBox_*)HMU_fn_p_vMalloc(hObject->xNbParallelBoxes * sizeof(struct GEO_tdstParallelBox_), 0);
            for (xIndex = 0; xIndex < hObject->xNbParallelBoxes; xIndex++)
            {
                hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xX = 3.402822e38f; hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xY = 3.402822e38f; hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xZ = 3.402822e38f;
                hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xX = -3.402822e38f; hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xY = -3.402822e38f; hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xZ = -3.402822e38f;
            }
        }
    }
}

struct GEO_tdstParallelBox_* GEO_hGetParallelBox(struct GEO_tdstGeometricObject_* hObject, ACP_tdxIndex xParallelBox)
{
    if (xParallelBox < hObject->xNbParallelBoxes)
        return hObject->d_stListOfParallelBoxes + xParallelBox;
    return 0;
}

ACP_tdxIndex GEO_xGetParallelBoxIndexOfElement(struct GEO_tdstGeometricObject_* hObject, ACP_tdxIndex xIndexElement)
{
    switch (hObject->d_xListOfElementsTypes[xIndexElement])
    {
        case 1:
            return ((struct GEO_tdstElementIndexedTriangles_*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 2:
            return ((struct GEO_tdstElementFaceMapDescriptors_*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 3:
            return ((struct GEO_tdstElementSprite_*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 4:
            return ((struct GEO_tdstElementTMeshes_*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 5:
            return ((struct GEO_tdstElementPoints_*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 6:
            return ((struct GEO_tdstElementLines_*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 7:
            return ((struct GEO_tdstElementSpheres_*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 8:
            return ((struct GEO_tdstElementAlignedBoxes_*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 9:
            return ((struct GEO_tdstElementCones_*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 0:
        default:
            return -1;
    }
}

void GEO_vCreateElementIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short* p_hElement, ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV, short xNbUVStages)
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
