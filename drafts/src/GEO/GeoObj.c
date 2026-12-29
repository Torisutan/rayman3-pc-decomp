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

void GEO_xComputeObjectNormals(struct GEO_tdstGeometricObject_ *p_stObj)
{
    struct MTH3D_tdstVector_ *p_stVertex, *p_stLastVertex, stNormalResult;
    struct GEO_tdstTripledIndex_ *p_stITStart, *p_stITLast;
    struct GEO_tdstElementIndexedTriangles_ *p_stLocalElement;
    ACP_tdxIndex      xIndex, xTriangleIndex;

    if (p_stObj->xNbPoints == 0)
        return;

    if (p_stObj->d_stListOfPointsNormals == NULL) {
        GEO_M_CPAMalloc(p_stObj->d_stListOfPointsNormals, struct MTH3D_tdstVector_ *,
            sizeof(struct MTH3D_tdstVector_) * p_stObj->xNbPoints, E_uwGEONotEnoughtMemory);
    }

    p_stVertex     = p_stObj->d_stListOfPointsNormals;
    p_stLastVertex = p_stVertex + p_stObj->xNbPoints;
    for (; p_stVertex < p_stLastVertex; p_stVertex++)
        MTH3D_M_vNullVector(p_stVertex);

    for (xIndex = 0; xIndex < p_stObj->xNbElements; xIndex++) {
        if (p_stObj->d_xListOfElementsTypes[xIndex] == GEO_C_xElementIndexedTriangles) {
            p_stLocalElement = ((struct GEO_tdstElementIndexedTriangles_ *)p_stObj->d_stListOfElements[xIndex]);

            p_stITStart = p_stLocalElement->d_stListOfFacesTripled;
            p_stITLast = p_stITStart + p_stLocalElement->xNbFaces;
            for (xTriangleIndex = 0; p_stITStart < p_stITLast; p_stITStart++, xTriangleIndex++) {
                GEO_xComputeNormalWeightedBySurf(&stNormalResult,
                    p_stObj->d_stListOfPoints + p_stITStart->a3_xIndex[0],
                    p_stObj->d_stListOfPoints + p_stITStart->a3_xIndex[1],
                    p_stObj->d_stListOfPoints + p_stITStart->a3_xIndex[2]);
                p_stLocalElement->d_stListOfFacesNormals[xTriangleIndex] = stNormalResult;

                if (!MTH3D_M_bIsNullVector(&stNormalResult)) {
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[0],
                        p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[0], &stNormalResult);
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[1],
                        p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[1], &stNormalResult);
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[2],
                        p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[2], &stNormalResult);
                    MTH3D_M_vNormalizeVector(&p_stLocalElement->d_stListOfFacesNormals[xTriangleIndex],
                        &p_stLocalElement->d_stListOfFacesNormals[xTriangleIndex]);
                }
            }
        }
        else if (p_stObj->d_xListOfElementsTypes[xIndex] == GEO_C_xElementFaceMapDescriptors) {

            struct GEO_tdstElementFaceMapDescriptors_ *p_stEl =
                (struct GEO_tdstElementFaceMapDescriptors_ *)p_stObj->d_stListOfElements[xIndex];
            struct GEO_tdstFaceMapTriangle_ *p_stFMStart = p_stEl->d_stListOfFacesQuadrupled;
            struct GEO_tdstFaceMapTriangle_ *p_stFMLast  = p_stFMStart + p_stEl->xNbFaces;
            for (xTriangleIndex = 0; p_stFMStart < p_stFMLast; p_stFMStart++, xTriangleIndex++) {
                GEO_xComputeNormalWeightedBySurf(&stNormalResult,
                    p_stObj->d_stListOfPoints + p_stFMStart->stFaceTripled.a3_xIndex[0],
                    p_stObj->d_stListOfPoints + p_stFMStart->stFaceTripled.a3_xIndex[1],
                    p_stObj->d_stListOfPoints + p_stFMStart->stFaceTripled.a3_xIndex[2]);
                p_stEl->d_stListOfFacesNormals[xTriangleIndex] = stNormalResult;

                if (!MTH3D_M_bIsNullVector(&stNormalResult)) {
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[0],
                        p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[0], &stNormalResult);
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[1],
                        p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[1], &stNormalResult);
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[2],
                        p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[2], &stNormalResult);
                    MTH3D_M_vNormalizeVector(&p_stEl->d_stListOfFacesNormals[xTriangleIndex],
                        &p_stEl->d_stListOfFacesNormals[xTriangleIndex]);
                }
            }
        }
    }

    p_stVertex     = p_stObj->d_stListOfPointsNormals;
    p_stLastVertex = p_stVertex + p_stObj->xNbPoints;
    for (; p_stVertex < p_stLastVertex; p_stVertex++) {
        if (MTH3D_M_bIsNullVector(p_stVertex))
        {   MTH3D_M_vSetVectorElements(p_stVertex, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);   }
        else
            MTH3D_M_vNormalizeVector(p_stVertex, p_stVertex);
    }
}

