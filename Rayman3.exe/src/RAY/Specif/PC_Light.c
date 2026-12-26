#include "GEO.h"
#include "GLI.h"
#include "SPO.h"
#include "SCT.h"
#include "IPO.h"
#include "ISI.h"
#include <stddef.h>
#include "PO.h"
#include "LST.h"

#include "MTH.h"

unsigned char FUN_00504dd0(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, unsigned char _ucIndex);
void ISI_ColGEOToISI(short *psDst, const float *pfSrc, long lCount);
void ISI_ColISIToGEO(float *pfDst, const short *psSrc, long lCount);
static struct GEO_tdstColor_ gs_a_stTabColor[10000];
float *FUN_005874e0(void *_hISI, short _xNumISILOD, short _xNbVertexRLI);
void GLI_xComputeLightForObject(struct GEO_tdstGeometricObject_ *p_stObj, struct GEO_tdstColor_ *Tab_stColor, long bShadows);
void HIE_fn_vPopMatrix (void);
void IPO_fn_vSetRadiosity(struct IPO_tdstInstanciatedPhysicalObject_* _hInstanciatedPhysicalObject, ACP_tdxHandleToRadiosity _hRadiosity);
ACP_tdxHandleToRadiosity ISI_fn_hCreateISI(ACP_tdxIndex xNbLOD);
struct ISI_tdstColor_ *ISI_fn_hCreateISILOD(ACP_tdxHandleToRadiosity hRLI, ACP_tdxIndex xLOD, ACP_tdxIndex xNbVertices);

void RAY_vComputeAllSector(struct HIE_tdstSuperObject_ *p_stSuperObj, long bShadows);

void FUN_0058e6d0(struct GEO_tdstColor_ *p_stColor, float *p_fLightMap, short xNbVertex)
{
    short i;
    float xLum;
    float xInv;

    for (i = 0; i < xNbVertex; i++)
    {
        if (*(unsigned long *)&p_stColor[i].xR & 0x80000000)
            p_stColor[i].xR = 0.0f;
        if (*(unsigned long *)&p_stColor[i].xG & 0x80000000)
            p_stColor[i].xG = 0.0f;
        if (*(unsigned long *)&p_stColor[i].xB & 0x80000000)
            p_stColor[i].xB = 0.0f;
        xLum = (MTH_M_xMax(p_stColor[i].xR, MTH_M_xMax(p_stColor[i].xG, p_stColor[i].xB)) + MTH_M_xMin(p_stColor[i].xR, MTH_M_xMin(p_stColor[i].xG, p_stColor[i].xB))) * 0.5f;
        if (xLum > 1.0f)
        {
            xInv = 1.0f / xLum;
            p_stColor[i].xR *= xInv;
            p_stColor[i].xG *= xInv;
            p_stColor[i].xB *= xInv;
            xLum = (xLum - 1.0f) * 0.5f + 1.0f;
        }
        p_fLightMap[i] = xLum * 0.5f;
    }
}

void FUN_0058e7f0(struct HIE_tdstSuperObject_ *p_stNode, long bLightMap)
{
    void *hVisualSet;
    long lNbLOD;
    short sLOD;
    ACP_tdxIndex xNbVertex;
    ACP_tdxHandleToRadiosity hRLI;
    float xThreshold;
    struct GEO_tdstGeometricObject_ *hObject;
    struct HIE_tdstSuperObject_ *p_stChild;
    struct ISI_tdstColor_ *d_stVertexColor;

    if ((p_stNode->ulTypeOfLinkedObject & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror)) != 0)
    {
        hVisualSet = PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(p_stNode)));
        lNbLOD = GLI_lGetVisualSetNumbertOfLOD(hVisualSet);
        hRLI = IPO_fn_hGetRadiosity(HIE_fn_hGetSuperObjectObject(p_stNode));
        for (sLOD = 0; sLOD < lNbLOD; sLOD++)
        {
            GLI_vGetVisualSetLOD(hVisualSet, sLOD, &xThreshold, &hObject);
            xNbVertex = ISI_fn_xGetNbVertexRLILOD(hRLI, sLOD);
            if (bLightMap && hObject->bUsedForShadowDrawing)
            {
                d_stVertexColor = ISI_fn_dGetVertexRLILOD(hRLI, sLOD);
                ISI_ColISIToGEO(&gs_a_stTabColor[0].xR, (short *)d_stVertexColor, xNbVertex);
                FUN_0058e6d0(gs_a_stTabColor, (float *)ISI_fn_dGetVertexRLILODLightMapU(hRLI, sLOD), xNbVertex);
            }
            d_stVertexColor = ISI_fn_dGetVertexRLILOD(hRLI, sLOD);
            ISI_ColGEOToISI((short *)d_stVertexColor, &gs_a_stTabColor[0].xR, xNbVertex);
        }
        FUN_00504dd0(HIE_fn_hGetSuperObjectObject(p_stNode), 0);
    }
    for (p_stChild = p_stNode->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
        FUN_0058e7f0(p_stChild, bLightMap);
}

