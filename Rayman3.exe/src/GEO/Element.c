#include <stddef.h>
#include "AI.h"
#include "acp_base.h"
#include "COL.h"
#include "ERM.h"
#include "HDL.h"
#include "MTH.h"
#include "GAM.h"
#include "GEO.h"
#include "HMU.h"
#include "IPT.h"
#include "ago.h"

struct GEO_tdstInteriorPoints_ {
    struct MTH3D_tdstVector_ st_4Points[4];
};

struct GEO_tdstElementIndexedQuads_ {
    struct GLI_tdstMaterial_* hVisualMaterial;
    short xNbFaces;
    short xNbElementUV;
    struct GEO_tdstQuadIndex_* d_stListOfFacesQuad;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    struct GEO_tdstQuadIndex_* d_stListOfFacesQuadIndexUV;
    struct ACP_tdst2DUVValues_* d_stListOfElementUV;
    struct GEO_tdstInteriorPoints_* d_stListOfInteriorPoints;
};

struct GEO_tdstQuadIndex_ {
    short a4_xIndex[4];
};

struct GEO_tdstElementSpheres_ *GEO_p_stAllocElementSpheres(ACP_tdxIndex xNbSpheres);

float GEO_xGetZFar(void)
{
    return GEO_g_xZFar;
}

void GEO_vGetVisualMaterialOfIndexedTriangles(
    ACP_tdxHandleOfObject        hObject,
    ACP_tdxHandleOfElement       hElement,
    struct GLI_tdstMaterial_* *p_hMaterial)
{
   *p_hMaterial = ((struct GEO_tdstElementIndexedTriangles_ *)
           hObject->
             d_stListOfElements[hElement]) -> hVisualMaterial ;
}

struct GEO_tdstElementIndexedTriangles_* GEO_p_stAllocElementIndexedTriangles(ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV, short xNbUVStages)
{
    struct GEO_tdstElementIndexedTriangles_* p_stLocalElement;

    p_stLocalElement = (struct GEO_tdstElementIndexedTriangles_*)HMU_fn_p_vMalloc(sizeof(struct GEO_tdstElementIndexedTriangles_), 0);
    if (xNbFaces)
    {
        p_stLocalElement->d_stListOfFacesTripled = (struct GEO_tdstTripledIndex_*)HMU_fn_p_vMalloc(xNbFaces * sizeof(struct GEO_tdstTripledIndex_), 0);
        if (xNbUVStages)
        {
            p_stLocalElement->d_stListOfFacesTripledIndexUV = (struct GEO_tdstTripledIndex_*)HMU_fn_p_vMalloc(xNbUVStages * (xNbFaces * sizeof(struct GEO_tdstTripledIndex_)), 0);
        }
        else
        {
            p_stLocalElement->d_stListOfFacesTripledIndexUV = NULL;
        }
        p_stLocalElement->d_stListOfFacesNormals = (struct MTH3D_tdstVector_*)HMU_fn_p_vMalloc(xNbFaces * sizeof(struct MTH3D_tdstVector_), 0);
    }
    else
    {
        p_stLocalElement->d_stListOfFacesTripled = NULL;
        p_stLocalElement->d_stListOfFacesTripledIndexUV = NULL;
        p_stLocalElement->d_stListOfFacesNormals = NULL;
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(4, g_ucGEOModuleId, 0, 9, -1, 255, 255, NULL);
    }
    if (xNbElementUV)
    {
        p_stLocalElement->d_stListOfElementUV = (struct ACP_tdst2DUVValues_*)HMU_fn_p_vMalloc(xNbElementUV * sizeof(struct ACP_tdst2DUVValues_), 0);
    }
    else
    {
        p_stLocalElement->d_stListOfElementUV = NULL;
    }
    p_stLocalElement->xNbElementUV = xNbElementUV;
    p_stLocalElement->xNbUVStages = xNbUVStages;
    p_stLocalElement->xNbFaces = xNbFaces;
    p_stLocalElement->xNumberOfIndexsUsed = 0;
    p_stLocalElement->d_stListOfIndexUsedByThisElement = NULL;
    p_stLocalElement->xIndexOfParallelBox = -1;
    p_stLocalElement->bVisibleInPortal = 1;
    p_stLocalElement->xUnknown32 = 0;
    p_stLocalElement->lUnknown4C = -1;
    return p_stLocalElement;
}

void GEO_vCreateElementSpheres(
    ACP_tdxHandleOfObject   hObject,
    ACP_tdxHandleOfElement *p_hElement,
    ACP_tdxIndex            xNbSpheres)
{
    ACP_tdxIndex xElementToBuild;

    for (xElementToBuild = 0;
         xElementToBuild < hObject->xNbElements;
         xElementToBuild++)
        if (hObject->d_xListOfElementsTypes[xElementToBuild] == GEO_C_xElementNULL)
            break;
    if (xElementToBuild == hObject->xNbElements)
        return;
    hObject->d_xListOfElementsTypes[xElementToBuild] = GEO_C_xElementSpheres;
    *p_hElement = xElementToBuild;
    hObject->d_stListOfElements[xElementToBuild] = GEO_p_stAllocElementSpheres(xNbSpheres);
}