void GEO_xComputeIndexUsedByElements(struct GEO_tdstGeometricObject_ *p_stObj)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stLocalElement;
    ACP_tdxIndex  xIndex, xTriangleIndex;
    unsigned long xObjIndex, xIndexCounter;
    unsigned char aDEF_ulCountBuffer[(C_lMaxVertexPerObject + 7) >> 3];

    if (p_stObj->xNbPoints > C_lMaxVertexPerObject)
    {
        char szText[200];

        sprintf(szText, "(GEO_xComputeIndexUsedByElements) Too much points in object : %d (C_lMaxVertexPerObject = %d)\n", p_stObj->xNbPoints, C_lMaxVertexPerObject);
        Erm_fn_iMessageBox(szText, "Info", 0);
    }

    for (xIndex = 0; xIndex < p_stObj->xNbElements; xIndex++) {
        if (p_stObj->d_xListOfElementsTypes[xIndex] == GEO_C_xElementIndexedTriangles) {
            p_stLocalElement = (struct GEO_tdstElementIndexedTriangles_ *)p_stObj->d_stListOfElements[xIndex];

            memset(aDEF_ulCountBuffer, 0, ((p_stObj->xNbPoints + 7) >> 3));

            for (xTriangleIndex = 0; xTriangleIndex < p_stLocalElement->xNbFaces; xTriangleIndex++) {
                xObjIndex = p_stLocalElement->d_stListOfFacesTripled[xTriangleIndex].a3_xIndex[0];
                aDEF_ulCountBuffer[xObjIndex >> 3] |= (unsigned char)(1 << (xObjIndex & 7));
                xObjIndex = p_stLocalElement->d_stListOfFacesTripled[xTriangleIndex].a3_xIndex[1];
                aDEF_ulCountBuffer[xObjIndex >> 3] |= (unsigned char)(1 << (xObjIndex & 7));
                xObjIndex = p_stLocalElement->d_stListOfFacesTripled[xTriangleIndex].a3_xIndex[2];
                aDEF_ulCountBuffer[xObjIndex >> 3] |= (unsigned char)(1 << (xObjIndex & 7));
            }

            p_stLocalElement->xNumberOfIndexsUsed = 0;
            for (xObjIndex = 0; xObjIndex < (((unsigned long)p_stObj->xNbPoints) + 7) >> 3; xObjIndex++) {
                if (aDEF_ulCountBuffer[xObjIndex] & 0x01) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x02) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x04) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x08) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x10) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x20) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x40) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x80) p_stLocalElement->xNumberOfIndexsUsed++;
            }

            p_stLocalElement->d_stListOfIndexUsedByThisElement = (ACP_tdxIndex *)HMU_fn_p_vMalloc(sizeof(ACP_tdxIndex) * p_stLocalElement->xNumberOfIndexsUsed, 0);

            xIndexCounter = 0;
            for (xObjIndex = 0; xObjIndex < (((unsigned long)p_stObj->xNbPoints) + 7) >> 3; xObjIndex++) {
                if (aDEF_ulCountBuffer[xObjIndex] & 0x01) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 0);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x02) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 1);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x04) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 2);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x08) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 3);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x10) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 4);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x20) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 5);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x40) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 6);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x80) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 7);
            }
        }
    }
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
    p_stObjectToCreate->d_dfVertexTransparency = NULL;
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

