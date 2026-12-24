#include "AI.h"
#include "COL.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "GEO.h"

extern unsigned char DAT_005caf2c;

struct GEO_tdstElementSpheres_ *GEO_p_stAllocElementSpheres(ACP_tdxIndex xNbSpheres);
struct GEO_tdstElementAlignedBoxes_ *GEO_p_stAllocElementAlignedBoxes(ACP_tdxIndex xNbAlignedBoxes);

#define COL_ELEMENTTYPE_SPHERES 7

#define COL_ELEMENTTYPE_ALIGNEDBOXES 8

void FUN_00554fc0(void)
{
    if (DAT_005caf2c == C_ucModuleNotInitialized)
        DAT_005caf2c = Erm_fn_ucInitErrMsg();
}

void COL_vGetGameMaterialOfIndexedTriangles(struct COL_tdstCollideObject_* hObject, short hElement, struct GMT_tdstGameMaterial_** p_hMaterial)
{
    *(struct GMT_tdstGameMaterial_**)p_hMaterial = (*(struct COL_tdstElementIndexedTriangles_***)&hObject->d_stListOfElements)[hElement]->hMaterial;
}

void COL_vCreateElementSpheres(
    struct COL_tdstCollideObject_ *hObject,
    ACP_tdxIndex          *p_hElement,
    ACP_tdxIndex           xNbSpheres)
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

struct GMT_tdstGameMaterial_* COL_hGetGameMaterialOfIndexedSphere(struct COL_tdstCollideObject_* hObject, short hElement, short xNumberOfSphere)
{
    char* pc;
    int iIndex;

    pc = (char*)(*(struct COL_tdstElementSpheres_***)&hObject->d_stListOfElements)[hElement]->d_stListOfSpheres;
    pc = pc + 4;
    return ((struct GMT_tdstGameMaterial_**)pc)[iIndex = xNumberOfSphere * 3];
}

short COL_lGetIndexedSphereNbSpheres(struct COL_tdstCollideObject_* _hObject, short hElement)
{
    return (*(struct COL_tdstElementSpheres_***)&_hObject->d_stListOfElements)[hElement]->xNbSpheres;
}

short COL_lGetAlignedBoxNbBoxes(struct COL_tdstCollideObject_* hObject, short hElement)
{
    return *(short *)((char *)(*(struct COL_tdstElementAlignedBoxes_***)&hObject->d_stListOfElements)[hElement] + 4);
}

void COL_vSetRadiusOfIndexedSphere(struct COL_tdstCollideObject_* hObject, short hElement, short xNumberOfSphere, float xRadius)
{
    (*(struct COL_tdstElementSpheres_***)&hObject->d_stListOfElements)[hElement]->d_stListOfSpheres[xNumberOfSphere].xRadius = xRadius;
}

void COL_vCreateElementAlignedBoxes(
    struct COL_tdstCollideObject_ *hObject,
    ACP_tdxIndex          *p_hElement,
    ACP_tdxIndex           xNbAlignedBoxes)
{
    ACP_tdxIndex xElementToBuild;

    for (xElementToBuild = 0;
         xElementToBuild < hObject->xNbElements;
         xElementToBuild++)
        if (hObject->d_xListOfElementsTypes[xElementToBuild] == GEO_C_xElementNULL)
            break;
    if (xElementToBuild == hObject->xNbElements)
        return;
    hObject->d_xListOfElementsTypes[xElementToBuild] = GEO_C_xElementAlignedBoxes;
    *p_hElement = xElementToBuild;
    hObject->d_stListOfElements[xElementToBuild] = GEO_p_stAllocElementAlignedBoxes(xNbAlignedBoxes);
}

void COL_vGetMinMaxPointOfIndexedAlignedBox(struct COL_tdstCollideObject_* hObject, short hElement, short xNumberOfAlignedBox, short* p_xMinPoint, short* p_xMaxPoint)
{
    *p_xMinPoint = (*(struct COL_tdstElementAlignedBoxes_***)&hObject->d_stListOfElements)[hElement]->d_stListOfAlignedBoxes[xNumberOfAlignedBox].xMinPoint;
    *p_xMaxPoint = ((short *)((char *)(*(struct COL_tdstElementAlignedBoxes_***)&hObject->d_stListOfElements)[hElement]->d_stListOfAlignedBoxes + 2))[xNumberOfAlignedBox * 4];
}

struct GMT_tdstGameMaterial_* COL_hGetGameMaterialOfIndexedAlignedBox(struct COL_tdstCollideObject_* hObject, short hElement, short xNumberOfAlignedBox)
{
    char* pc;
    int iIndex;

    pc = (char*)(*(struct COL_tdstElementAlignedBoxes_***)&hObject->d_stListOfElements)[hElement]->d_stListOfAlignedBoxes;
    pc = pc + 4;
    return ((struct GMT_tdstGameMaterial_**)pc)[iIndex = (int)xNumberOfAlignedBox * 2];
}
