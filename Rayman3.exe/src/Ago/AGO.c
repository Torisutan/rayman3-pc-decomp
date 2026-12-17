#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "COL.h"
#include "MAT.h"
#include "GAM.h"
#include "IPT.h"
#include "SCT.h"
#include "MEC.h"
#include "TXT.h"
#include "ago.h"
#include "GLI/Specif/u_draw.h"
#include "LDR/Specif/u_string.h"

struct AGO_Part_ {
    unsigned int ulType;
    unsigned int AnimTime;
    float fCreationTime;
    unsigned char _unknown_00[4];
    float a3_fInitialPosition[4];
    float a3_fPosition[4];
    float a3_fDirection[4];
    float a3_fAdditionnalVector[4];
    int AdditionnalMaterial;
    float fScale[2];
    float fAnimTimeScale;
    float a2_fScaleSpeed[2];
    float fShadeSpeed;
    union {
        float f_ZLimit;
        float fTimeLimit;
    } LimitParam;
    int VisualMaterial;
    float Transparency;
    unsigned int CreationFrame;
    int pTempTexture;
    unsigned int Displayed;
    unsigned int Channel;
};

struct tdstFootStep_ {
    struct MTH4D_tdstVector_ Position;
    struct MTH4D_tdstVector_ Direction1;
    struct MTH4D_tdstVector_ Direction2;
    int hVisualMaterial;
    float fAlpha;
};

struct AGO_Triangles_ {
    float c[3][3];
    float uv[3][2];
    int VisualMaterial;
    unsigned int DelayTime;
    unsigned int type;
    float fTransparency;
    unsigned int CreationTime;
};

struct AGO_Gauge_ {
    float Coords[4];
    int EmptyMaterial;
    int FullMaterial;
    float Position;
    int Transparency;
    unsigned char DestinationViewport;
};

struct AGO_Icone_ {
    float Coords[4];
    float fZ;
    int Material;
    int Transparency;
    unsigned char DestinationViewport;
    float UVs[2][2];
};

struct AGO_Bitmap_ {
    float a_fCoords[4];
    unsigned long ulWidth;
    unsigned long ulHeight;
    int p_vBitmapSurface;
    unsigned char ucDestinationViewport;
};

static float g_OldPloufDirection[3];

struct tdstFootStep_ AGO_g_FootSteps[100];

struct AGO_Triangles_ g_pAGO_Triangles[200];

struct AGO_Bitmap_ g_stTheBitmaps[20];

struct AGO_Gauge_ g_TheGauges[40];

struct AGO_Icone_ g_TheIcones[200];

struct AGO_Part_ g_AGO[501];

__inline void AGO_vCrossProductVector4D(struct MTH4D_tdstVector_* p_stDst, struct MTH4D_tdstVector_* p_stA, struct MTH4D_tdstVector_* p_stB)
{
    if (p_stDst == p_stA || p_stDst == p_stB)
    {
        struct MTH4D_tdstVector_ stTmp;
        stTmp.xX = p_stA->xY * p_stB->xZ - p_stA->xZ * p_stB->xY;
        stTmp.xY = p_stA->xZ * p_stB->xX - p_stA->xX * p_stB->xZ;
        stTmp.xZ = p_stA->xX * p_stB->xY - p_stA->xY * p_stB->xX;
        stTmp.xW = 1.0f;
        *p_stDst = stTmp;
    }
    else
    {
        p_stDst->xX = p_stA->xY * p_stB->xZ - p_stA->xZ * p_stB->xY;
        p_stDst->xY = p_stA->xZ * p_stB->xX - p_stA->xX * p_stB->xZ;
        p_stDst->xZ = p_stA->xX * p_stB->xY - p_stA->xY * p_stB->xX;
        p_stDst->xW = 1.0f;
    }
}

static __inline float AGO_MTH_xSqrt(float xValue)
{
    float xResult;
    xResult = (float)sqrt((double)(xValue));
    return xResult;
}

#define AGO_MTH_INVSQRT_TO(_x)                  \
    {                                           \
        float _xRoot;                           \
        float _xOne = 1.0f;                     \
        _xRoot = (float)sqrt((double)(_x)); _x = _xOne / _xRoot;         \
    }

static __inline float AGO_MTH_xAbs(float xValue)
{
    float xResult;
    xResult = (float)fabs((double)(xValue));
    return xResult;
}

#define AGO_M_vMovePart(_p)                                     \
    {                                                           \
        float _xDt = g_fTimeDifference;                         \
        (_p)->a3_fPosition[0] += (_p)->a3_fDirection[0] * _xDt; \
        (_p)->a3_fPosition[1] += (_p)->a3_fDirection[1] * _xDt; \
        (_p)->a3_fPosition[2] += (_p)->a3_fDirection[2] * _xDt; \
    }

__inline void AGO_vGetMainCharacterPosition(struct MTH3D_tdstVector_* p_stPos)
{
    struct MTH4D_tdstVector_* p_stTrans = &MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode())->hGlobalMatrix->stTransformMatrix.stCol_3;
    p_stPos->xX = p_stTrans->xX;
    p_stPos->xY = p_stTrans->xY;
    p_stPos->xZ = p_stTrans->xZ;
}

