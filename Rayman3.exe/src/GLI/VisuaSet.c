#include "GLI.h"
#include "SPO.h"
#include "MAT.h"
#include "ISI/ISI.h"
#include "MTH.h"
#include <stddef.h>

#include "TMP.h"

ACP_tdxIndex ISI_fn_xGetNbLOD(ACP_tdxHandleToRadiosity hRLI);
void GLI_xSetRLIForNextObjectToDraw(struct ISI_tdstColor_ *p_ListOfRLI, struct GEO_tdstGeometricObject_ *p_stObj);
void FUN_00492940(void *p_vValue);
void GLI_xSendObjectToViewportWithLightsFlag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, int lDrawModeMask, unsigned int ulSuperObjectFlag);

struct GEO_tdstVisualSet_* GLI_p_stCreateTMPVisualSet(long lNbLOD)
{
    struct GEO_tdstVisualSet_ *p_stLocalVS;
    ACP_tdxIndex xLodCounter;

    p_stLocalVS = (struct GEO_tdstVisualSet_ *)TMP_M_p_Malloc(sizeof(struct GEO_tdstVisualSet_));
    if (p_stLocalVS == NULL) return(NULL);

    p_stLocalVS->lNumberOfRLI = 0;
    p_stLocalVS->d_hRLI = NULL;

    p_stLocalVS->d_xThresholdsTable = (MTH_tdxReal *)TMP_M_p_Malloc(sizeof(MTH_tdxReal) * lNbLOD);
    if (p_stLocalVS->d_xThresholdsTable == NULL) return(NULL);

    p_stLocalVS->d_p_stLodDefinitions = (union GEO_tduVSObject_ *)TMP_M_p_Malloc(sizeof(union GEO_tduVSObject_) * lNbLOD);
    if (p_stLocalVS->d_p_stLodDefinitions == NULL) return(NULL);

    p_stLocalVS->xNbLodDefinitions = lNbLOD;

    for (xLodCounter = 0;
    xLodCounter < lNbLOD;
    xLodCounter ++)
    {
      p_stLocalVS->d_xThresholdsTable[xLodCounter] = 0.0;
      p_stLocalVS->d_p_stLodDefinitions[xLodCounter].p_stGeometricObject = NULL;
    }

    p_stLocalVS->xType = 0;

    return (p_stLocalVS);
}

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

