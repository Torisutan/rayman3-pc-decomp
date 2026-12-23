#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "acp_base.h"
#include "HDL.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "HMU.h"
#include "IPT.h"
#include "ago.h"
#include "LDR/Specif/u_memory.h"

void GEO_vComputeObjectListOfParallelBox(ACP_tdxHandleOfObject hObject);

void GEO_xComputeNormalWeightedBySurf(
    struct MTH3D_tdstVector_ *p_stPResult,
    struct MTH3D_tdstVector_ *p_stPA,
    struct MTH3D_tdstVector_ *p_stPB,
    struct MTH3D_tdstVector_ *p_stPC)
{
    struct MTH3D_tdstVector_ stEdgeAB, stEdgeAC;

    MTH3D_M_vSubVector(&stEdgeAB, p_stPB, p_stPA);
    MTH3D_M_vSubVector(&stEdgeAC, p_stPC, p_stPA);

    MTH3D_M_vCrossProductVectorWithoutBuffer(p_stPResult, &stEdgeAB, &stEdgeAC);
}

struct GEO_tdstGeometricObject_* GEO_hAllocGeometricObject(ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    struct GEO_tdstGeometricObject_* p_stLocalObject;

    p_stLocalObject = (struct GEO_tdstGeometricObject_*)HMU_fn_p_vMalloc(sizeof(struct GEO_tdstGeometricObject_), 0);
    p_stLocalObject->xNbElements = xNbElements;
    p_stLocalObject->xNbPoints = xNbPoints;
    p_stLocalObject->d_xListOfElementsTypes = (short*)HMU_fn_p_vMalloc(xNbElements * sizeof(short), 0);
    p_stLocalObject->d_stListOfElements = (void**)HMU_fn_p_vMalloc(xNbElements * sizeof(void*), 0);
    p_stLocalObject->d_stListOfPoints = (struct MTH3D_tdstVector_*)HMU_fn_p_vMalloc(xNbPoints * sizeof(struct MTH3D_tdstVector_), 0);
    p_stLocalObject->d_stListOfPointsNormals = (struct MTH3D_tdstVector_*)HMU_fn_p_vMalloc(xNbPoints * sizeof(struct MTH3D_tdstVector_), 0);
    p_stLocalObject->d_stListOfEdges = NULL;
    p_stLocalObject->bIsStatic = 0;
    return p_stLocalObject;
}

void GEO_vInitGeometricObject(struct GEO_tdstGeometricObject_* p_stObjectToCreate, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    short xInitCount;

    for (xInitCount = 0; xInitCount < xNbElements; xInitCount++)
        p_stObjectToCreate->d_xListOfElementsTypes[xInitCount] = 0;

    p_stObjectToCreate->xNbParallelBoxes = 0;
    p_stObjectToCreate->d_stListOfParallelBoxes = NULL;
    p_stObjectToCreate->ulType = 0;
    p_stObjectToCreate->d_dfVertexTransparency = 0;
    p_stObjectToCreate->ucUnknown0C = 0;
    p_stObjectToCreate->ucUnknown0D = 0;
    p_stObjectToCreate->bUsedForShadowDrawing = 1;
    p_stObjectToCreate->bUsedForShadowCreating = 1;
    p_stObjectToCreate->ulUnknown58 = 0;
}

void GEO_vCreateGeometricObject(
    ACP_tdxHandleOfObject *p_hObject,
    ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    *p_hObject = GEO_hAllocGeometricObject(xNbPoints, xNbElements);
    GEO_vInitGeometricObject((struct GEO_tdstGeometricObject_ *)*p_hObject, xNbPoints, xNbElements);
    (*p_hObject)->xNbEdges = 0;
}

void GEO_vSetPointOfObject(ACP_tdxHandleOfObject hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint)
{
    hObject->d_stListOfPoints[xIndexOfPoint] = *p_stPoint;
}

void GEO_vGetPointOfObject(ACP_tdxHandleOfObject hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint)
{
    *p_stPoint = hObject->d_stListOfPoints[xIndexOfPoint];
}

void GEO_vEndModifyObject(ACP_tdxHandleOfObject hObject)
{
    GEO_xComputeObjectNormals(hObject);
    GEO_xComputeIndexUsedByElements(hObject);
    GEO_vComputeObjectListOfParallelBox(hObject);
    hObject->xBoudingSphereCenter = *hObject->d_stListOfPoints;
    hObject->xBoudingSphereRadius = 0.0f;
    GEO_xComputeObjectSphereBox(hObject, &hObject->xBoudingSphereCenter, &hObject->xBoudingSphereRadius);
}

void GEO_vGetNormalOfGeometricObjectElement(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElementIndex, ACP_tdxIndex xDataElementIndex, struct MTH3D_tdstVector_* p_stNormal)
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

void GEO_vCreateObjectListOfParallelBox(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xNumberOfParallelBoxes)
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

void GEO_vComputeObjectListOfParallelBox(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xIndex;
    if (hObject->xNbParallelBoxes == 0) return;
    if (hObject->d_stListOfParallelBoxes == NULL)
        GEO_vCreateObjectListOfParallelBox(hObject, hObject->xNbParallelBoxes);
    for (xIndex = 0; xIndex < hObject->xNbParallelBoxes; xIndex++)
        GEO_vComputeObjectParallelBox(hObject, xIndex);
}

struct GEO_tdstParallelBox_* GEO_hGetParallelBox(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xParallelBox)
{
    if (xParallelBox < hObject->xNbParallelBoxes)
        return hObject->d_stListOfParallelBoxes + xParallelBox;
    return 0;
}

ACP_tdxIndex GEO_xGetParallelBoxIndexOfElement(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xIndexElement)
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

void GEO_vCreateElementIndexedTriangles(ACP_tdxHandleOfObject hObject, short* p_hElement, ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV, short xNbUVStages)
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
