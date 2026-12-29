#include "GLI.h"
#include "AI.h"
#include "TXT.h"
#include "HMU.h"
#include "SPO.h"
#include <string.h>
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GEO.h"
#include "GLI/Specif/d3d8.h"
#include "GAM.h"
#include "MTH.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_ShadowVol.h"
#include "GLI/Specif/PC_Stencil.h"
#include "GLI/Specif/PC_Device.h"

ACP_tdxHandleOfMaterial  GLI_g_hShadowMaterial;

unsigned long            GLI_g_ulDynShadowCpt;
unsigned long            DAT_005f5ea0;
unsigned long            DAT_005f5ea4;
unsigned long            DAT_005f5ea8;
unsigned long            DAT_007e7270;

typedef struct GLI_tdstShadowVolume_ {
    long lUnknown00;
    void *p_vElement;
    struct MTH4D_tdstMatrix_ *p_stMatrix;
    struct GEO_tdstGeometricObject_ *p_stObj;
    unsigned long ulNbPoints;
    unsigned long ulNbFaces;
    struct MTH3D_tdstVector_ *d_stPoints;
    struct GEO_tdstTripledIndex_ *d_stFaces;
    struct MAT_tdstTransformation_ *p_stTransformation;
} GLI_tdstShadowVolume;

typedef struct GLI_tdstShadowEdge_ {
    short xPoint1;
    short xPoint2;
} GLI_tdstShadowEdge;

unsigned char            GLI_g_bDynShadowClosed;
unsigned char            GLI_g_bDynShadowIsOn;
long DAT_005bfaf8 = 100;
struct MTH3D_tdstVector_ DAT_005bfb00 = { 0.0f, 0.0f, -1.0f };
float                    GLI_g_fDynShadowLenght = 10.0f;

#define C_ShadowVolumes 100
#define C_ShadowFaces   15000
GLI_tdstShadowVolume     DAT_007e6460[C_ShadowVolumes];
struct MTH3D_tdstVector_ DAT_005f5eb0[C_ShadowFaces];
struct GEO_tdstTripledIndex_ DAT_00621dd0[C_ShadowFaces];
long                     DAT_00637d60;
struct MTH3D_tdstVector_ DAT_00637d64;
float                    DAT_00637d70;
struct MTH3D_tdstVector_ DAT_00637d74;
struct MTH3D_tdstVector_ DAT_00637d80;
void FUN_0048b1d0(GLI_tdstShadowVolume *p_stVolume);
void FUN_0048c770(void);

unsigned short FUN_0048c710(short xPoint1, short xPoint2, unsigned long *p_ulNbEdges, GLI_tdstShadowEdge *p_stEdge);

unsigned char DAT_00637d8c = 0;
unsigned long DAT_00637da0 = 0;
int GLI_g_AnimatedTextureToUse = NULL;
unsigned char DAT_0063be50 = 0;

void GLI_vSetModifierIntensity(long lParam1, long lParam2)
{
    if (GLI_BIG_GLOBALS->lUnknown_5A6D4 != lParam1 || GLI_BIG_GLOBALS->lUnknown_5A6D8 != lParam2)
    {
        GLI_BIG_GLOBALS->lUnknown_5A6D4 = lParam1;
        DAT_005bfaf8 = lParam1;
        GLI_BIG_GLOBALS->lUnknown_5A6D8 = lParam2;
    }
}

unsigned char FUN_0048b170(void *p_vElement, long lUnknown)
{
    if (DAT_005f5ea0 < C_ShadowVolumes)
    {
        DAT_007e6460[DAT_005f5ea0].lUnknown00 = lUnknown;
        DAT_007e6460[DAT_005f5ea0].p_vElement = p_vElement;
        DAT_007e6460[DAT_005f5ea0].p_stMatrix = &GLI_BIG_GLOBALS->gs_st_CurrentMatrix->stTransformMatrix;
        DAT_007e6460[DAT_005f5ea0].p_stObj = GLI_BIG_GLOBALS->p_stObj;
        DAT_007e6460[DAT_005f5ea0].p_stTransformation = GLI_BIG_GLOBALS->gs_st_CurrentMatrix;
        DAT_005f5ea0++;
        return TRUE;
    }
    return FALSE;
}

