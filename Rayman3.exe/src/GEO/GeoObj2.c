#include "AI.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"

#define GEO_M_vFaceNormal(_n, _p0, _p1, _p2)                        \
    {                                                                \
        float _xAX = (_p1)->xX - (_p0)->xX;                          \
        float _xAY = (_p1)->xY - (_p0)->xY;                          \
        float _xAZ = (_p1)->xZ - (_p0)->xZ;                          \
        float _xBX = (_p2)->xX - (_p0)->xX;                          \
        float _xBY = (_p2)->xY - (_p0)->xY;                          \
        float _xBZ = (_p2)->xZ - (_p0)->xZ;                          \
        float _xResult;                                              \
        _xResult = _xAY * _xBZ - _xAZ * _xBY;                          \
        (_n)->xX = _xResult;                                         \
        _xResult = _xAZ * _xBX - _xAX * _xBZ;                          \
        (_n)->xY = _xResult;                                         \
        _xResult = _xAX * _xBY - _xAY * _xBX;                          \
        (_n)->xZ = _xResult;                                         \
    }

void GEO_vComputeObjectParallelBox(struct GEO_tdstGeometricObject_* hObject, short xParallelBox)
{
    struct GEO_tdstElementIndexedTriangles_* p_stETIT;
    struct GEO_tdstElementFaceMapDescriptors_* p_stEFMD;
    struct GEO_tdstElementPoints_* p_stEIP;
    struct GEO_tdstElementLines_* p_stEL;
    struct GEO_tdstElementSpheres_* p_stES;
    struct GEO_tdstElementAlignedBoxes_* p_stEAB;
    struct GEO_tdstElementCones_* p_stEC;
    struct GEO_tdstElementSprite_* p_stESt;
    short xIndexElement;
    short xIndexInElement;
    struct MTH3D_tdstVector_* p_stMinPoint;
    struct MTH3D_tdstVector_* p_stMaxPoint;
    struct GEO_tdstParallelBox_* hParallelBox;
    int bInit;

    bInit = 0;
    hParallelBox = GEO_hGetParallelBox(hObject, xParallelBox);
    if (hParallelBox) {
        p_stMinPoint = (struct MTH3D_tdstVector_*)&hParallelBox->stMinPoint;
        p_stMaxPoint = (struct MTH3D_tdstVector_*)&hParallelBox->stMaxPoint;
        for (xIndexElement = 0; xIndexElement < hObject->xNbElements; xIndexElement++) {
            if (GEO_xGetParallelBoxIndexOfElement(hObject, xIndexElement) != xParallelBox)
                continue;
            switch (((short*)hObject->d_xListOfElementsTypes)[xIndexElement]) {
            case 1:
                p_stETIT = ((struct GEO_tdstElementIndexedTriangles_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stETIT->xNbFaces) {
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]].xZ;
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stETIT->xNbFaces; xIndexInElement++) {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[xIndexInElement].a3_xIndex[0]]);
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[xIndexInElement].a3_xIndex[1]]);
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stETIT->d_stListOfFacesTripled[xIndexInElement].a3_xIndex[2]]);
                }
                break;
                    case 2:
                p_stEFMD = ((struct GEO_tdstElementFaceMapDescriptors_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stEFMD->xNbFaces) {
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stEFMD->d_stListOfFacesQuadrupled[0].stFaceTripled.a3_xIndex[0]].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stEFMD->d_stListOfFacesQuadrupled[0].stFaceTripled.a3_xIndex[0]].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stEFMD->d_stListOfFacesQuadrupled[0].stFaceTripled.a3_xIndex[0]].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stEFMD->d_stListOfFacesQuadrupled[0].stFaceTripled.a3_xIndex[0]].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stEFMD->d_stListOfFacesQuadrupled[0].stFaceTripled.a3_xIndex[0]].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stEFMD->d_stListOfFacesQuadrupled[0].stFaceTripled.a3_xIndex[0]].xZ;
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stEFMD->xNbFaces; xIndexInElement++) {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEFMD->d_stListOfFacesQuadrupled[xIndexInElement].stFaceTripled.a3_xIndex[0]]);
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEFMD->d_stListOfFacesQuadrupled[xIndexInElement].stFaceTripled.a3_xIndex[1]]);
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEFMD->d_stListOfFacesQuadrupled[xIndexInElement].stFaceTripled.a3_xIndex[2]]);
                }
                break;
                    case 3:
                p_stESt = ((struct GEO_tdstElementSprite_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stESt->xNbSprites) {
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stESt->d_stListOfSprites[0].xCenterPoint].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stESt->d_stListOfSprites[0].xCenterPoint].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stESt->d_stListOfSprites[0].xCenterPoint].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stESt->d_stListOfSprites[0].xCenterPoint].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stESt->d_stListOfSprites[0].xCenterPoint].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stESt->d_stListOfSprites[0].xCenterPoint].xZ;
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stESt->xNbSprites; xIndexInElement++) {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stESt->d_stListOfSprites[xIndexInElement].xCenterPoint]);
                }
                break;
                    case 5:
                p_stEIP = ((struct GEO_tdstElementPoints_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stEIP->xNbPoints) {
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[((short*)p_stEIP->d_xListOfPointIndex)[0]].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[((short*)p_stEIP->d_xListOfPointIndex)[0]].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[((short*)p_stEIP->d_xListOfPointIndex)[0]].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[((short*)p_stEIP->d_xListOfPointIndex)[0]].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[((short*)p_stEIP->d_xListOfPointIndex)[0]].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[((short*)p_stEIP->d_xListOfPointIndex)[0]].xZ;
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stEIP->xNbPoints; xIndexInElement++) {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[((short*)p_stEIP->d_xListOfPointIndex)[xIndexInElement]]);
                }
                break;
                    case 6:
                p_stEL = ((struct GEO_tdstElementLines_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stEL->xNbLines) {
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stEL->d_stListOfLineIndex[0].a2_xIndex[0]].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stEL->d_stListOfLineIndex[0].a2_xIndex[0]].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stEL->d_stListOfLineIndex[0].a2_xIndex[0]].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stEL->d_stListOfLineIndex[0].a2_xIndex[0]].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stEL->d_stListOfLineIndex[0].a2_xIndex[0]].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stEL->d_stListOfLineIndex[0].a2_xIndex[0]].xZ;
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stEL->xNbLines; xIndexInElement++) {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEL->d_stListOfLineIndex[xIndexInElement].a2_xIndex[0]]);
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEL->d_stListOfLineIndex[xIndexInElement].a2_xIndex[1]]);
                }
                break;
                    case 7:
                p_stES = ((struct GEO_tdstElementSpheres_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stES->xNbSpheres) {
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[0].xCenterPoint].xZ;
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stES->xNbSpheres; xIndexInElement++) {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stES->d_stListOfSpheres[xIndexInElement].xCenterPoint]);
                }
                break;
                    case 8:
                p_stEAB = ((struct GEO_tdstElementAlignedBoxes_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stEAB->xNbAlignedBoxes) {
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint].xZ;
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stEAB->xNbAlignedBoxes; xIndexInElement++) {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[xIndexInElement].xMinPoint]);
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEAB->d_stListOfAlignedBoxes[xIndexInElement].xMaxPoint]);
                }
                break;
                    case 9:
                p_stEC = ((struct GEO_tdstElementCones_**)hObject->d_stListOfElements)[xIndexElement];
                if (!bInit && p_stEC->xNbCones) {
                    *(int*)&p_stMinPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stEC->d_stListOfCones[0].xTopPoint].xX;
                    *(int*)&p_stMinPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stEC->d_stListOfCones[0].xTopPoint].xY;
                    *(int*)&p_stMinPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stEC->d_stListOfCones[0].xTopPoint].xZ;
                    *(int*)&p_stMaxPoint->xX = *(int*)&hObject->d_stListOfPoints[p_stEC->d_stListOfCones[0].xTopPoint].xX;
                    *(int*)&p_stMaxPoint->xY = *(int*)&hObject->d_stListOfPoints[p_stEC->d_stListOfCones[0].xTopPoint].xY;
                    *(int*)&p_stMaxPoint->xZ = *(int*)&hObject->d_stListOfPoints[p_stEC->d_stListOfCones[0].xTopPoint].xZ;
                    bInit = 1;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stEC->xNbCones; xIndexInElement++) {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEC->d_stListOfCones[xIndexInElement].xTopPoint]);
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, &hObject->d_stListOfPoints[p_stEC->d_stListOfCones[xIndexInElement].xBasePoint]);
                }
                break;
            }
        }
    }
}
