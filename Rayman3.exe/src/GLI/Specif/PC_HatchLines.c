#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "GLI.h"
#include "GAM.h"
#include "HMU.h"
#include "MTH.h"
#include "GLI/Specif/PC_HatchLines.h"

extern struct IPO_tdstInstanciatedPhysicalObject_ *DAT_00841670;

typedef struct tdstHatchTriangle_
{
    float a3_xPoint[3][4];
    float a3_xNormal[3][4];
    struct MTH2D_tdstVector_ a3_stUV[3];
} tdstHatchTriangle;

typedef struct tdstHatchEnd_
{
    float a4_xPoint[4];
    float a4_xNormal[4];
    float xU;
    float xV;
} tdstHatchEnd;

typedef struct tdstHatchLine_
{
    float a4_xPoint[4];
    float a4_xNormal[4];
    unsigned char ucType;
    unsigned char ucUnknown21;
    struct MTH3D_tdstVector_ stFaceNormal;
    long lUnknown30;
} tdstHatchLine;

#define C_HatchNoiseSize 2052

float        *DAT_0063beb0;
float         DAT_0063beb4;
float         DAT_0063beb8;
unsigned char DAT_0063bebc;
unsigned long DAT_005c0518 = 0xFFFF0000;
float         DAT_005c051c = 1.5f;

void FUN_0049aac0(tdstHatchLine *p_stLine, tdstHatchEnd *p_stEnd1, tdstHatchEnd *p_stEnd2, float xV);
void FUN_0049abc0(tdstHatchTriangle *p_stTriangle, tdstHatchEnd *p_stEnd, long lEdge, float xU);

void FUN_0049a470(void)
{
    long i;

    GAM_fn_vPushAllocMode(0);
    DAT_0063beb0 = (float *)HMU_fn_p_vMalloc(C_HatchNoiseSize * sizeof(float), 1);
    for (i = 0; i < C_HatchNoiseSize; i++)
        DAT_0063beb0[i] = (float)rand() * (10.0f / RAND_MAX) - 5.0f;
    GAM_fn_vPopAllocMode();
}

long FUN_0049a4d0(float xU, float xV)
{
    return (long)((xU * 1.5f + xV * 3.0f) * 1024.0f) & 0x7ff;
}

unsigned char FUN_0049a500(float xV, struct MTH2D_tdstVector_ *p_stUV1, struct MTH2D_tdstVector_ *p_stUV2)
{
    if (xV == p_stUV1->xX && xV == p_stUV2->xX)
        return FALSE;
    if ((xV >= p_stUV1->xX && xV <= p_stUV2->xX) || (xV >= p_stUV2->xX && xV <= p_stUV1->xX))
        return TRUE;
    return FALSE;
}

float FUN_0049a560(float xValue)
{
    if (xValue < 0.0f)
        return -xValue;
    return xValue;
}

BOOL FUN_0049a580(float *p_xPoint1, float *p_xPoint2)
{
    if (FUN_0049a560(p_xPoint1[0] - p_xPoint2[0]) < 0.0000001f
        && FUN_0049a560(p_xPoint1[1] - p_xPoint2[1]) < 0.0000001f
        && FUN_0049a560(p_xPoint1[2] - p_xPoint2[2]) < 0.0000001f)
        return TRUE;
    return FALSE;
}

void FUN_0049a5f0(tdstHatchLine *a_stLine, unsigned long ulNumberOfLines)
{
    unsigned long i;
    unsigned long j;

    for (i = 0; i < ulNumberOfLines; i++)
    {
        if (a_stLine[i].ucType == 1)
        {
            for (j = i + 1; j < ulNumberOfLines; j++)
            {
                if (a_stLine[j].ucType == 1 && FUN_0049a580(a_stLine[j].a4_xPoint, a_stLine[i].a4_xPoint))
                    a_stLine[j].ucType = 2;
            }
        }
    }
}

__inline void MTH4D_vMulScalarVector(struct MTH4D_tdstVector_ *_p_stDest, float _xScalar, struct MTH4D_tdstVector_ *_p_stVector)
{
    MTH3D_M_vMulScalarVectorORG(_p_stDest, _xScalar, _p_stVector);
    _p_stDest->xW = 1.0f;
}

static __inline float fn_xUnknownInlinedFirst(float xMin, float xStep, float xInvStep)
{
    float x = (long)(xMin * xInvStep) * xStep;

    return (x < xMin) ? x + xStep : x;
}

static __inline float fn_xUnknownInlinedLast(float xStart, float xMax, float xStep)
{
    float x = xStart;

    while (x + xStep <= xMax)
        x += xStep;
    return x + xStep * 0.5f;
}