void AGO_vSetGauge(int NumeroVp, int NumeroGauge, float* V1, float* V2, float xNiveau, float xTransparency, void* hVisualMaterial1, void* hVisualMaterial2)
{
    g_TheGauges[NumeroGauge].Coords[0] = V1[0];
    g_TheGauges[NumeroGauge].Coords[1] = V1[1];
    g_TheGauges[NumeroGauge].Coords[2] = V2[0];
    g_TheGauges[NumeroGauge].Coords[3] = V2[1];
    g_TheGauges[NumeroGauge].EmptyMaterial = (int)hVisualMaterial1;
    g_TheGauges[NumeroGauge].FullMaterial = (int)hVisualMaterial2;
    g_TheGauges[NumeroGauge].Position = xNiveau;
    g_TheGauges[NumeroGauge].Transparency = (int)xTransparency;
    if (NumeroVp == 0)
    {
        g_TheGauges[NumeroGauge].DestinationViewport = 0xFF;
    }
    else
    {
        g_TheGauges[NumeroGauge].DestinationViewport = NumeroVp - 1;
    }
}

void AGO_vSetIcon(int NumeroVp, int Num, float* V1, float* V2, float xTransparency, void* Mat)
{
    if (AGO_bPrevAGOWasExtraParam)
    {
        g_TheIcones[Num].UVs[0][0] = AGO_gExtraParameter1[0];
        g_TheIcones[Num].UVs[0][1] = AGO_gExtraParameter1[1];
        g_TheIcones[Num].UVs[1][0] = AGO_gExtraParameter2[0];
        g_TheIcones[Num].UVs[1][1] = AGO_gExtraParameter2[1];
        AGO_bPrevAGOWasExtraParam = 0;
    }
    else
    {
        g_TheIcones[Num].UVs[0][0] = g_TheIcones[Num].UVs[0][1] = 0.0f;
        g_TheIcones[Num].UVs[1][0] = g_TheIcones[Num].UVs[1][1] = 1.0f;
    }

    g_TheIcones[Num].Coords[0] = V1[0];
    g_TheIcones[Num].Coords[1] = V1[1];
    g_TheIcones[Num].Coords[2] = V2[0];
    g_TheIcones[Num].Coords[3] = V2[1];

    if (V1[2] != 0.0f)
        g_TheIcones[Num].fZ = V1[2];
    else
        g_TheIcones[Num].fZ = 1.0f;

    g_TheIcones[Num].Material = (int)Mat;
    g_TheIcones[Num].Transparency = (int)xTransparency;

    if (NumeroVp == 0)
        g_TheIcones[Num].DestinationViewport = 0xff;
    else
        g_TheIcones[Num].DestinationViewport = NumeroVp - 1;
}

void AGO_vCreateTriangle(float* c1, float* c2, float* c3, void* VisualMat, float U1, float V1, float U2, float V2, float U3, float V3, float DelayTime, unsigned int Parameter)
{
    struct AGO_Triangles_* p;
    int i;
    unsigned int Least;
    int LeastIndex;

    if (g_NbAGO_Triangles == 200)
    {
        LeastIndex = 0;
        Least = g_pAGO_Triangles[0].CreationTime;
        for (i = 0; i < 200; i++)
        {
            if (g_pAGO_Triangles[i].CreationTime < Least)
            {
                Least = g_pAGO_Triangles[i].CreationTime;
                LeastIndex = i;
            }
        }
        p = &g_pAGO_Triangles[LeastIndex];
    }
    else
    {
        p = &g_pAGO_Triangles[g_NbAGO_Triangles++];
    }

    p->CreationTime = g_AGO_NbEngineFramesSinceStart;

    for (i = 0; i < 3; i++)
    {
        p->c[0][i] = c1[i];
        p->c[1][i] = c2[i];
        p->c[2][i] = c3[i];
    }

    p->uv[0][0] = U1; p->uv[0][1] = V1;
    p->uv[1][0] = U2; p->uv[1][1] = V2;
    p->uv[2][0] = U3; p->uv[2][1] = V3;

    p->fTransparency = 255.0f;
    p->VisualMaterial = (int)VisualMat;
    p->DelayTime = (unsigned int)DelayTime;

    p->type = 0;
    if (Parameter & 2)
        p->type |= 2;
}

unsigned int LUM_TestPosition(float* pPosition)
{
    unsigned int i;
    unsigned int ClosestIndex = 150;
    float fMinSqDistance = 1e9f;
    float fSquaredDistance;
    float x;
    float y;
    float z;

    for (i = 0; i < LUM_g_NumberOfLums; i++)
    {
        if (LUM_g_LumActivity[i] != 0)
        {
            x = LUM_g_LumPositions[i][0] - pPosition[0];
            y = LUM_g_LumPositions[i][1] - pPosition[1];
            z = LUM_g_LumPositions[i][2] - pPosition[2];
            fSquaredDistance = x * x + y * y + z * z;
            if (fSquaredDistance < fMinSqDistance)
            {
                fMinSqDistance = fSquaredDistance;
                ClosestIndex = i;
            }
        }
    }

    if (fMinSqDistance <= LUM_g_fSquaredDistance)
    {
        LUM_g_NumberOfActiveLums--;
        LUM_g_LumActivity[ClosestIndex] = 0;
    }

    return LUM_g_NumberOfActiveLums;
}