void FUN_0048b1d0(GLI_tdstShadowVolume *p_stVolume)
{
    struct MAT_tdstTransformation_ stInvCamera, stInvObject;
    struct MTH3D_tdstVector_ stCenter, stNormal, stVector;
    struct MTH3D_tdstVector_ *p_stPoint, *p_stNewPoint, *p_stPoint1;
    struct GEO_tdstTripledIndex_ *p_stFace, *p_stNewFace;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;
    float a_xDist[500];
    float *p_xDist;
    float xDist, xDist1, xDist2, xDist3, xRatio;
    short xIndex1, xIndex2, xIndex3;
    short xAlone, xOther1, xOther2;

    p_stVolume->ulNbPoints = 0;
    p_stVolume->ulNbFaces = 0;
    p_stVolume->d_stFaces = &DAT_00621dd0[DAT_005f5ea4];
    p_stVolume->d_stPoints = &DAT_005f5eb0[DAT_005f5ea8];
    p_stNewFace = p_stVolume->d_stFaces;
    p_stNewPoint = p_stVolume->d_stPoints + 1;

    MAT_fn_vInvert(&stInvCamera, GLI_BIG_GLOBALS->gs_st_CameraMatrix);
    MAT_fn_vInvert(&stInvObject, p_stVolume->p_stTransformation);
    MAT_fn_vApplyOnVector(&stNormal, &stInvObject, (struct MTH3D_tdstVector_ *)&stInvCamera.stTransformMatrix.stCol_2);
    MTH4D_M_vMulMatrixVertexWithoutBufferASM(&stCenter, &stInvObject.stTransformMatrix, (struct MTH3D_tdstVector_ *)&stInvCamera.stTransformMatrix.stCol_3);
    xDist = GLI_BIG_GLOBALS->p_stCurrentCamera->xNear + 0.005f;
    MTH3D_M_vMulAddVector(&stCenter, xDist, &stNormal, &stCenter);
    xDist = -MTH3D_M_xDotProductVector(&stNormal, &stCenter);

    p_xDist = a_xDist;
    for (p_stPoint = p_stVolume->p_stObj->d_stListOfPoints; p_stPoint < p_stVolume->p_stObj->d_stListOfPoints + p_stVolume->p_stObj->xNbPoints; p_stPoint++)
        *p_xDist++ = MTH3D_M_xDotProductVector(p_stPoint, &stNormal) + xDist;

    p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)p_stVolume->p_vElement;
    for (p_stFace = p_stElement->d_stListOfFacesTripled; p_stFace < p_stElement->d_stListOfFacesTripled + p_stElement->xNbFaces; p_stFace++)
    {
        xIndex1 = p_stFace->a3_xIndex[0];
        xIndex2 = p_stFace->a3_xIndex[1];
        xIndex3 = p_stFace->a3_xIndex[2];
        if (a_xDist[xIndex1] * a_xDist[xIndex2] < 0.0f)
        {
            if (a_xDist[xIndex1] * a_xDist[xIndex3] < 0.0f)
            {
                xAlone = xIndex1;
                xOther1 = xIndex2;
                xOther2 = xIndex3;
            }
            else
            {
                xAlone = xIndex2;
                xOther1 = xIndex3;
                xOther2 = xIndex1;
            }
        }
        else if (a_xDist[xIndex1] * a_xDist[xIndex3] < 0.0f)
        {
            xAlone = xIndex3;
            xOther1 = xIndex1;
            xOther2 = xIndex2;
        }
        else
            continue;

        xDist1 = MTH_M_xAbs(a_xDist[xAlone]);
        xDist2 = MTH_M_xAbs(a_xDist[xOther1]);
        xDist3 = MTH_M_xAbs(a_xDist[xOther2]);
        p_stPoint1 = &p_stVolume->p_stObj->d_stListOfPoints[xAlone];
        MTH3D_M_vSubVector(&stVector, &p_stVolume->p_stObj->d_stListOfPoints[xOther1], p_stPoint1);
        xRatio = xDist1 / (xDist1 + xDist2);
        MTH3D_M_vMulAddVector(p_stNewPoint, xRatio, &stVector, p_stPoint1);
        p_stNewPoint++;
        MTH3D_M_vSubVector(&stVector, &p_stVolume->p_stObj->d_stListOfPoints[xOther2], p_stPoint1);
        xRatio = xDist1 / (xDist1 + xDist3);
        MTH3D_M_vMulAddVector(p_stNewPoint, xRatio, &stVector, p_stPoint1);
        p_stNewPoint++;

        p_stNewFace->a3_xIndex[0] = (short)(p_stVolume->ulNbPoints + 1);
        if (a_xDist[xAlone] < 0.0f)
        {
            p_stNewFace->a3_xIndex[1] = (short)(p_stVolume->ulNbPoints + 2);
            p_stNewFace->a3_xIndex[2] = 0;
        }
        else
        {
            p_stNewFace->a3_xIndex[1] = 0;
            p_stNewFace->a3_xIndex[2] = (short)(p_stVolume->ulNbPoints + 2);
        }
        p_stNewFace++;
        p_stVolume->ulNbFaces++;
        p_stVolume->ulNbPoints += 2;
        DAT_005f5ea4++;
        DAT_005f5ea8 += 2;
    }
    if (p_stVolume->ulNbPoints != 0)
    {
        MTH3D_M_vCopyVector(p_stVolume->d_stPoints, &stCenter);
        p_stVolume->ulNbPoints++;
        DAT_005f5ea8++;
    }
}