int GLI_lGetVisualSetNumbertOfLOD(struct GEO_tdstVisualSet_* p_stVisualSet)
{
    return p_stVisualSet->xNbLodDefinitions;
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

void GLI_lSendVisualSetToViewportWithRLI2(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, struct MTH3D_tdstVector_ *p_xCenter, int lDrawModeMask, ACP_tdxHandleToRadiosity hISI)
{
    struct MTH3D_tdstVector_ stVector;
    float xDistance;
    short xLOD;

    GLI_xSetRLIForNextObjectToDraw(NULL, NULL);
    FUN_00492940(NULL);
    if (p_stVisualSet->xNbLodDefinitions == 1 &&
        (GLI_BIG_GLOBALS->xFogIsOn == 0 ||
         (GLI_BIG_GLOBALS->p_stActiveFog != NULL && GLI_BIG_GLOBALS->p_stActiveFog->xInfinite >= 50000.0f)))
        xLOD = 0;
    else
    {
        MAT_fn_vApplyOnVertex(&stVector, g_p_stCurrentMatrix, p_xCenter);
        MAT_fn_vApplyOnVertex(&stVector, &((struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD)->p_stCam->stMatrix, &stVector);
        xDistance = MTH3D_M_xNormVector(&stVector);
        if (GLI_BIG_GLOBALS->xFogIsOn != 0 && GLI_BIG_GLOBALS->p_stActiveFog != NULL &&
            xDistance >= GLI_BIG_GLOBALS->p_stActiveFog->xInfinite)
            return;
        for (xLOD = 0; xLOD < p_stVisualSet->xNbLodDefinitions - 1; xLOD++)
        {
            if (p_stVisualSet->d_xThresholdsTable[xLOD + 1] > xDistance)
                break;
        }
    }
    if ((hISI != NULL) && (xLOD <= ISI_fn_xGetNbLOD(hISI)))
    {
        GLI_xSetRLIForNextObjectToDraw(ISI_fn_dGetVertexRLILOD(hISI, xLOD), p_stVisualSet->d_p_stLodDefinitions[xLOD].p_stGeometricObject);
        FUN_00492940((void *)ISI_fn_dGetVertexRLILODLightMapU(hISI, xLOD));
    }
    if (p_stVisualSet->d_p_stLodDefinitions[xLOD].p_stGeometricObject != NULL)
        GLI_xSendObjectToViewportWithLights(p_stVpt, p_stVisualSet->d_p_stLodDefinitions[xLOD].p_stGeometricObject, lDrawModeMask);
}

void GLI_lSendVisualSetToViewportWithRLI2Flag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, struct MTH3D_tdstVector_ *p_xCenter, int lDrawModeMask, ACP_tdxHandleToRadiosity hISI, unsigned int ulSuperObjectFlag)
{
    struct MTH3D_tdstVector_ stVector;
    float xDistance;
    short xLOD;

    GLI_xSetRLIForNextObjectToDraw(NULL, NULL);
    FUN_00492940(NULL);
    if (p_stVisualSet->xNbLodDefinitions == 1 &&
        (GLI_BIG_GLOBALS->xFogIsOn == 0 ||
         (GLI_BIG_GLOBALS->p_stActiveFog != NULL && GLI_BIG_GLOBALS->p_stActiveFog->xInfinite >= 50000.0f)))
        xLOD = 0;
    else
    {
        MAT_fn_vApplyOnVertex(&stVector, g_p_stCurrentMatrix, p_xCenter);
        MAT_fn_vApplyOnVertex(&stVector, &((struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD)->p_stCam->stMatrix, &stVector);
        xDistance = MTH3D_M_xNormVector(&stVector);
        if (GLI_BIG_GLOBALS->xFogIsOn != 0 && GLI_BIG_GLOBALS->p_stActiveFog != NULL &&
            xDistance >= GLI_BIG_GLOBALS->p_stActiveFog->xInfinite)
            return;
        for (xLOD = 0; xLOD < p_stVisualSet->xNbLodDefinitions - 1; xLOD++)
        {
            if (p_stVisualSet->d_xThresholdsTable[xLOD + 1] > xDistance)
                break;
        }
    }
    if ((hISI != NULL) && (xLOD <= ISI_fn_xGetNbLOD(hISI)))
    {
        GLI_xSetRLIForNextObjectToDraw(ISI_fn_dGetVertexRLILOD(hISI, xLOD), p_stVisualSet->d_p_stLodDefinitions[xLOD].p_stGeometricObject);
        FUN_00492940((void *)ISI_fn_dGetVertexRLILODLightMapU(hISI, xLOD));
    }
    if (p_stVisualSet->d_p_stLodDefinitions[xLOD].p_stGeometricObject != NULL)
        GLI_xSendObjectToViewportWithLightsFlag(p_stVpt, p_stVisualSet->d_p_stLodDefinitions[xLOD].p_stGeometricObject, lDrawModeMask, ulSuperObjectFlag);
}

void GLI_lSendVisualSetToViewportBV2(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, struct MTH3D_tdstVector_ *p_xCenter, float xRadiusOfSphere, int lDrawModeMask)
{
    struct MTH3D_tdstVector_ stVector;
    float xDistance;
    long xLOD;

    GLI_xSetRLIForNextObjectToDraw(NULL, NULL);
    FUN_00492940(NULL);
    if (p_stVisualSet->xNbLodDefinitions == 1 &&
        (GLI_BIG_GLOBALS->xFogIsOn == 0 ||
         (GLI_BIG_GLOBALS->p_stActiveFog != NULL && GLI_BIG_GLOBALS->p_stActiveFog->xInfinite >= 50000.0f)))
        xLOD = 0;
    else
    {
        MAT_fn_vApplyOnVertex(&stVector, g_p_stCurrentMatrix, p_xCenter);
        MAT_fn_vApplyOnVertex(&stVector, &((struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD)->p_stCam->stMatrix, &stVector);
        xDistance = MTH3D_M_xNormVector(&stVector);
        if (GLI_BIG_GLOBALS->xFogIsOn != 0 && GLI_BIG_GLOBALS->p_stActiveFog != NULL &&
            xDistance >= GLI_BIG_GLOBALS->p_stActiveFog->xInfinite)
            return;
        for (xLOD = 0; xLOD < p_stVisualSet->xNbLodDefinitions - 1; xLOD++)
        {
            if (p_stVisualSet->d_xThresholdsTable[xLOD + 1] > xDistance)
                break;
        }
    }
    if (p_stVisualSet->d_p_stLodDefinitions[xLOD].p_stGeometricObject != NULL)
        GLI_xSendObjectToViewportWithLights(p_stVpt, p_stVisualSet->d_p_stLodDefinitions[xLOD].p_stGeometricObject, lDrawModeMask);
}

void GLI_lSendVisualSetToViewport2(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, struct MTH3D_tdstVector_ *p_xCenter, int lDrawModeMask)
{
    struct MTH3D_tdstVector_ stVector;
    float xDistance;
    long xLOD;

    if (p_stVisualSet->xType == 0)
    {
        MAT_fn_vApplyOnVertex(&stVector, g_p_stCurrentMatrix, p_xCenter);
        xDistance = MTH3D_M_xNormVector(&stVector);
        GLI_xSetRLIForNextObjectToDraw(NULL, NULL);
        FUN_00492940(NULL);
        for (xLOD = 0; xLOD < p_stVisualSet->xNbLodDefinitions - 1; xLOD++)
        {
            if (p_stVisualSet->d_xThresholdsTable[xLOD + 1] > xDistance)
                break;
        }
        if (p_stVisualSet->d_p_stLodDefinitions[xLOD].p_stGeometricObject != NULL)
            GLI_xSendObjectToViewportWithLights(p_stVpt, p_stVisualSet->d_p_stLodDefinitions[xLOD].p_stGeometricObject, lDrawModeMask);
    }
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
