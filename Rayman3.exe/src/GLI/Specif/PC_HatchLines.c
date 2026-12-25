#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "GLI.h"
#include "GAM.h"
#include "HMU.h"
#include "MTH.h"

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