void FUN_0048b6c0(unsigned char bFirstPass)
{
    unsigned char bSaved = g_cSinusEffectState;
    unsigned long i;

    g_cSinusEffectState = FALSE;
    if (bFirstPass)
    {
        for (i = 0; i < DAT_005f5ea0; i++)
        {
            if (DAT_007e6460[i].p_vElement != NULL)
                FUN_0048b1d0(&DAT_007e6460[i]);
        }
    }
    for (i = 0; i < DAT_005f5ea0; i++)
    {
        if (DAT_007e6460[i].ulNbPoints != 0)
            FUN_00495940(DAT_007e6460[i].p_stMatrix, DAT_007e6460[i].d_stPoints, DAT_007e6460[i].ulNbPoints, DAT_007e6460[i].d_stFaces, DAT_007e6460[i].ulNbFaces);
        if (DAT_007e6460[i].p_vElement != NULL)
            FUN_004943a0(DAT_007e6460[i].p_vElement);
    }
    g_cSinusEffectState = bSaved;
}

void GLI_vSetDynShadowState(unsigned char bOnOff)
{
    GLI_g_bDynShadowIsOn = bOnOff;
}

void GLI_vSetDynShadowParam(unsigned char bOnOff, struct MTH3D_tdstVector_ *p_stLightDir, int lLevel, float fLength, unsigned char ucCloseState)
{
    float xInvNorm;

    GLI_g_bDynShadowIsOn = bOnOff;
    xInvNorm = MTH3D_M_xInvNormVector(p_stLightDir);
    MTH3D_M_vMulScalarVector(&DAT_005bfb00, xInvNorm, p_stLightDir);
    GLI_g_fDynShadowLenght = fLength;
    GLI_g_bDynShadowClosed = ucCloseState;
}

long FUN_0048b7e0(struct MTH3D_tdstVector_ *p_stPoint1, struct MTH3D_tdstVector_ *p_stPoint2, struct MTH3D_tdstVector_ *p_stPoint3, struct MTH3D_tdstVector_ *p_stDirection)
{
    struct MTH3D_tdstVector_ stNormal, stVector1, stVector2;

    MTH3D_M_vSubVector(&stVector1, p_stPoint2, p_stPoint1);
    MTH3D_M_vSubVector(&stVector2, p_stPoint3, p_stPoint2);
    MTH3D_M_vCrossProductVectorWithoutBuffer(&stNormal, &stVector1, &stVector2);
    return (MTH3D_M_xDotProductVector(&stNormal, p_stDirection) <= 0.0f) ? TRUE : FALSE;
}