#include "GLI/material.h"
ACP_tdxBool GLI_xGetMultiTextureScrolling(ACP_tdxHandleOfMaterial, long, MTH_tdxReal *, MTH_tdxReal *);
struct MTH2D_tdstMatrix_
{
    struct MTH2D_tdstVector_ stCol_0;
    struct MTH2D_tdstVector_ stCol_1;
};
#define MTH2D_M_vMulScalarVector( VectDest, a, VectA)                   \
        {       (VectDest)->xX = MTH_M_xMul((a), (VectA)->xX);          \
                (VectDest)->xY = MTH_M_xMul((a), (VectA)->xY); }
#define MTH2D_M_vDivScalarVector( VectDest, VectA, a)                   \
        {       (VectDest)->xX = MTH_M_xDiv((VectA)->xX, (a));          \
                (VectDest)->xY = MTH_M_xDiv((VectA)->xY, (a)); }
#define MTH2D_M_vDivScalarMatrix(MatDest, MatA, a)                              \
                {       MTH2D_M_vDivScalarVector( &((MatDest)->stCol_0),        \
                                        &((MatA)->stCol_0), (a));               \
                        MTH2D_M_vDivScalarVector( &((MatDest)->stCol_1),        \
                                                  &((MatA)->stCol_1), (a)); }
#define MTH2D_M_xDetMatrix(MatA)                                        \
                MTH_M_xSub(                                             \
                MTH_M_xMul( (MatA)->stCol_0.xX, (MatA)->stCol_1.xY ),   \
                MTH_M_xMul( (MatA)->stCol_0.xY, (MatA)->stCol_1.xX ))
#define MTH2D_M_vInverMatrix(MatDest, MatA)                                             \
        {                                                                               \
            struct MTH2D_tdstMatrix_ MatTmp;                                                    \
            MTH_tdxReal det;                                                            \
            MatTmp.stCol_0.xX = (MatA)->stCol_1.xY;                                     \
            MatTmp.stCol_0.xY = MTH_M_xNeg( (MatA)->stCol_0.xY );                       \
            MatTmp.stCol_1.xX = MTH_M_xNeg( (MatA)->stCol_1.xX );                       \
            MatTmp.stCol_1.xY = (MatA)->stCol_0.xX;                                     \
            det=MTH2D_M_xDetMatrix( MatA );                                             \
            MTH2D_M_vDivScalarMatrix(MatDest, &(MatTmp), det );                         \
            }
#define MTH2D_M_vMulMatrixVectorWithoutBuffer( VectDest, MatA, VectA)           \
        {     (VectDest)->xX = MTH_M_xAdd(                                      \
                                MTH_M_xMul( (MatA)->stCol_0.xX, (VectA)->xX),   \
                        MTH_M_xMul( (MatA)->stCol_1.xX, (VectA)->xY));          \
             (VectDest)->xY = MTH_M_xAdd(                                       \
                                MTH_M_xMul( (MatA)->stCol_0.xY, (VectA)->xX),   \
                        MTH_M_xMul( (MatA)->stCol_1.xY, (VectA)->xY)); }
