#include "GLI.h"
#include "SPO.h"
#include "MAT.h"
#include <stddef.h>

void GLI_vGetVisualSetLOD(struct GEO_tdstVisualSet_* p_stVisualSet, long lNumberOfLodToGet, float* p_xThreshold, struct GEO_tdstGeometricObject_** h_stObject)
{
    if (lNumberOfLodToGet < p_stVisualSet->xNbLodDefinitions)
    {
        if (p_stVisualSet->xType == 0)
        {
            *p_xThreshold = p_stVisualSet->d_xThresholdsTable[lNumberOfLodToGet];
            *h_stObject = p_stVisualSet->d_p_stLodDefinitions[lNumberOfLodToGet].p_stGeometricObject;
        }
        else
        {
            *p_xThreshold = p_stVisualSet->d_xThresholdsTable[lNumberOfLodToGet];
            *h_stObject = p_stVisualSet->d_p_stLodDefinitions[lNumberOfLodToGet].p_stMorphObject->hBaseObject;
        }
    }
}

struct GEO_tdstGeometricObject_* GLI_hGetVisualSetGeometricForADistance(struct GEO_tdstVisualSet_* p_stVSE, float xThreshold)
{
    long i;

    if (p_stVSE->xType == 0)
    {
        for (i = 0; i < p_stVSE->xNbLodDefinitions - 1; i++)
        {
            if (p_stVSE->d_xThresholdsTable[i + 1] > xThreshold)
                break;
        }
        return p_stVSE->d_p_stLodDefinitions[i].p_stGeometricObject;
    }
    return NULL;
}

ACP_tdxHandleToRadiosity GLI_hGetRLI(struct GEO_tdstVisualSet_* hVisualSet, unsigned char ucIndex)
{
    if (ucIndex < hVisualSet->lNumberOfRLI)
        return hVisualSet->d_hRLI[ucIndex];
    return NULL;
}

void* GLI_hComputeBlendRLI(struct GEO_tdstVisualSet_* hVisualSet, unsigned char ucIndex1, unsigned char ucIndex2, short xNumISILOD, float xPercent)
{
    if ((ucIndex1 < hVisualSet->lNumberOfRLI) && (ucIndex2 < hVisualSet->lNumberOfRLI))
        return ISI_hComputeBlendRLI(hVisualSet->d_hRLI[ucIndex1], hVisualSet->d_hRLI[ucIndex2], xNumISILOD, xPercent);
    return NULL;
}