unsigned long FUN_0049a650(tdstHatchLine *a_stLine, unsigned long ulMaxLines, tdstHatchTriangle *p_stTriangle, float xStepU, float xStepV, float xNoise, float xNoiseZ)
{
    tdstHatchEnd stEnd1, stEnd2;
    tdstHatchEnd *p_stFirst, *p_stLast;
    struct MTH4D_tdstVector_ stEdge1;
    struct MTH4D_tdstVector_ stEdge2;
    struct MTH4D_tdstVector_ stCross;
    struct MTH4D_tdstVector_ stNormal;
    float xLength, xU, xV, xMinU, xMaxU, xMinV, xMaxV;
    float xInvU, xInvV;
    float xOldMinU, xOldMaxU, xOldMinV, xOldMaxV;
    unsigned long ulNumberOfLines;
    long i, lNumberOfEdges;
    char a3_cEdge[3];
    unsigned char ucFirst;

    xInvU = 1.0f / xStepU;
    xInvV = 1.0f / xStepV;
    ulNumberOfLines = 0;
    ucFirst = TRUE;
    if (!DAT_0063beb0)
        FUN_0049a470();
    stEdge1.xX = p_stTriangle->a3_xPoint[1][0] - p_stTriangle->a3_xPoint[0][0];
    stEdge1.xY = p_stTriangle->a3_xPoint[1][1] - p_stTriangle->a3_xPoint[0][1];
    stEdge1.xZ = p_stTriangle->a3_xPoint[1][2] - p_stTriangle->a3_xPoint[0][2];
    stEdge2.xX = p_stTriangle->a3_xPoint[2][0] - p_stTriangle->a3_xPoint[1][0];
    stEdge2.xY = p_stTriangle->a3_xPoint[2][1] - p_stTriangle->a3_xPoint[1][1];
    stEdge2.xZ = p_stTriangle->a3_xPoint[2][2] - p_stTriangle->a3_xPoint[1][2];
    stCross.xX = stEdge1.xY * stEdge2.xZ - stEdge1.xZ * stEdge2.xY;
    stCross.xY = stEdge1.xZ * stEdge2.xX - stEdge1.xX * stEdge2.xZ;
    stCross.xZ = stEdge1.xX * stEdge2.xY - stEdge1.xY * stEdge2.xX;
    xLength = stCross.xX * stCross.xX + stCross.xY * stCross.xY + stCross.xZ * stCross.xZ;
    if (xLength == 0.0f)
        return 0;
    xLength = 1.0f / (float)sqrt(xLength);
    MTH4D_vMulScalarVector(&stNormal, xLength, &stCross);
    DAT_0063beb4 = xNoise;
    DAT_0063beb8 = xNoiseZ;
    xMinU = p_stTriangle->a3_stUV[0].xX;
    xMaxU = p_stTriangle->a3_stUV[0].xX;
    for (i = 1; i < 3; i++)
    {
        if (xMinU > p_stTriangle->a3_stUV[i].xX)
            xMinU = p_stTriangle->a3_stUV[i].xX;
        if (p_stTriangle->a3_stUV[i].xX > xMaxU)
            xMaxU = p_stTriangle->a3_stUV[i].xX;
    }
    xOldMinU = xMinU;
    xOldMaxU = xMaxU;
    xMinU = fn_xUnknownInlinedFirst(xMinU, xStepU, xInvU);
    xMaxU = fn_xUnknownInlinedLast(xMinU, xMaxU, xStepU);
    if (xMinU > xOldMaxU || xMaxU < xOldMinU)
        return 0;
    for (xU = xMinU; xU <= xMaxU && ulNumberOfLines < ulMaxLines; xU += xStepU)
    {
        lNumberOfEdges = 0;
        if (FUN_0049a500(xU, &p_stTriangle->a3_stUV[0], &p_stTriangle->a3_stUV[1]))
            a3_cEdge[lNumberOfEdges++] = 0;
        if (FUN_0049a500(xU, &p_stTriangle->a3_stUV[1], &p_stTriangle->a3_stUV[2]))
            a3_cEdge[lNumberOfEdges++] = 1;
        if (FUN_0049a500(xU, &p_stTriangle->a3_stUV[2], &p_stTriangle->a3_stUV[0]))
            a3_cEdge[lNumberOfEdges++] = 2;
        if (lNumberOfEdges == 3)
            continue;
        if (lNumberOfEdges == 2)
        {
            FUN_0049abc0(p_stTriangle, &stEnd1, a3_cEdge[0], xU);
            FUN_0049abc0(p_stTriangle, &stEnd2, a3_cEdge[1], xU);
            if (stEnd1.xV < stEnd2.xV)
            {
                p_stFirst = &stEnd1;
                p_stLast = &stEnd2;
            }
            else
            {
                p_stFirst = &stEnd2;
                p_stLast = &stEnd1;
            }
            xMinV = p_stFirst->xV;
            xOldMinV = xMinV;
            xMaxV = p_stLast->xV;
            xOldMaxV = xMaxV;
            xMinV = fn_xUnknownInlinedFirst(xMinV, xStepV, xInvV);
            xMaxV = fn_xUnknownInlinedLast(xMinV, xMaxV, xStepV);
            if (xMinV <= xOldMaxV && xMaxV >= xOldMinV)
            {
                for (xV = xMinV; xV <= xMaxV && ulNumberOfLines < ulMaxLines; xV += xStepV)
                {
                    a_stLine[ulNumberOfLines].ucUnknown21 = ucFirst;
                    a_stLine[ulNumberOfLines].stFaceNormal.xX = stNormal.xX;
                    a_stLine[ulNumberOfLines].stFaceNormal.xY = stNormal.xY;
                    a_stLine[ulNumberOfLines].stFaceNormal.xZ = stNormal.xZ;
                    ucFirst = FALSE;
                    FUN_0049aac0(&a_stLine[ulNumberOfLines++], p_stFirst, p_stLast, xV);
                }
            }
        }
    }
    return ulNumberOfLines;
}