void GEO_vSetCenterPointOfIndexedSphere(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfSphere, ACP_tdxIndex xIndexOfPoint)
{
    char* pc;
    int iIndex;

    pc = (char*)(*(struct GEO_tdstElementSpheres_***)&hObject->d_stListOfElements)[hElement]->d_stListOfSpheres;
    pc = pc + 8;
    ((short*)pc)[iIndex = (int)xNumberOfSphere * 6] = xIndexOfPoint;
}

void GEO_vSetRadiusOfIndexedSphere(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfSphere, float xRadius)
{
    (*(struct GEO_tdstElementSpheres_***)&hObject->d_stListOfElements)[hElement]->d_stListOfSpheres[xNumberOfSphere].xRadius = xRadius;
}

void GEO_vSetVisualMaterialOfIndexedSphere(struct GEO_tdstGeometricObject_* hObject, short hElement, short xNumberOfSphere, struct GLI_tdstMaterial_* hVisualMaterial)
{
    char* pc;
    int iIndex;

    pc = (char*)(*(struct GEO_tdstElementSpheres_***)&hObject->d_stListOfElements)[hElement]->d_stListOfSpheres;
    pc = pc + 4;
    ((struct GLI_tdstMaterial_**)pc)[iIndex = (int)xNumberOfSphere * 3] = hVisualMaterial;
}

void GEO_vCreateElementCones(
    ACP_tdxHandleOfObject   hObject,
    ACP_tdxHandleOfElement *p_hElement,
    ACP_tdxIndex            xNbCones)
{
    ACP_tdxIndex xElementToBuild;

    for (xElementToBuild = 0;
         xElementToBuild < hObject->xNbElements;
         xElementToBuild++)
        if (hObject->d_xListOfElementsTypes[xElementToBuild] == GEO_C_xElementNULL)
            break;
    if (xElementToBuild == hObject->xNbElements)
        return;
    hObject->d_xListOfElementsTypes[xElementToBuild] = GEO_C_xElementCones;
    *p_hElement = xElementToBuild;

    hObject->d_stListOfElements[xElementToBuild] = GEO_p_stAllocElementSpheres(xNbCones);
}

struct GEO_tdstElementSpheres_ *GEO_p_stAllocElementSpheres(ACP_tdxIndex xNbSpheres)
{
    struct GEO_tdstElementSpheres_ *p_stLocalElement;

    GEO_M_CPAMalloc(p_stLocalElement, struct GEO_tdstElementSpheres_ *,
        sizeof(struct GEO_tdstElementSpheres_), E_uwGEONotEnoughtMemory);

    GEO_M_CPAMalloc(p_stLocalElement->d_stListOfSpheres, struct GEO_tdstIndexedSphere_ *,
        sizeof(struct GEO_tdstIndexedSphere_) * xNbSpheres, E_uwGEONotEnoughtMemory);

    p_stLocalElement->xNbSpheres = xNbSpheres;
    p_stLocalElement->xIndexOfParallelBox = GEO_C_xNoParallelBox;

    return p_stLocalElement;
}

void GEO_vSetPointsOfIndexedCone(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfCone, ACP_tdxIndex xTopPoint, ACP_tdxIndex xBasePoint)
{
    ((short *)((char *)(*(struct GEO_tdstElementCones_***)&hObject->d_stListOfElements)[hElement]->d_stListOfCones))[xNumberOfCone * 6] = xTopPoint;
    ((short *)((char *)(*(struct GEO_tdstElementCones_***)&hObject->d_stListOfElements)[hElement]->d_stListOfCones + 2))[xNumberOfCone * 6] = xBasePoint;
}

void GEO_vSetRadiusOfIndexedCone(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfCone, float xRadius)
{
    char* pc;
    int iIndex;

    pc = (char*)(*(struct GEO_tdstElementCones_***)&hObject->d_stListOfElements)[hElement]->d_stListOfCones;
    pc = pc + 4;
    ((float*)pc)[iIndex = (int)xNumberOfCone * 3] = xRadius;
}

void GEO_vSetVisualMaterialOfIndexedCone(struct GEO_tdstGeometricObject_* hObject, short hElement, short xNumberOfCone, struct GLI_tdstMaterial_* hVisualMaterial)
{
    char* pc;
    int iIndex;

    pc = (char*)(*(struct GEO_tdstElementCones_***)&hObject->d_stListOfElements)[hElement]->d_stListOfCones;
    pc = pc + 8;
    ((struct GLI_tdstMaterial_**)pc)[iIndex = (int)xNumberOfCone * 3] = hVisualMaterial;
}

struct GEO_tdstElementAlignedBoxes_ *GEO_p_stAllocElementAlignedBoxes(ACP_tdxIndex xNbAlignedBoxes)
{
    struct GEO_tdstElementAlignedBoxes_ *p_stLocalElement;

    GEO_M_CPAMalloc(p_stLocalElement, struct GEO_tdstElementAlignedBoxes_ *,
        sizeof(struct GEO_tdstElementAlignedBoxes_), E_uwGEONotEnoughtMemory);

    GEO_M_CPAMalloc(p_stLocalElement->d_stListOfAlignedBoxes, struct GEO_tdstIndexedAlignedBox_ *,
        sizeof(struct GEO_tdstIndexedAlignedBox_) * xNbAlignedBoxes, E_uwGEONotEnoughtMemory);

    p_stLocalElement->xNbAlignedBoxes = xNbAlignedBoxes;
    p_stLocalElement->xIndexOfParallelBox = GEO_C_xNoParallelBox;

    return p_stLocalElement;
}