void FUN_0048b8d0(struct GEO_tdstElementIndexedTriangles_ *p_stElement, long lUnknown)
{
    GLI_tdstShadowVolume *p_stVolume;
    struct MTH3D_tdstVector_ *d_stPoints, *p_stPoint, *p_stNewPoint;
    struct GEO_tdstTripledIndex_ *p_stFace, *p_stFaceEdges, *p_stNewFace;
    unsigned char *d_ucEdges;
    unsigned char bLit;
    short *p_xLitFace, *d_xNewPoints;
    short xNbLitFaces, xNbNewPoints, xFace;
    short xPoint1, xPoint2, xPoint3;
    short xEdge1, xEdge2, xEdge3;

    if (DAT_0063be50 && DAT_005f5ea0 < C_ShadowVolumes)
    {
        p_stVolume = &DAT_007e6460[DAT_005f5ea0];
        DAT_005f5ea0++;
        p_stVolume->d_stPoints = &DAT_005f5eb0[DAT_005f5ea8];
        p_stVolume->d_stFaces = &DAT_00621dd0[DAT_005f5ea4];
        d_ucEdges = (unsigned char *)GLI_BIG_GLOBALS->GLI_aDEF_stEnvUV;
        p_stVolume->p_stObj = GLI_BIG_GLOBALS->p_stObj;
        p_stVolume->ulNbFaces = 0;
        p_stVolume->ulNbPoints = 0;
        p_stVolume->p_vElement = NULL;
        p_stVolume->p_stMatrix = &GLI_BIG_GLOBALS->gs_st_CurrentMatrix->stTransformMatrix;
        memset(d_ucEdges, 0, GLI_BIG_GLOBALS->p_stObj->xNbEdgesDI * sizeof(short));
        xNbLitFaces = 0;
        p_xLitFace = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLIS;
        d_stPoints = GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints;
        d_xNewPoints = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLID;
        p_stFace = p_stElement->d_stListOfFacesTripled;
        p_stFaceEdges = p_stElement->d_stListOfFacesEdges;
        memset(d_xNewPoints, 0xFF, GLI_BIG_GLOBALS->p_stObj->xNbPoints * sizeof(short));
        xNbNewPoints = 0;
        for (xFace = 0; xFace < p_stElement->xNbFaces; xFace++, p_stFace++, p_stFaceEdges++)
        {
            xPoint1 = p_stFace->a3_xIndex[0];
            xPoint2 = p_stFace->a3_xIndex[1];
            xPoint3 = p_stFace->a3_xIndex[2];
            bLit = (unsigned char)FUN_0048b7e0(&d_stPoints[xPoint1], &d_stPoints[xPoint2], &d_stPoints[xPoint3], &DAT_00637d64);
            if (bLit)
            {
                d_ucEdges[p_stFaceEdges->a3_xIndex[0]]++;
                d_ucEdges[p_stFaceEdges->a3_xIndex[1]]++;
                d_ucEdges[p_stFaceEdges->a3_xIndex[2]]++;
                *p_xLitFace++ = xFace;
                xNbLitFaces++;
                if (d_xNewPoints[xPoint1] == -1)
                {
                    d_xNewPoints[xPoint1] = (short)(xNbNewPoints * 2);
                    xNbNewPoints++;
                    p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint1];
                    p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint1]];
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d80);
                    p_stNewPoint++;
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d74);
                }
                if (d_xNewPoints[xPoint2] == -1)
                {
                    d_xNewPoints[xPoint2] = (short)(xNbNewPoints * 2);
                    xNbNewPoints++;
                    p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint2];
                    p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint2]];
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d80);
                    p_stNewPoint++;
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d74);
                }
                if (d_xNewPoints[xPoint3] == -1)
                {
                    d_xNewPoints[xPoint3] = (short)(xNbNewPoints * 2);
                    xNbNewPoints++;
                    p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint3];
                    p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint3]];
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d80);
                    p_stNewPoint++;
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d74);
                }
            }
        }
        p_xLitFace = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLIS;
        p_stNewFace = p_stVolume->d_stFaces;
        for (xFace = 0; xFace < xNbLitFaces; xFace++)
        {
            p_stFace = &p_stElement->d_stListOfFacesTripled[*p_xLitFace];
            p_stFaceEdges = &p_stElement->d_stListOfFacesEdges[*p_xLitFace];
            xEdge1 = p_stFaceEdges->a3_xIndex[0];
            xEdge2 = p_stFaceEdges->a3_xIndex[1];
            xEdge3 = p_stFaceEdges->a3_xIndex[2];
            xPoint1 = d_xNewPoints[p_stFace->a3_xIndex[0]];
            xPoint2 = d_xNewPoints[p_stFace->a3_xIndex[1]];
            xPoint3 = d_xNewPoints[p_stFace->a3_xIndex[2]];
            p_stNewFace->a3_xIndex[0] = xPoint1;
            p_stNewFace->a3_xIndex[1] = xPoint2;
            p_stNewFace->a3_xIndex[2] = xPoint3;
            p_stNewFace++;
            if (GLI_g_bDynShadowClosed)
            {
                p_stNewFace->a3_xIndex[0] = xPoint1 + 1;
                p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint2 + 1;
                p_stNewFace++;
            }
            if (d_ucEdges[xEdge1] & 1)
            {
                p_stNewFace->a3_xIndex[0] = xPoint1;
                p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint2 + 1;
                p_stNewFace++;
                p_stNewFace->a3_xIndex[0] = xPoint1;
                p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint2;
                p_stNewFace++;
                d_ucEdges[xEdge1]++;
                DAT_005f5ea4 += 2;
                p_stVolume->ulNbFaces += 2;
            }
            if (d_ucEdges[xEdge2] & 1)
            {
                p_stNewFace->a3_xIndex[0] = xPoint2;
                p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint3 + 1;
                p_stNewFace++;
                p_stNewFace->a3_xIndex[0] = xPoint2;
                p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint3;
                p_stNewFace++;
                d_ucEdges[xEdge2]++;
                DAT_005f5ea4 += 2;
                p_stVolume->ulNbFaces += 2;
            }
            if (d_ucEdges[xEdge3] & 1)
            {
                p_stNewFace->a3_xIndex[0] = xPoint3;
                p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint1 + 1;
                p_stNewFace++;
                p_stNewFace->a3_xIndex[0] = xPoint3;
                p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint1;
                p_stNewFace++;
                d_ucEdges[xEdge3]++;
                DAT_005f5ea4 += 2;
                p_stVolume->ulNbFaces += 2;
            }
            p_xLitFace++;
        }
        DAT_005f5ea4 += xNbLitFaces;
        p_stVolume->ulNbFaces += xNbLitFaces;
        if (GLI_g_bDynShadowClosed)
        {
            DAT_005f5ea4 += xNbLitFaces;
            p_stVolume->ulNbFaces += xNbLitFaces;
        }
        p_stVolume->ulNbPoints += xNbNewPoints * 2;
        DAT_005f5ea8 += xNbNewPoints * 2;
    }
}

