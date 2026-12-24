#include <stddef.h>
#include <string.h>
#include "MTH.h"
#include "AI.h"
#include "acp_base.h"
#include "HDL.h"
#include "GEO.h"
#include "GLD.h"
#include "GLI.h"
#include "MAT.h"
#include "HMU.h"
#include "LDR/Specif/u_memory.h"

struct GEO_tdstGeometricObject_* GEO_hAllocTMPGeometricObject(short xNbPoints, short xNbElements)
{
    struct GEO_tdstGeometricObject_* p_stLocalObject;

    p_stLocalObject = (struct GEO_tdstGeometricObject_*)HMU_fn_p_vMalloc(sizeof(struct GEO_tdstGeometricObject_), 1);
    p_stLocalObject->xNbElements = xNbElements;
    p_stLocalObject->xNbPoints = xNbPoints;
    p_stLocalObject->d_xListOfElementsTypes = (short*)HMU_fn_p_vMalloc(xNbElements * sizeof(short), 1);
    p_stLocalObject->d_stListOfElements = (void**)HMU_fn_p_vMalloc(xNbElements * sizeof(void*), 1);
    p_stLocalObject->d_stListOfPoints = (struct MTH3D_tdstVector_*)HMU_fn_p_vMalloc(xNbPoints * sizeof(struct MTH3D_tdstVector_), 1);
    memset(p_stLocalObject->d_stListOfPoints, 0, xNbPoints * sizeof(struct MTH3D_tdstVector_));
    p_stLocalObject->d_stListOfPointsNormals = (struct MTH3D_tdstVector_*)HMU_fn_p_vMalloc(xNbPoints * sizeof(struct MTH3D_tdstVector_), 1);
    memset(p_stLocalObject->d_stListOfPointsNormals, 0, xNbPoints * sizeof(struct MTH3D_tdstVector_));
    p_stLocalObject->d_dfVertexTransparency = 0;
    p_stLocalObject->d_stListOfEdges = NULL;
    p_stLocalObject->ucUnknown0C = 0;
    p_stLocalObject->ucUnknown0D = 0;
    p_stLocalObject->bIsStatic = 0;
    return p_stLocalObject;
}

void GEO_vCreateTMPGeometricObject(struct GEO_tdstGeometricObject_** p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    *p_hObject = GEO_hAllocTMPGeometricObject(xNbPoints, xNbElements);
    GEO_vInitGeometricObject(*p_hObject, xNbPoints, xNbElements);
    (*p_hObject)->xNbEdges = 0;
}

struct GEO_tdstGeometricObject_* FUN_004fda40(short xNbPoints, short xNbElements, short xNbEdges);

struct GEO_tdstGeometricObject_* FUN_004fda40(short xNbPoints, short xNbElements, short xNbEdges)
{
    struct GEO_tdstGeometricObject_* p_stLocalObject;

    p_stLocalObject = GEO_hAllocTMPGeometricObject(xNbPoints, xNbElements);
    p_stLocalObject->d_stListOfEdges = (struct GEO_tdstEdge_*)HMU_fn_p_vMalloc(xNbEdges * sizeof(struct GEO_tdstEdge_), 1);
    return p_stLocalObject;
}

void GEO_vCreateTMPGeometricObjectWithEdges(struct GEO_tdstGeometricObject_** p_hObject, short xNbPoints, short xNbElements, short xNbEdges)
{
    *p_hObject = FUN_004fda40(xNbPoints, xNbElements, xNbEdges);
    GEO_vInitGeometricObject(*p_hObject, xNbPoints, xNbElements);
    (*p_hObject)->xNbEdges = xNbEdges;
}

ACP_tdxBool GEO_bIsLookAt(struct GEO_tdstGeometricObject_* p_stObj)
{
    return p_stObj->ulType;
}
