#include <stddef.h>
#include "AI.h"
#include "GEO.h"
#include "HMU.h"
#include "MOR.h"
#include "PO.h"
#include "GLI/Specif/VisuS_st.h"

void MOR_fn_vDeleteGeometricObject(ACP_tdxHandleOfObject *_ppGeometricObject)
{
    struct GEO_tdstGeometricObject_ **ppGeo = (struct GEO_tdstGeometricObject_ **)_ppGeometricObject;
    struct GEO_tdstGeometricObject_  *pGeo  = *ppGeo;
    long i;

    pGeo->d_stListOfEdgesDI = NULL;
    pGeo->xNbEdgesDI = 0;
    GLI_DRV_vFreeVertexBuffersForElementsInObject(pGeo, 0);

    for (i = 0; i < pGeo->xNbElements; i++)
    {
        switch (pGeo->d_xListOfElementsTypes[i])
        {
        case GEO_C_xElementPoints:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementLines:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementFaceMapDescriptors:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementSprites:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementSpheres:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementAlignedBoxes:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementCones:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementTMeshes:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementIndexedTriangles:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case 12:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case 13:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        }
    }

    HMU_fn_vFree((void **)&pGeo->d_stListOfPoints, 1);
    HMU_fn_vFree((void **)&pGeo->d_stListOfPointsNormals, 1);
    HMU_fn_vFree((void **)&pGeo->d_xListOfElementsTypes, 1);
    HMU_fn_vFree((void **)&pGeo->d_stListOfElements, 1);
    if (pGeo->xNbEdges)
        HMU_fn_vFree((void **)&pGeo->d_stListOfEdges, 1);
    HMU_fn_vFree((void **)&pGeo, 1);
    *ppGeo = NULL;
}

void MOR_fn_vDeletePhysicalObject(struct PO_tdstPhysicalObject_* _pPhysicalObject)
{
    short i;

    for (i = 0; i < _pPhysicalObject->_hVisualSet->xNbLodDefinitions; i++)
        MOR_fn_vDeleteGeometricObject((struct GEO_tdstGeometricObject_**)&_pPhysicalObject->_hVisualSet->d_p_stLodDefinitions[i]);
    HMU_fn_vFree((void**)&_pPhysicalObject->_hVisualSet->d_xThresholdsTable, 1);
    HMU_fn_vFree((void**)&_pPhysicalObject->_hVisualSet->d_p_stLodDefinitions, 1);
    HMU_fn_vFree((void**)&_pPhysicalObject->_hVisualSet, 1);
    HMU_fn_vFree((void**)&_pPhysicalObject, 1);
}