void FUN_0048beb0(struct GEO_tdstElementIndexedTriangles_ *p_stElement, long lUnknown)
{
    GLI_tdstShadowVolume *p_stVolume;
    struct MTH3D_tdstVector_ *d_stPoints, *p_stPoint, *p_stNewPoint;
    struct GEO_tdstTripledIndex_ *p_stFace, *p_stFaceEdges, *p_stNewFace;
    unsigned char *d_ucEdges;
    short *p_xLitFace, *d_xNewPoints;
    short xNbLitFaces, xNbNewPoints, xFace;
    short xPoint1, xPoint2, xPoint3;
    short xEdge1, xEdge2, xEdge3;

    if (DAT_0063be50 && DAT_005f5ea0 < C_ShadowVolumes)
    {
        p_stVolume = &DAT_007e6460[DAT_005f5ea0];
        DAT_005f5ea0++;
        p_stVolume->d_stPoints = &DAT_005f5eb0[DAT_005f5ea8];
        p_stVolume->d_stFaces = &DAT_00621dd0[DAT_005f5ea4];
        p_stVolume->p_stObj = GLI_BIG_GLOBALS->p_stObj;
        p_stVolume->ulNbFaces = 0;
        p_stVolume->ulNbPoints = 0;
        p_stVolume->p_vElement = NULL;
        p_stVolume->p_stMatrix = &GLI_BIG_GLOBALS->gs_st_CurrentMatrix->stTransformMatrix;
        d_ucEdges = (unsigned char *)GLI_BIG_GLOBALS->GLI_aDEF_stEnvUV;
        memset(d_ucEdges, 0, GLI_BIG_GLOBALS->p_stObj->xNbEdgesDI * sizeof(short));
        p_xLitFace = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLIS;
        xNbLitFaces = 0;
        d_stPoints = GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints;
        p_stFace = p_stElement->d_stListOfFacesTripled;
        p_stFaceEdges = p_stElement->d_stListOfFacesEdges;
        d_xNewPoints = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLID;
        memset(d_xNewPoints, 0xFF, GLI_BIG_GLOBALS->p_stObj->xNbPoints * sizeof(short));
        xNbNewPoints = 0;
        for (xFace = 0; xFace < p_stElement->xNbFaces; xFace++, p_stFace++, p_stFaceEdges++)
        {
            xPoint1 = p_stFace->a3_xIndex[0];
            xPoint2 = p_stFace->a3_xIndex[1];
            xPoint3 = p_stFace->a3_xIndex[2];
            p_stPoint = &d_stPoints[xPoint1];
            d_ucEdges[p_stFaceEdges->a3_xIndex[0]]++;
            d_ucEdges[p_stFaceEdges->a3_xIndex[1]]++;
            d_ucEdges[p_stFaceEdges->a3_xIndex[2]]++;
            p_xLitFace[0] = xFace;
            p_xLitFace[1] = FUN_0048b7e0(p_stPoint, &d_stPoints[xPoint2], &d_stPoints[xPoint3], &DAT_00637d64);
            p_xLitFace += 2;
            xNbLitFaces++;
            if (d_xNewPoints[xPoint1] == -1)
            {
                d_xNewPoints[xPoint1] = (short)(xNbNewPoints * 2);
                xNbNewPoints++;
                p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint1];
                p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint1]];
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d80);
                p_stNewPoint++;
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d74);
            }
            if (d_xNewPoints[xPoint2] == -1)
            {
                d_xNewPoints[xPoint2] = (short)(xNbNewPoints * 2);
                xNbNewPoints++;
                p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint2];
                p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint2]];
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d80);
                p_stNewPoint++;
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d74);
            }
            if (d_xNewPoints[xPoint3] == -1)
            {
                d_xNewPoints[xPoint3] = (short)(xNbNewPoints * 2);
                xNbNewPoints++;
                p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint3];
                p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint3]];
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d80);
                p_stNewPoint++;
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &DAT_00637d74);
            }
        }
        p_xLitFace = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLIS;
        p_stNewFace = p_stVolume->d_stFaces;
        for (xFace = 0; xFace < xNbLitFaces; xFace++)
        {
            p_stFace = &p_stElement->d_stListOfFacesTripled[*p_xLitFace];
            p_stFaceEdges = &p_stElement->d_stListOfFacesEdges[*p_xLitFace];
            xEdge1 = p_stFaceEdges->a3_xIndex[0];
            xEdge2 = p_stFaceEdges->a3_xIndex[1];
            xEdge3 = p_stFaceEdges->a3_xIndex[2];
            xPoint1 = d_xNewPoints[p_stFace->a3_xIndex[0]];
            xPoint2 = d_xNewPoints[p_stFace->a3_xIndex[1]];
            xPoint3 = d_xNewPoints[p_stFace->a3_xIndex[2]];
            if (p_xLitFace[1])
            {
                p_stNewFace->a3_xIndex[0] = xPoint1;
                p_stNewFace->a3_xIndex[1] = xPoint2;
                p_stNewFace->a3_xIndex[2] = xPoint3;
                p_stNewFace++;
                if (GLI_g_bDynShadowClosed)
                {
                    p_stNewFace->a3_xIndex[0] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint2 + 1;
                    p_stNewFace++;
                }
                if (d_ucEdges[xEdge1])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint1;
                    p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint2 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint1;
                    p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint2;
                    p_stNewFace++;
                    DAT_005f5ea4 += 2;
                    p_stVolume->ulNbFaces += 2;
                }
                if (d_ucEdges[xEdge2])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint2;
                    p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint3 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint2;
                    p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint3;
                    p_stNewFace++;
                    DAT_005f5ea4 += 2;
                    p_stVolume->ulNbFaces += 2;
                }
                if (d_ucEdges[xEdge3])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint3;
                    p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint1 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint3;
                    p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint1;
                    p_stNewFace++;
                    DAT_005f5ea4 += 2;
                    p_stVolume->ulNbFaces += 2;
                }
            }
            else
            {
                p_stNewFace->a3_xIndex[0] = xPoint1;
                p_stNewFace->a3_xIndex[1] = xPoint3;
                p_stNewFace->a3_xIndex[2] = xPoint2;
                p_stNewFace++;
                if (GLI_g_bDynShadowClosed)
                {
                    p_stNewFace->a3_xIndex[0] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint3 + 1;
                    p_stNewFace++;
                }
                if (d_ucEdges[xEdge1])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint2;
                    p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint1 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint2;
                    p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint1;
                    p_stNewFace++;
                    DAT_005f5ea4 += 2;
                    p_stVolume->ulNbFaces += 2;
                }
                if (d_ucEdges[xEdge2])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint3;
                    p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint2 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint3;
                    p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint2;
                    p_stNewFace++;
                    DAT_005f5ea4 += 2;
                    p_stVolume->ulNbFaces += 2;
                }
                if (d_ucEdges[xEdge3])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint1;
                    p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint3 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint1;
                    p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint3;
                    p_stNewFace++;
                    DAT_005f5ea4 += 2;
                    p_stVolume->ulNbFaces += 2;
                }
            }
            p_xLitFace += 2;
        }
        DAT_005f5ea4 += xNbLitFaces;
        p_stVolume->ulNbFaces += xNbLitFaces;
        if (GLI_g_bDynShadowClosed)
        {
            DAT_005f5ea4 += xNbLitFaces;
            p_stVolume->ulNbFaces += xNbLitFaces;
        }
        p_stVolume->ulNbPoints += xNbNewPoints * 2;
        DAT_005f5ea8 += xNbNewPoints * 2;
    }
}