void FUN_0049aac0(tdstHatchLine *p_stLine, tdstHatchEnd *p_stEnd1, tdstHatchEnd *p_stEnd2, float xV)
{
    unsigned long i;
    long  lNoise;
    float xDelta;
    float xT;
    float xInvT;

    xDelta = p_stEnd2->xV - p_stEnd1->xV;
    if (xDelta != 0.0f)
        xT = (xV - p_stEnd1->xV) / xDelta;
    else
        xT = 1.0f;
    xInvT = 1.0f - xT;
    lNoise = FUN_0049a4d0(p_stEnd1->xU, xV);
    if (FUN_0049a560(xInvT) < 0.0000001f || FUN_0049a560(xT) < 0.0000001f)
        p_stLine->ucType = 1;
    else
        p_stLine->ucType = 0;
    for (i = 0; i < 4; i++)
    {
        p_stLine->a4_xPoint[i] = xInvT * p_stEnd1->a4_xPoint[i] + xT * p_stEnd2->a4_xPoint[i] + DAT_0063beb0[lNoise + i] * ((i == 2) ? DAT_0063beb8 : DAT_0063beb4);
        p_stLine->a4_xNormal[i] = xInvT * p_stEnd1->a4_xNormal[i] + xT * p_stEnd2->a4_xNormal[i];
    }
}

void FUN_0049abc0(tdstHatchTriangle *p_stTriangle, tdstHatchEnd *p_stEnd, long lEdge, float xU)
{
    unsigned long i;
    long  lPoint1;
    long  lPoint2;
    float xT;
    float xInvT;

    if (lEdge == 0)
    {
        lPoint1 = 0;
        lPoint2 = 1;
    }
    else if (lEdge == 1)
    {
        lPoint1 = 1;
        lPoint2 = 2;
    }
    else if (lEdge == 2)
    {
        lPoint1 = 2;
        lPoint2 = 0;
    }
    else
    {
        lPoint1 = 0;
        lPoint2 = 1;
    }
    xT = (xU - p_stTriangle->a3_stUV[lPoint1].xX) / (p_stTriangle->a3_stUV[lPoint2].xX - p_stTriangle->a3_stUV[lPoint1].xX);
    xInvT = 1.0f - xT;
    for (i = 0; i < 4; i++)
    {
        p_stEnd->a4_xPoint[i] = xInvT * p_stTriangle->a3_xPoint[lPoint1][i] + xT * p_stTriangle->a3_xPoint[lPoint2][i];
        p_stEnd->a4_xNormal[i] = xInvT * p_stTriangle->a3_xNormal[lPoint1][i] + xT * p_stTriangle->a3_xNormal[lPoint2][i];
    }
    p_stEnd->xU = xU;
    p_stEnd->xV = xInvT * p_stTriangle->a3_stUV[lPoint1].xY + xT * p_stTriangle->a3_stUV[lPoint2].xY;
}

void FUN_0049ac70(unsigned char ucActive, unsigned long ulColor, float xWidth)
{
    DAT_0063bebc = ucActive;
    DAT_005c0518 = ulColor;
    DAT_005c051c = xWidth;
}

void FUN_0049ac90(void)
{
    if (!DAT_0063bebc)
    {
        if (GLI_BIG_GLOBALS->p_stObj->ucUnknown42)
        {
            GLI_BIG_GLOBALS->p_stObj->ucUnknown42 = 0;
            if (DAT_00841670)
                GLI_vResetVertexColorsForIPO(DAT_00841670);
        }
    }
    else
    {
        GLI_BIG_GLOBALS->p_stObj->ucUnknown42 = 1;
        if (!GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI)
            FUN_0048c5a0();
    }
}