unsigned char GEO_vGetFaceSurfaceSpeed(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElement, ACP_tdxIndex xFace, struct MTH3D_tdstVector_* p_vSpeed, int lMTIndex)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;
    struct MTH3D_tdstVector_ *p_vA, *p_vB, *p_vC;
    struct ACP_tdst2DUVValues_ *p_uvA, *p_uvB, *p_uvC;
    int bScrollMode;
    MTH_tdxReal xUSpeed, xVSpeed;
    MTH_tdxReal xNewU, xNewV;
    struct MTH2D_tdstVector_ vNewUV;
    struct GEO_tdstTripledIndex_ *p_stTripled;
    struct MTH3D_tdstVector_ vAB, vAC, vUV;

    MTH3D_M_vNullVector(p_vSpeed);
    if (hObject->d_xListOfElementsTypes[xElement] != 1)
        return FALSE;
    p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    if (lMTIndex == -1)
    {
        GLI_xGetMaterialTextureScrollingCoef(p_stElement->hVisualMaterial, 0, &bScrollMode, &xUSpeed, &xVSpeed);
        if (!bScrollMode)
            return FALSE;
    }
    else
    {
        GLI_xGetMultiTextureScrolling(p_stElement->hVisualMaterial, lMTIndex, &xUSpeed, &xVSpeed);
        bScrollMode = 1;
    }
    xUSpeed = MTH_M_xNeg(xUSpeed) * 60.0f;
    xVSpeed = MTH_M_xNeg(xVSpeed) * 60.0f;
    p_stTripled = p_stElement->d_stListOfFacesTripled + xFace;
    p_vA = hObject->d_stListOfPoints + p_stTripled->a3_xIndex[0];
    p_vB = hObject->d_stListOfPoints + p_stTripled->a3_xIndex[1];
    p_vC = hObject->d_stListOfPoints + p_stTripled->a3_xIndex[2];
    p_stTripled = p_stElement->d_stListOfFacesTripledIndexUV + xFace;
    p_uvA = p_stElement->d_stListOfElementUV + p_stTripled->a3_xIndex[0];
    p_uvB = p_stElement->d_stListOfElementUV + p_stTripled->a3_xIndex[1];
    p_uvC = p_stElement->d_stListOfElementUV + p_stTripled->a3_xIndex[2];
    {
        struct MTH2D_tdstMatrix_ stMatUV, stInvMatUV;
        struct MTH2D_tdstVector_ st2AB, st2AC;
        struct MTH2D_tdstVector_ vSpeedUV;

        st2AB.xX = p_uvB->xU - p_uvA->xU;
        st2AB.xY = p_uvB->xV - p_uvA->xV;
        st2AC.xX = p_uvC->xU - p_uvA->xU;
        st2AC.xY = p_uvC->xV - p_uvA->xV;
        stMatUV.stCol_0 = st2AB;
        stMatUV.stCol_1 = st2AC;
        MTH2D_M_vInverMatrix(&stInvMatUV, &stMatUV);
        vSpeedUV.xX = xUSpeed;
        vSpeedUV.xY = xVSpeed;
        MTH2D_M_vMulMatrixVectorWithoutBuffer(&vNewUV, &stInvMatUV, &vSpeedUV);
    }
    {
        struct MTH3D_tdstMatrix_ stMatrix;
        struct MTH3D_tdstVector_ vAB, vAC, vUV;

        MTH3D_M_vSetVectorElements(&vUV, vNewUV.xX, vNewUV.xY, MTH_C_ZERO);
        MTH3D_M_vSubVector(&vAB, p_vB, p_vA);
        MTH3D_M_vSubVector(&vAC, p_vC, p_vA);
        MTH3D_M_vCopyVector(&stMatrix.stCol_0, &vAB);
        MTH3D_M_vCopyVector(&stMatrix.stCol_1, &vAC);
        MTH3D_M_vNullVector(&stMatrix.stCol_2);
        MTH3D_M_vMulMatrixVector(p_vSpeed, &stMatrix, &vUV);
    }
    return TRUE;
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

ACP_tdxHandleOfMaterial FUN_004fdaf0(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElement, ACP_tdxIndex xIndex)
{
    ACP_tdxHandleOfMaterial hMaterial;

    switch (hObject->d_xListOfElementsTypes[xElement])
    {
    case GEO_C_xElementIndexedTriangles:
        return ((struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement])->hVisualMaterial;
    case GEO_C_xElementFaceMapDescriptors:
        GEO_xGetFaceMapDescriptorMaterial(((struct GEO_tdstElementFaceMapDescriptors_ *)hObject->d_stListOfElements[xElement])->d_stListOfFacesQuadrupled[xIndex].hFaceMapDescriptor, &hMaterial);
        return hMaterial;
    case GEO_C_xElementSpheres:
        return ((struct GEO_tdstElementSpheres_ *)hObject->d_stListOfElements[xElement])->d_stListOfSpheres[xIndex].hVisualMaterial;
    case GEO_C_xElementAlignedBoxes:
        return ((struct GEO_tdstElementAlignedBoxes_ *)hObject->d_stListOfElements[xElement])->d_stListOfAlignedBoxes[xIndex].hVisualMaterial;
    }
    return NULL;
}