void FUN_0048c5a0(void)
{
    ACP_tdxIndex xElement;
    unsigned long ulNbEdges = 0;
    struct GEO_tdstDoubledIndex_ *d_stEdges = (struct GEO_tdstDoubledIndex_ *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLID;
    unsigned long i;

    for (xElement = 0; xElement < GLI_BIG_GLOBALS->p_stObj->xNbElements; xElement++)
    {
        if (GLI_BIG_GLOBALS->p_stObj->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[xElement];
            struct GEO_tdstTripledIndex_ *p_stFace = p_stElement->d_stListOfFacesTripled;
            struct GEO_tdstTripledIndex_ *p_stFaceEdges;

            if (FUN_00492730() == 2)
            {
                GAM_fn_vPushAllocMode(0);
                p_stElement->d_stListOfFacesEdges = p_stFaceEdges = (struct GEO_tdstTripledIndex_ *)HMU_fn_p_vMalloc(p_stElement->xNbFaces * sizeof(struct GEO_tdstTripledIndex_), 1);
                GAM_fn_vPopAllocMode();
            }
            else
                p_stElement->d_stListOfFacesEdges = p_stFaceEdges = (struct GEO_tdstTripledIndex_ *)HMU_fn_p_vMalloc(p_stElement->xNbFaces * sizeof(struct GEO_tdstTripledIndex_), 1);
            for (i = 0; i < (unsigned long)p_stElement->xNbFaces; p_stFace++, p_stFaceEdges++, i++)
            {
                p_stFaceEdges->a3_xIndex[0] = FUN_0048c710(p_stFace->a3_xIndex[0], p_stFace->a3_xIndex[1], &ulNbEdges, (GLI_tdstShadowEdge *)d_stEdges);
                p_stFaceEdges->a3_xIndex[1] = FUN_0048c710(p_stFace->a3_xIndex[1], p_stFace->a3_xIndex[2], &ulNbEdges, (GLI_tdstShadowEdge *)d_stEdges);
                p_stFaceEdges->a3_xIndex[2] = FUN_0048c710(p_stFace->a3_xIndex[2], p_stFace->a3_xIndex[0], &ulNbEdges, (GLI_tdstShadowEdge *)d_stEdges);
            }
        }
    }
    GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI = (struct GEO_tdstDoubledIndex_ *)HMU_fn_p_vMalloc(ulNbEdges * sizeof(struct GEO_tdstDoubledIndex_), 1);
    memcpy(GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI, d_stEdges, ulNbEdges * sizeof(struct GEO_tdstDoubledIndex_));
    GLI_BIG_GLOBALS->p_stObj->xNbEdgesDI = (ACP_tdxIndex)ulNbEdges;
}

unsigned short FUN_0048c710(short xPoint1, short xPoint2, unsigned long *p_ulNbEdges, GLI_tdstShadowEdge *p_stEdge)
{
    unsigned long i;
    unsigned long ulNbEdges = *p_ulNbEdges;

    for (i = 0; i < ulNbEdges; i++)
    {
        if ((p_stEdge->xPoint1 == xPoint1 && p_stEdge->xPoint2 == xPoint2) || (p_stEdge->xPoint1 == xPoint2 && p_stEdge->xPoint2 == xPoint1))
            return (unsigned short)i;
        p_stEdge++;
    }
    p_stEdge->xPoint1 = xPoint1;
    p_stEdge->xPoint2 = xPoint2;
    (*p_ulNbEdges)++;
    return (unsigned short)ulNbEdges;
}

unsigned long DAT_00637d98;
void FUN_0048c770(void)
{
    struct MAT_tdstTransformation_ stInverted;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;
    ACP_tdxIndex xElement;

    if (DAT_0063be50)
    {
        if (GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI == NULL)
            FUN_0048c5a0();
        DAT_00637d80 = DAT_005bfb00;
        MAT_fn_vInvert(&stInverted, GLI_BIG_GLOBALS->gs_st_CurrentMatrix);
        MAT_fn_vApplyOnVector(&DAT_00637d80, &stInverted, &DAT_005bfb00);
        MTH3D_M_vCopyVector(&DAT_00637d64, &DAT_00637d80);
        MTH3D_M_vMulScalarVectorORG(&DAT_00637d74, GLI_g_fDynShadowLenght, &DAT_00637d80);
        DAT_00637d70 = 0.0f;
        MTH3D_M_vMulScalarVector(&DAT_00637d80, 0.0f, &DAT_00637d80);
        for (xElement = 0; xElement < GLI_BIG_GLOBALS->p_stObj->xNbElements; xElement++)
        {
            if (GLI_BIG_GLOBALS->p_stObj->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
            {
                p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[xElement];
                if ((p_stElement->hVisualMaterial->uwFlags & 0x20) && (p_stElement->hVisualMaterial->ulMaterialType & 0x4000) && DAT_00637d98 + p_stElement->xNbFaces < C_ShadowFaces)
                {
                    DAT_00637d98 += p_stElement->xNbFaces;
                    DAT_00637d60 = p_stElement->hVisualMaterial->ulMaterialType & 0x400;
                    if (DAT_00637d60)
                        FUN_0048b8d0(p_stElement, 0);
                    else
                        FUN_0048beb0(p_stElement, 0);
                    return;
                }
            }
        }
        for (xElement = 0; xElement < GLI_BIG_GLOBALS->p_stObj->xNbElements; xElement++)
        {
            if (GLI_BIG_GLOBALS->p_stObj->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
            {
                p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[xElement];
                if ((p_stElement->hVisualMaterial->ulMaterialType & 0x4000) && DAT_00637d98 + p_stElement->xNbFaces < C_ShadowFaces)
                {
                    DAT_00637d98 += p_stElement->xNbFaces;
                    DAT_00637d60 = p_stElement->hVisualMaterial->ulMaterialType & 0x400;
                    if (DAT_00637d60)
                        FUN_0048b8d0(p_stElement, 0);
                    else
                        FUN_0048beb0(p_stElement, 0);
                }
            }
        }
    }
}

void FUN_0048c990(struct GEO_tdstGeometricObject_ *p_stObj)
{
    GLI_BIG_GLOBALS->gs_st_CameraMatrix = &GLI_BIG_GLOBALS->p_stCurrentCamera->stMatrix;
    GLI_BIG_GLOBALS->lClippingModeMask = 0;
    GLI_BIG_GLOBALS->p_stObj = p_stObj;
    FUN_0048c770();
}

void GLI_vDrawVisualSetDynamicShadow(struct GEO_tdstVisualSet_ *hVisualSet)
{
    GLI_BIG_GLOBALS->gs_st_CurrentMatrix = HIE_g_hCurrentMatrix;
    if (hVisualSet->xType == 0)
        FUN_0048c990(hVisualSet->d_p_stLodDefinitions->p_stGeometricObject);
}

void FUN_0048ca00(void)
{
    struct GEO_tdstColor_ stColor;

    stColor.xA = 0.7f;
    stColor.xG = stColor.xB = stColor.xR = 0.0f;
    GLI_xCreateMaterial(&GLI_g_hShadowMaterial);
    GLI_xSetMaterialAmbientCoef(GLI_g_hShadowMaterial, &stColor);
    GLI_xSetMaterialDiffuseCoef(GLI_g_hShadowMaterial, &stColor);
    GLI_g_hShadowMaterial->a_stMultiMaterial[0].c_Operator = 3;
}

void FUN_0048ca60(void)
{
    if (DAT_0063be50)
    {
        FUN_00496bf0();
        GLI_g_ulDynShadowCpt = 0;
        DAT_005f5ea8 = 0;
        DAT_007e7270 = 0;
        DAT_005f5ea4 = 0;
        DAT_005f5ea0 = 0;
    }
}

void FUN_0048caa0(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct GLI_tdstSpecificAttributesFor3D_ *p_stSpecific = (struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD;

    if (DAT_0063be50 && !DAT_00637d8c)
    {
        FUN_00496d50(p_stVpt);
        FUN_0048b6c0(TRUE);
        FUN_00496ee0(p_stVpt);
        FUN_0048b6c0(FALSE);
        FUN_00496f30(p_stVpt);
        DAT_007eb184 = (struct ISI_tdstColor_ *)TRUE;
        FUN_00492720(FALSE);
        GLI_BIG_GLOBALS->p_stCurrentCamera = p_stSpecific->p_stCam;
        GLI_vDraw2DRectangleWithColor(0.0f, (float)p_stVpt->dwWidth, 0.0f, (float)p_stVpt->dwInitialHeight, GLI_g_hShadowMaterial, 0x55000000);
        FUN_00496cb0(p_stVpt);
    }
}