void RAY_vComputeAllIPOInSector(struct HIE_tdstSuperObject_ *p_stNode, long bShadows)
{
    void          *hVisualSet;
    long           lNbLOD;
    short          sLOD;
    ACP_tdxIndex   xNbVertex;
    ACP_tdxHandleToRadiosity hRLI;
    float          xThreshold;
    struct GEO_tdstGeometricObject_ *hObject;
    struct HIE_tdstSuperObject_ *p_stChild;
    float         *p_fLightMap;
    ACP_tdxIndex   i;
    struct ISI_tdstColor_ *d_stVertexColor;

    HIE_fn_vPushMatrix(p_stNode);
    if ((p_stNode->ulTypeOfLinkedObject & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror)) != 0)
    {
        hVisualSet = PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(p_stNode)));
        lNbLOD = GLI_lGetVisualSetNumbertOfLOD(hVisualSet);
        hRLI = IPO_fn_hGetRadiosity(HIE_fn_hGetSuperObjectObject(p_stNode));
        if (hRLI == NULL)
        {
            hRLI = ISI_fn_hCreateISI((ACP_tdxIndex)lNbLOD);
            for (sLOD = 0; sLOD < lNbLOD; sLOD++)
            {
                GLI_vGetVisualSetLOD(hVisualSet, sLOD, &xThreshold, &hObject);
                ISI_fn_hCreateISILOD(hRLI, sLOD, hObject->xNbPoints);
                FUN_005874e0(hRLI, sLOD, hObject->xNbPoints);
            }
            IPO_fn_vSetRadiosity(HIE_fn_hGetSuperObjectObject(p_stNode), hRLI);
        }

        for (sLOD = 0; sLOD < lNbLOD; sLOD++)
        {
            GLI_vGetVisualSetLOD(hVisualSet, sLOD, &xThreshold, &hObject);
            GLI_xComputeLightForObject(hObject, gs_a_stTabColor, bShadows);
            xNbVertex = ISI_fn_xGetNbVertexRLILOD(hRLI, sLOD);
            p_fLightMap = (float *)ISI_fn_dGetVertexRLILODLightMapU(hRLI, sLOD);
            for (i = 0; i < xNbVertex; i++)
                p_fLightMap[i] = 0.5f;
            d_stVertexColor = ISI_fn_dGetVertexRLILOD(hRLI, sLOD);
            ISI_ColGEOToISI((short *)d_stVertexColor, &gs_a_stTabColor[0].xR, xNbVertex);
        }
        FUN_00504dd0(HIE_fn_hGetSuperObjectObject(p_stNode), 0);
    }
    for (p_stChild = p_stNode->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
        RAY_vComputeAllIPOInSector(p_stChild, bShadows);
    HIE_fn_vPopMatrix();
}

void RAY_vComputeAllSectorRec(struct HIE_tdstSuperObject_ *p_stSuperObj, long bShadows)
{
    struct SECT_tdstListOfStaticLights_* hStaticLightsElement;
    struct GLI_tdstLight_ *hLight;
    struct HIE_tdstSuperObject_ *p_stChild;
    ACP_tdxIndex xNbLights;
    ACP_tdxIndex i;

    HIE_fn_vPushMatrix(p_stSuperObj);
    if (HIE_fn_ulGetSuperObjectType(p_stSuperObj) == HIE_C_ulSector)
    {
        GLI_vClearListOfLightInViewport(NULL);
        xNbLights = (ACP_tdxIndex)LST2_M_StaticGetNumberOfElements(&((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(p_stSuperObj))->stListOfStaticLights);
        hStaticLightsElement = LST2_M_StaticGetFirstElement(&((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(p_stSuperObj))->stListOfStaticLights);
        for (i = 0; i < xNbLights; i++)
        {
            hLight = hStaticLightsElement->hStaticLights;
            if ((GLI_ucGetObjectLighted(hLight) & 1) != 0)
                GLI_vAddLightToViewport(NULL, hLight);
            hStaticLightsElement = LST2_M_StaticGetNextElement(hStaticLightsElement);
        }
        for (p_stChild = p_stSuperObj->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
        {
            RAY_vComputeAllIPOInSector(p_stChild, bShadows);
            FUN_0058e7f0(p_stChild, 1);
        }
    }
    else
    {
        for (p_stChild = p_stSuperObj->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
            RAY_vComputeAllSector(p_stChild, bShadows);
    }
    HIE_fn_vPopMatrix();
}

void RAY_vComputeAllSector(struct HIE_tdstSuperObject_ *p_stSuperObj, long bShadows)
{
    HIE_fn_bLoadIdentity();
    HIE_fn_vInvalidateAllGlobalMatrices();
    GLI_vResetTableOfActiveLightsForChar(1);
    RAY_vComputeAllSectorRec(p_stSuperObj, bShadows);
    HIE_fn_vPopMatrix();
}
