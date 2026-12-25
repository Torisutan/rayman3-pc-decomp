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
#include "GLI.h"

void __cdecl InitGauges(void);
void __cdecl InitIcones(void);
void FUN_0049dde0(void);
void AGO_vTrianglesInit(void);
void LUM_vInit(void);
void FUN_004a7ca0(void);

#define MAX_GAUGES 40
#define MAX_ICONES 200

#define Copy_a3f_Array(dest, src) \
{ \
    register float *p1 = (float *)(dest); \
    register float *p2 = (float *)(src); \
    *(p1++) = *(p2++); \
    *(p1++) = *(p2++); \
    *(p1++) = *(p2++); \
}

#define AGO_RAYMAN_PLOUF_SKI (AGO_STILL | AGO_ORIENTEDXYPLAN | AGO_SCALING_SLOW |  AGO_SHADE_MEGAFAST)
#define AGO_ORIENTEDXYPLAN		0x30000000
#define AGO_SHADE_MEGAFAST  0x00005000
#define AGO_STILL			0x00000000

#define AGO_APPEAR			0x00007000
#define AGO_MOVINGSINXYUP	0x0000000B
#define AGO_ZELDA			0x00080000
#define LIMIT_AGO_TO_EVERY(timelimit) \
{ \
	static MTH_tdxReal NextBubble;					 \
	g_ffFrameTime = AGO_fGetTimeInSeconds();			 \
	if ((g_AGO_MustReinitStaticVars) || (NextBubble == MTH_C_ZERO)) NextBubble = g_ffFrameTime;	 \
	if (NextBubble > g_ffFrameTime) return;			 \
	NextBubble = g_ffFrameTime + timelimit;				 \
}
MTH_tdxReal AGO_fGetTimeInSeconds(void);

#define AGO_ENDASPLOUF		0x00020000
#define AGO_FALLING			0x00000001
#define AGO_PC_M_vCopyVector(VectDest, VectA) \
{ \
	MTH_tdxReal *pfDest = (MTH_tdxReal *)(VectDest); \
	MTH_tdxReal *pfSrc = (MTH_tdxReal *)(VectA); \
	*pfDest++ = *pfSrc++; \
	*pfDest++ = *pfSrc++; \
	*pfDest++ = *pfSrc++; \
}
#define AGO_SHADE_SLOW		0x00001000
#define AGO_MOVING_AND_SLOWING 0x00000009
#define AGO_SHADE_FAST		0x00003000
#define AGO_MOVING			0x00000003
#define AGO_SCALING_SLOW		0x00000100
#define AGO_SHADE_MID 		0x00002000

struct AGO_Part_ {
    unsigned int ulType;
    unsigned int AnimTime;
    float fCreationTime;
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

#define AGO_MAX_NUMBER_OF_AGOS 800

struct AGO_Part_ g_AGO[AGO_MAX_NUMBER_OF_AGOS + 1];

#define AGO_MTH_INVSQRT_TO(_x)                  \
    {                                           \
        float _xRoot;                           \
        float _xOne = 1.0f;                     \
        _xRoot = (float)sqrt((double)(_x)); _x = _xOne / _xRoot;         \
    }

#define AGO_M_vMovePart(_p)                                     \
    {                                                           \
        float _xDt = g_fTimeDifference;                         \
        (_p)->a3_fPosition[0] += (_p)->a3_fDirection[0] * _xDt; \
        (_p)->a3_fPosition[1] += (_p)->a3_fDirection[1] * _xDt; \
        (_p)->a3_fPosition[2] += (_p)->a3_fDirection[2] * _xDt; \
    }

void AGO_Define_OrthogonalVectors(struct MTH3D_tdstVector_ *p_stDirection, struct MTH3D_tdstVector_ *p_stV1, struct MTH3D_tdstVector_ *p_stV2);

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

static __inline float AGO_MTH_xAbs(float xValue)
{
    float xResult;
    xResult = (float)fabs((double)(xValue));
    return xResult;
}

__inline void AGO_vGetMainCharacterPosition(struct MTH3D_tdstVector_* p_stPos)
{
    struct MTH4D_tdstVector_* p_stTrans = &MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode())->hGlobalMatrix->stTransformMatrix.stCol_3;
    p_stPos->xX = p_stTrans->xX;
    p_stPos->xY = p_stTrans->xY;
    p_stPos->xZ = p_stTrans->xZ;
}

void AGO_vInit(void)
{
    g_ulNumberOfAgos = 0;
    g_bUsingMapMondeAGOs = 0;
    g_ffLastFrameTime = 0.0f;
    g_NumberOfZeldaAgos = 0;
    g_AGO_MustReinitStaticVars = 1;
    g_AGO_PloufMaterial = 0;
    AGO_g_BigRainMaterial = 0;
    AGO_g_WaterLightMaterial = 0;
    g_fNextPlouf = 0.0f;
    g_DoSmallPlouf = 0;
    g_pHeatSFXMaterial = 0;
    AGO_g_MainCharacterPreviousPositionIsValid = 0;
    FUN_00401100();
    FUN_004a7ca0();
    InitGauges();
    InitIcones();
    FUN_0049dde0();
    AGO3_vInit();
    AGO2_vReInit();
    AGO_vTrianglesInit();
    LUM_vInit();
    FUN_00401100();
    GLI_vDesinitLifeBars();
    GLI_vDesinitBigBossLifeBars();
}

int AGO_ulGetElderOne(void)
{
    float fOldestTime;
    unsigned int ulOldestIndex;
    struct AGO_Part_* p;
    unsigned int i;

    for (i = 0, p = &g_AGO[0]; p->ulType != 0x60000000 && i < AGO_MAX_NUMBER_OF_AGOS; i++, p++)
        ;
    if (i >= AGO_MAX_NUMBER_OF_AGOS - 1)
        return -1;

    ulOldestIndex = i;
    fOldestTime = p->fCreationTime;
    for (i++; i < AGO_MAX_NUMBER_OF_AGOS; i++, p++)
    {
        if (p->ulType & 0x01000000)
            return i;
        if (p->fCreationTime < fOldestTime && p->ulType != 0x60000000 && (p->ulType & 0xFF) != 20 && (p->ulType & 0xFF) != 22)
        {
            fOldestTime = p->fCreationTime;
            ulOldestIndex = i;
        }
    }
    return ulOldestIndex;
}

void AGO_vDestroyAllParts(void)
{
    unsigned int Source;
    unsigned int NumToSkip;
    struct AGO_Part_* psrc;
    struct AGO_Part_* pdst;
    unsigned int Limit;

    Source = 0;
    NumToSkip = 0;
    Limit = g_ulNumberOfAgos;

    psrc = pdst = g_AGO;

    while (Source < Limit)
    {
        if (psrc->ulType & 0x1000000)
        {
            if (psrc->ulType & 0x80000)
                g_NumberOfZeldaAgos--;
            NumToSkip++;
        }
        else
        {
            if (psrc != pdst)
                *pdst = *psrc;
            pdst++;
        }
        Source++;
        psrc++;
    }
    g_ulNumberOfAgos -= NumToSkip;
}

void __cdecl InitGauges(void)
{
    int i;
    for (i = 0; i < MAX_GAUGES; i++)
    {
        g_TheGauges[i].Transparency = MTH_C_ZERO;
        g_TheGauges[i].Position = MTH_C_ZERO;
    }
}

void __cdecl InitIcones(void)
{
    int i;
    for (i = 0 ; i < MAX_ICONES ; i++)
    {
        g_TheIcones[i].Transparency = MTH_C_ZERO;
    }
}

void FUN_0049dde0(void)
{
    static unsigned char bFirstTime = 1;
    int k;

    for (k = 0; k < 20; k++)
    {
        if (!bFirstTime && g_stTheBitmaps[k].p_vBitmapSurface)
            GLI_fn_vFreeSurfaceForBlit(&g_stTheBitmaps[k].p_vBitmapSurface);
        g_stTheBitmaps[k].p_vBitmapSurface = NULL;
    }
    bFirstTime = 0;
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

void AddGauge(MTH_tdxReal *V1, MTH_tdxReal *V2, MTH_tdxReal Num, void *EmptyMat, void *FullMat)
{
    int i = (int)Num;

    g_TheGauges[i].Coords[0] = V1[0];
    g_TheGauges[i].Coords[1] = V1[1];
    g_TheGauges[i].Coords[2] = V2[0];
    g_TheGauges[i].Coords[3] = V2[1];
    g_TheGauges[i].EmptyMaterial = EmptyMat;
    g_TheGauges[i].FullMaterial = FullMat;
    g_TheGauges[i].Position = V1[2];
    g_TheGauges[i].Transparency = (int)V2[2];
    g_TheGauges[i].DestinationViewport = 0xFF;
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

void AddIcone(MTH_tdxReal *V1, MTH_tdxReal *V2, MTH_tdxReal Num, void *Mat)
{
    int i = (int)Num;

    g_TheIcones[i].Coords[0] = V1[0];
    g_TheIcones[i].Coords[1] = V1[1];
    g_TheIcones[i].Coords[2] = V2[0];
    g_TheIcones[i].Coords[3] = V2[1];
    g_TheIcones[i].UVs[0][0] = g_TheIcones[i].UVs[0][1] = 0.0f;
    g_TheIcones[i].UVs[1][0] = g_TheIcones[i].UVs[1][1] = 1.0f;

    if (V1[2] != 0.0f)
        g_TheIcones[i].fZ = V1[2];
    else
        g_TheIcones[i].fZ = 1.0f;

    g_TheIcones[i].Material = (int)Mat;
    g_TheIcones[i].Transparency = (int)V2[2];
    g_TheIcones[i].DestinationViewport = 0xff;

    if (g_TheIcones[i].Coords[3] < 0.0f)
        g_TheIcones[i].Transparency = 0;
}

void AddIconeWithUVs(MTH_tdxReal *V1, MTH_tdxReal *V2, MTH_tdxReal Num, void *Mat, MTH_tdxReal *UV1, MTH_tdxReal *UV2)
{
    int i = (int)Num;

    g_TheIcones[i].Coords[0] = V1[0];
    g_TheIcones[i].Coords[1] = V1[1];
    g_TheIcones[i].Coords[2] = V2[0];
    g_TheIcones[i].Coords[3] = V2[1];

    if (V1[2] != 0.0f)
        g_TheIcones[i].fZ = V1[2];
    else
        g_TheIcones[i].fZ = 1.0f;

    g_TheIcones[i].Material = (int)Mat;
    g_TheIcones[i].Transparency = (int)V2[2];
    g_TheIcones[i].DestinationViewport = 0xff;

    if (g_TheIcones[i].Coords[3] < 0.0f)
        g_TheIcones[i].Transparency = 0;

    g_TheIcones[i].UVs[0][0] = UV1[0];
    g_TheIcones[i].UVs[0][1] = UV1[1];
    g_TheIcones[i].UVs[1][0] = UV2[0];
    g_TheIcones[i].UVs[1][1] = UV2[1];
}

void FUN_0049e1b0(int NumeroVp, int Num, MTH_tdxReal *V1, MTH_tdxReal *V2, long p_vSurface, unsigned long ulWidth, unsigned long ulHeight)
{
    if (g_stTheBitmaps[Num].p_vBitmapSurface)
        GLI_fn_vFreeSurfaceForBlit(&g_stTheBitmaps[Num].p_vBitmapSurface);

    g_stTheBitmaps[Num].a_fCoords[0] = V1[0];
    g_stTheBitmaps[Num].a_fCoords[1] = V1[1];
    g_stTheBitmaps[Num].a_fCoords[2] = V2[0];
    g_stTheBitmaps[Num].a_fCoords[3] = V2[1];
    g_stTheBitmaps[Num].ulWidth = ulWidth;
    g_stTheBitmaps[Num].ulHeight = ulHeight;
    g_stTheBitmaps[Num].p_vBitmapSurface = p_vSurface;
    if (NumeroVp == 0)
        g_stTheBitmaps[Num].ucDestinationViewport = 0xFF;
    else
        g_stTheBitmaps[Num].ucDestinationViewport = NumeroVp - 1;
}

void AGO_vDisplayIcones(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    int i;

    FUN_00470ae0();
    for (i = MAX_ICONES - 1; i >= 0; i--)
    {
        if (i == AGO_g_iIndexOfClippedSprite)
            GAM_fn_vClipFixObject(p_stVpt);

        if ((g_TheIcones[i].Transparency > 0) && (g_TheIcones[i].DestinationViewport == g_ucCurrentViewport))
        {
            GLI_vSetGlobalAlpha((float)g_TheIcones[i].Transparency);
            GLI_g_AnimatedTextureToUse = GLI_xRefreshAnimatedTextureIfNeeded(g_TheIcones[i].Material);
            GLI_vDraw2DSpriteWithPercentAndUVs(p_stVpt,
                                               g_TheIcones[i].Coords[0], g_TheIcones[i].Coords[1],
                                               g_TheIcones[i].Coords[2], g_TheIcones[i].Coords[3],
                                               g_TheIcones[i].UVs[0][0], g_TheIcones[i].UVs[1][0],
                                               g_TheIcones[i].UVs[0][1], g_TheIcones[i].UVs[1][1],
                                               g_TheIcones[i].Material);
        }

        if (i == AGO_g_iIndexOfClippedSprite)
            GAM_fn_vResetClipFixObject(p_stVpt);
    }
    FUN_00470b00();
    GLI_g_AnimatedTextureToUse = 0;
    GLI_vDisplayLifeBars();
    GLI_vDisplayBigBossLifeBars();
    AGO3_DisplayDigitalScore(p_stVpt);
}

void AGO_vDisplayGAUGES(struct GLD_tdstViewportAttributes_* p_stVpt)
{
    int i;
    float diffx;
    float diffy;
    float position;

    AGO_g_b_DisplayingAGOs = 1;

    GLI_vPrepareDisplayingAGOs(p_stVpt);

    if (!fn_bIsEngineInPause() || !g_stEngineStructure.bEngineFrozen)
    {
        AGO_vDisplayIcones(p_stVpt);

        for (i = 0; i < 40; i++)
        {
            if (g_TheGauges[i].Transparency > 0 && g_TheGauges[i].DestinationViewport == g_ucCurrentViewport)
            {
                diffx = g_TheGauges[i].Coords[2] - g_TheGauges[i].Coords[0];
                diffy = g_TheGauges[i].Coords[3] - g_TheGauges[i].Coords[1];

                if (diffx > diffy)
                {
                    position = g_TheGauges[i].Coords[0] + diffx * g_TheGauges[i].Position / 100.0f;
                    GLI_vSetGlobalAlpha((float)g_TheGauges[i].Transparency);
                    GLI_vDraw2DSpriteWithPercent(p_stVpt, g_TheGauges[i].Coords[0], g_TheGauges[i].Coords[1], position, g_TheGauges[i].Coords[3], (void*)g_TheGauges[i].FullMaterial);
                    if (g_TheGauges[i].Position < 100.0f)
                        GLI_vDraw2DSpriteWithPercent(p_stVpt, position, g_TheGauges[i].Coords[1], g_TheGauges[i].Coords[2], g_TheGauges[i].Coords[3], (void*)g_TheGauges[i].EmptyMaterial);
                }
                else
                {
                    position = g_TheGauges[i].Coords[3] - diffy * g_TheGauges[i].Position / 100.0f;
                    GLI_vSetGlobalAlpha((float)g_TheGauges[i].Transparency);
                    GLI_vDraw2DSpriteWithPercent(p_stVpt, g_TheGauges[i].Coords[0], position, g_TheGauges[i].Coords[2], g_TheGauges[i].Coords[3], (void*)g_TheGauges[i].FullMaterial);
                    if (g_TheGauges[i].Position < 100.0f)
                        GLI_vDraw2DSpriteWithPercent(p_stVpt, g_TheGauges[i].Coords[0], g_TheGauges[i].Coords[1], g_TheGauges[i].Coords[2], position, (void*)g_TheGauges[i].EmptyMaterial);
                }
            }
        }

    }

    TXT_vAffiche(p_stVpt, g_fTimeDifference);

    AGO_g_b_DisplayingAGOs = 0;

    if (g_ucCurrentViewport == 0xff)
        ProcessOldMovieEffect();
}

void AGO_fn_vDisplayBitmaps(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    int i;

    for (i = 19; i >= 0; i--)
    {
        if (g_stTheBitmaps[i].p_vBitmapSurface && (g_stTheBitmaps[i].ucDestinationViewport == g_ucCurrentViewport))
        {
            GLI_fn_vBlitSurfaceForBlitInBackBuffer((void *)g_stTheBitmaps[i].p_vBitmapSurface,
                                                   g_stTheBitmaps[i].ulWidth, g_stTheBitmaps[i].ulHeight,
                                                   (long)(p_stVpt->iOffsetPosX + p_stVpt->dwWidth * (g_stTheBitmaps[i].a_fCoords[0] / 100.0f)),
                                                   (long)(p_stVpt->iOffsetPosY + p_stVpt->dwHeight * (g_stTheBitmaps[i].a_fCoords[1] / 100.0f)),
                                                   (long)(p_stVpt->iOffsetPosX + p_stVpt->dwWidth * (g_stTheBitmaps[i].a_fCoords[2] / 100.0f)),
                                                   (long)(p_stVpt->iOffsetPosY + p_stVpt->dwHeight * (g_stTheBitmaps[i].a_fCoords[3] / 100.0f)),
                                                   0);
        }
    }
}

void CreateType8AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
	struct MTH3D_tdstVector_ Pos;
	struct MTH3D_tdstVector_ Direction;
	struct MTH3D_tdstVector_ Pos2;
	MTH_tdxReal fNorm;
	MTH_tdxReal vx,vy;

	AGO_PC_M_vCopyVector(&Pos, p_stPosition);
	Pos.xZ = Pos.xZ + MTH_M_xConstFloatToReal(0.2f);
	AGO_PC_M_vCopyVector(&Pos2, &Pos);
	AGO_PC_M_vCopyVector(&Direction, p_stDirection);

	vx = -(Direction.xY);
	vy = Direction.xX;

	fNorm = MTH_M_xSqrt(MTH_M_xSqrAddSqr(vx, vy));

	if (fNorm >= 0.01f)
	{
		fNorm = MTH_M_xConstFloatToReal(0.4f) / fNorm;
		vx = vx * fNorm;
		vy = vy * fNorm;

		fNorm = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.9f), MTH_M_xConstFloatToReal(0.0f));

 		Pos.xX = Pos.xX + -(vx) + fNorm * Direction.xX;
 		Pos.xY = Pos.xY + -(vy) + fNorm * Direction.xY;

		fNorm = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.9f), MTH_M_xConstFloatToReal(0.0f));
		Pos2.xX = Pos2.xX + vx + fNorm * Direction.xX;
		Pos2.xY = Pos2.xY + vy + fNorm * Direction.xY;

		AGO_vCreatePart( AGO_RAYMAN_PLOUF_SKI ,  &Pos,   &Direction, MTH_M_xLongToReal(200), MTH_M_xConstFloatToReal(0.2f), MTH_M_xConstFloatToReal(0.8f), hVisualMaterial );
		AGO_vCreatePart( AGO_RAYMAN_PLOUF_SKI ,  &Pos2,  &Direction, MTH_M_xLongToReal(200), MTH_M_xConstFloatToReal(0.2f), MTH_M_xConstFloatToReal(0.8f), hVisualMaterial );
	}
}

void CreateType72AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter)
{
    float f;
    float* p1;
    float* p2;
    float scale;
    int i;
    float Pos[3];
    float Direction[3];

    p2 = (float*)&Direction; p2[0] = p_stDirection->xX; p2[1] = p_stDirection->xY; p2[2] = p_stDirection->xZ;

    for (i = 0; i < 3; i++)
    {
        f = FLOAT_RANGED_RANDOM(0.05f, 0.95f);
        Pos[0] = p_stPosition->xX + f * (p_stDirection->xX - p_stPosition->xX);
        Pos[1] = p_stPosition->xY + f * (p_stDirection->xY - p_stPosition->xY);
        Pos[2] = p_stPosition->xZ + f * (p_stDirection->xZ - p_stPosition->xZ);
        scale = FLOAT_RANGED_RANDOM(0.2f, 1.0f);
        AGO_vCreatePart(0x5400, Pos, Direction, parameter, scale, scale, hVisualMaterial);
    }
}

void CreateType52AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter)
{
    float* p1;
    float* p2;
    int i;
    float scale;
    float Pos[3];
    float Direction[3];

    p1 = (float*)&Pos; p1[0] = p_stPosition->xX; p1[1] = p_stPosition->xY; p1[2] = p_stPosition->xZ;
    p2 = (float*)&Direction; p2[0] = p_stDirection->xX; p2[1] = p_stDirection->xY; p2[2] = p_stDirection->xZ;

    for (i = 0; i < 3; i++)
    {
        ((float*)&Pos)[i] = ((float*)p_stPosition)[i] + 4.0f * ((float*)p_stDirection)[i] + (FLOAT_RANGED_RANDOM(-4.0f, 4.0f)) + 0.3f * AGO_gExtraParameter1[i];
        ((float*)&Direction)[i] = AGO_gExtraParameter1[i] + (FLOAT_RANGED_RANDOM(-0.2f, 0.2f));
    }

    scale = FLOAT_RANGED_RANDOM(0.4f, 0.45f);
    AGO_vCreatePart(0x90003, Pos, Direction, 1.0f, scale, scale, hVisualMaterial);
}

void CreateType60AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
	struct MTH3D_tdstVector_ Pos;
	struct MTH3D_tdstVector_ Direction;
	int i;
	MTH_tdxReal scale;

	if (g_DoSmallPlouf)
		return;

	AGO_PC_M_vCopyVector(&Pos, p_stPosition);
	AGO_PC_M_vCopyVector(&Direction, p_stDirection);

	for (i = 0 ; i < 10 ; i++)
	{
		Direction.xX = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-3.0f), MTH_M_xConstFloatToReal(3.0f));
		Direction.xY = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-3.0f), MTH_M_xConstFloatToReal(3.0f));
		Direction.xZ = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(2.0f), MTH_M_xConstFloatToReal(6.0f));
		scale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.03f), MTH_M_xConstFloatToReal(0.05f));
		AGO_vCreatePart( AGO_FALLING | AGO_SHADE_SLOW | AGO_ENDASPLOUF,  &Pos,  &Direction,  Pos.xZ, scale, scale, hVisualMaterial);
	}
}

void CreateType62AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter)
{
    float* p1;
    float* p2;
    float time;
    float scale;
    int i;
    float Pos[3];
    float Direction[3];

    p1 = (float*)&Pos; p1[0] = p_stPosition->xX; p1[1] = p_stPosition->xY; p1[2] = p_stPosition->xZ;
    p2 = (float*)&Direction; p2[0] = p_stDirection->xX; p2[1] = p_stDirection->xY; p2[2] = p_stDirection->xZ;

    for (i = 0; i < 10; i++)
    {
        Direction[0] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        Direction[1] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        Direction[2] = 0.0f;
        scale = FLOAT_RANGED_RANDOM(0.01f, 0.1f);

        time = g_DoSmallPlouf ? FLOAT_RANGED_RANDOM(0.2f, 1.0f) : FLOAT_RANGED_RANDOM(1.0f, 3.0f);

        AGO_vCreatePart(0x10003, Pos, Direction, time, scale, scale, hVisualMaterial);
    }
}

void CreateType35AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    float sin1;
    float cos1;
    float Mul2;
    float Mul1;
    float Pos[3];
    float Direction[3];
    struct MTH3D_tdstVector_ stV2;
    struct MTH3D_tdstVector_ stV3;
    struct MTH3D_tdstVector_ stV1;
    stV1.xX = p_stPosition->xX - p_stDirection->xX;
    stV1.xY = p_stPosition->xY - p_stDirection->xY;
    stV1.xZ = p_stPosition->xZ - p_stDirection->xZ;
    Mul1 = stV1.xX * stV1.xX + stV1.xY * stV1.xY + stV1.xZ * stV1.xZ;
    Mul1 = 1.0f / MTH_M_xSqrt(Mul1);
    stV1.xX *= Mul1;
    stV1.xY *= Mul1;
    stV1.xZ *= Mul1;
    AGO_Define_OrthogonalVectors(&stV1, &stV2, &stV3);
    Mul1 = FLOAT_RANGED_RANDOM(-6.28f, 6.28f);
    cos1 = (float)cos(Mul1);
    sin1 = (float)sin(Mul1);
    stV1.xX = cos1 * stV2.xX + sin1 * stV3.xX;
    stV1.xY = cos1 * stV2.xY + sin1 * stV3.xY;
    stV1.xZ = cos1 * stV2.xZ + sin1 * stV3.xZ;
    Mul2 = stV1.xX * stV1.xX + stV1.xY * stV1.xY + stV1.xZ * stV1.xZ;
    if (Mul2 < 1.0f && AGO_g_OddFrame)
        Mul2 = Mul2 * parameter;
    else
        Mul2 = parameter * (1.0f / MTH_M_xSqrt(Mul2));
    Pos[0] = p_stDirection->xX + Mul2 * stV1.xX;
    Pos[1] = p_stDirection->xY + Mul2 * stV1.xY;
    Pos[2] = p_stDirection->xZ + Mul2 * stV1.xZ;
    Direction[0] = p_stPosition->xX;
    Direction[1] = p_stPosition->xY;
    Direction[2] = p_stPosition->xZ;
    AGO_vCreatePart(0x4000000a, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 2.0f, 0.9f, 0.9f, hVisualMaterial);
}

void CreateType15AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection,
                     void *hVisualMaterial, MTH_tdxReal parameter)
{
	struct MTH3D_tdstVector_ Pos;
	struct MTH3D_tdstVector_ Direction;
	MTH_tdxReal scale;
	int i,j;
	MTH_tdxReal offset,offset2;

	for (i = 8 ; i ; i--)
	{
		g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.2f), MTH_C_3);
		offset = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.5f), MTH_M_xConstFloatToReal(0.8f));
		offset2 = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.5f), MTH_M_xConstFloatToReal(2.2f)) * parameter;
		scale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.8f), MTH_M_xConstFloatToReal(1.5f));

		for (j = 0 ; j < 3 ; j++)
		{
			(&Direction.xX)[j] = (&p_stDirection->xX)[j] * offset2;
			(&Pos.xX)[j] = (&p_stPosition->xX)[j] + offset * (&p_stDirection->xX)[j];
		}

		AGO_vCreatePart( AGO_MOVING_AND_SLOWING | AGO_SHADE_FAST,  &Pos,  &Direction,  offset2 , scale, scale, hVisualMaterial );
	}
}

void CreateType158AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection,
                      void *hVisualMaterial, MTH_tdxReal parameter)
{
	struct MTH3D_tdstVector_ Pos;
	struct MTH3D_tdstVector_ Direction;
	MTH_tdxReal scale;
	int i, j;
	MTH_tdxReal offset2;

	for (i = 8 ; i ; i--)
	{
		g_AGO_AnimTimeScale=FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.2f), MTH_M_xConstFloatToReal(3.0f));
		offset2 = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(4.0f), MTH_M_xConstFloatToReal(6.5f));
		scale = parameter;

		for (j = 0 ; j < 3 ; j++)
		{
			(&Direction.xX)[j] = (&p_stDirection->xX)[j] * offset2 + (&p_stDirection->xX)[j] * FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-1.5f), MTH_M_xConstFloatToReal(1.5f));
			(&Pos.xX)[j] = (&p_stPosition->xX)[j] + FLOAT_RANGED_RANDOM(MTH_C_ZERO, MTH_M_xConstFloatToReal(0.3f)) * (&p_stDirection->xX)[j];
		}

		AGO_vCreatePart( AGO_MOVING   | AGO_SHADE_MID | AGO_SCALING_SLOW,  &Pos,  &Direction,  offset2 , scale, scale, hVisualMaterial );
	}
}

void CreateType21AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter)
{
    struct AGO_Part_* p;
    float fTemp;
    int i, j;
    float Pos[3];
    float Direction[3];
    static float Offset;

    fTemp = 1.0f / parameter;

    for (j = 0; j < 3; j++) Direction[j] = fTemp * (((float*)p_stDirection)[j] - ((float*)p_stPosition)[j]);

    for (i = 0; i < parameter; i++)
    {
        for (j = 0; j < 3; j++) Pos[j] = ((float*)p_stPosition)[j] + ((float)i + Offset) * Direction[j];

        p = AGO_vCreatePart(0x6000, Pos, NULL, 2.0f, 0.7f, 0.7f, hVisualMaterial);
        if (p) p->Transparency = 400.0f;
    }
    Offset += 6.123456f * g_fTimeDifference;
    while (Offset >= 1.0f) Offset -= 1.0f;
}

void FUN_004a1580(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    float a3_fPos[3];
    float a3_fDir[3];
    struct AGO_Part_ *p;

    *(struct MTH3D_tdstVector_ *)a3_fPos = *p_stPosition;
    *(struct MTH3D_tdstVector_ *)a3_fDir = *p_stDirection;
    p = AGO_vCreatePart(0x7000F000, (struct MTH3D_tdstVector_ *)a3_fPos, (struct MTH3D_tdstVector_ *)a3_fDir, 2.0f, 0.7f, 0.7f, hVisualMaterial);
    if (p)
        p->Transparency = 400.0f;
}

void CreateType65AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter)
{
    float* p1;
    float* p2;
    float scale;
    float Pos[3];
    float Direction[3];

    p1 = (float*)&Pos; p1[0] = p_stPosition->xX; p1[1] = p_stPosition->xY; p1[2] = p_stPosition->xZ;
    p2 = (float*)&Direction; p2[0] = p_stDirection->xX; p2[1] = p_stDirection->xY; p2[2] = p_stDirection->xZ;

    Direction[0] = 0.0f;
    Direction[1] = 1.0f;
    Direction[2] = 0.0f;

    scale = FLOAT_RANGED_RANDOM(0.1f, 0.15f);

    AGO_vCreatePart(12, Pos, Direction, 3.0f * parameter, scale, scale, hVisualMaterial);
}

void CreateType28AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection,
                       void *hVisualMaterial, float parameter)
{
	struct MTH3D_tdstVector_ Pos;
	struct MTH3D_tdstVector_ Direction;
	MTH_tdxReal scale;

	LIMIT_AGO_TO_EVERY(MTH_M_xConstFloatToReal(0.05f));

	Pos.xX = p_stPosition->xX + MTH_C_8 * p_stDirection->xX + FLOAT_RANGED_RANDOM(-MTH_C_4, MTH_C_4);
	Pos.xY = p_stPosition->xY + MTH_C_8 * p_stDirection->xY + FLOAT_RANGED_RANDOM(-MTH_C_4, MTH_C_4);
	Pos.xZ = p_stPosition->xZ + MTH_C_8 * p_stDirection->xZ + FLOAT_RANGED_RANDOM(-MTH_C_5, -MTH_C_4);
	scale = FLOAT_RANGED_RANDOM(parameter * MTH_M_xConstFloatToReal(0.20f), parameter * MTH_M_xConstFloatToReal(0.25f));
	Direction.xX = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
	Direction.xY = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
	Direction.xZ = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(2.5f), MTH_M_xConstFloatToReal(4.5f));
	AGO_vCreatePart( AGO_ZELDA |  AGO_MOVINGSINXYUP |  AGO_APPEAR,  &Pos,  &Direction,  MTH_C_Inv2, scale, scale, hVisualMaterial );
}

void CreateType67AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection,
                       void *hVisualMaterial, float parameter)
{
	struct MTH3D_tdstVector_ Pos;
	struct MTH3D_tdstVector_ Direction;
	MTH_tdxReal scale;

	LIMIT_AGO_TO_EVERY(MTH_M_xConstFloatToReal(0.05f));

	Pos.xX = p_stPosition->xX + MTH_C_8 * p_stDirection->xX + MTH_C_2 * FLOAT_RANGED_RANDOM(-MTH_C_4, MTH_C_4);
	Pos.xY = p_stPosition->xY + MTH_C_8 * p_stDirection->xY + MTH_C_2 * FLOAT_RANGED_RANDOM(-MTH_C_4, MTH_C_4);
	Pos.xZ = p_stPosition->xZ + MTH_C_8 * p_stDirection->xZ + MTH_C_2 * FLOAT_RANGED_RANDOM(-MTH_C_5, -MTH_C_4);
	scale = FLOAT_RANGED_RANDOM(MTH_M_xMul(parameter, MTH_M_xConstFloatToReal(0.10f)), MTH_M_xMul(parameter, MTH_M_xConstFloatToReal(0.15f)));
	Direction.xX = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
	Direction.xY = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
	Direction.xZ = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(2.5f), MTH_M_xConstFloatToReal(4.5f));
	AGO_vCreatePart( AGO_ENDASPLOUF | AGO_ZELDA |  AGO_MOVINGSINXYUP |  AGO_APPEAR,  &Pos,  &Direction,  MTH_C_Inv2, scale, scale, hVisualMaterial );
}

void CreateType104AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial)
{
    float* p1;
    float* p2;
    int i;
    float Pos[3];
    float Direction[3];

    p1 = (float*)&Pos; p1[0] = p_stPosition->xX; p1[1] = p_stPosition->xY; p1[2] = p_stPosition->xZ;
    p2 = (float*)&Direction; p2[0] = p_stDirection->xX; p2[1] = p_stDirection->xY; p2[2] = p_stDirection->xZ;

    for (i = 0; i < 10; i++)
    {
        Direction[0] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        Direction[1] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        Direction[2] = 0.0f;
        AGO_vCreatePart(0x10001, Pos, Direction, FLOAT_RANGED_RANDOM(1.0f, 3.0f), 0.0f, 0.0f, hVisualMaterial);
    }
}

int __cdecl AGO_CompareVector(struct MTH3D_tdstVector_ *v1, struct MTH3D_tdstVector_ *v2)
{
	int i;

	for (i = 0 ; i < 3 ; i++)
		if ((&v1->xX)[i] != (&v2->xX)[i])
			return 0;
	return 1;
}

void AGO_vTransformHandVector(MTH_tdxReal *Position, MTH_tdxReal *Direction)
{
	MTH_tdxReal other[3];
	Position[0] = Position[0] + Direction[0] * MTH_M_xConstFloatToReal(0.13f);
	Position[1] = Position[1] + Direction[1] * MTH_M_xConstFloatToReal(0.13f);
	Position[2] = Position[2] + Direction[2] * MTH_M_xConstFloatToReal(0.1f) + MTH_M_xConstFloatToReal(0.2f);

	other[0] = Direction[1];
	other[1] = -Direction[0];
	other[2] = MTH_C_ZERO;

	Position[0] = Position[0] + other[0] * MTH_M_xConstFloatToReal(0.3f);
	Position[1] = Position[1] + other[1] * MTH_M_xConstFloatToReal(0.3f);
}

void FUN_004a2430(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    float a3_fSpeed[3];
    float a3_fPos[3];
    struct AGO_Part_ *p;

    Copy_a3f_Array(a3_fPos, p_stPosition);
    a3_fSpeed[0] = 0.0f;
    a3_fSpeed[1] = 0.0f;
    a3_fSpeed[2] = 0.0f;
    g_AGO_AnimTimeScale = p_stDirection->xZ;
    p = AGO_vCreatePart(0x100705, (struct MTH3D_tdstVector_ *)a3_fPos, (struct MTH3D_tdstVector_ *)a3_fSpeed, parameter, p_stDirection->xX, p_stDirection->xX, hVisualMaterial);
    if (p)
        p->a2_fScaleSpeed[0] = p->a2_fScaleSpeed[1] = p_stDirection->xY;
}

void CreateType13AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter)
{
    float* p1;
    float* p2;
    float fScaleX;
    float fScaleY;
    struct AGO_Part_* p;
    float Pos[3];
    float Direction[3];

    if (!AGO_bPrevAGOWasExtraParam)
    {
        AGO_gExtraParameter1[0] = 1.0f;
        AGO_gExtraParameter1[1] = p_stDirection->xZ;
    }

    p1 = (float*)&Pos; p1[0] = p_stPosition->xX; p1[1] = p_stPosition->xY; p1[2] = p_stPosition->xZ;
    p2 = Direction; p2[0] = p_stDirection->xX;
    p2[1] = p_stDirection->xY;
    p2[2] = 0.0f;

    fScaleX = p_stDirection->xZ;
    fScaleY = AGO_gExtraParameter1[1];

    p = AGO_vCreatePart(0x3000c703, Pos, Direction, parameter, 0.01f, 0.01f, hVisualMaterial);
    if (p)
    {
        p->a2_fScaleSpeed[0] = fScaleX;
        p->a2_fScaleSpeed[1] = fScaleY;
        p->fShadeSpeed = 255.0f / AGO_gExtraParameter1[0];
        p->Transparency = 255.0f + parameter * p->fShadeSpeed;
    }
}

void FUN_004a2790(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    float a3_fSpeed[3];
    float a3_fPos[3];

    Copy_a3f_Array(a3_fPos, p_stPosition);
    a3_fSpeed[0] = p_stDirection->xX;
    a3_fSpeed[1] = p_stDirection->xY;
    a3_fSpeed[2] = 0.0f;
    AGO_vCreatePart(0x30200000, (struct MTH3D_tdstVector_ *)a3_fPos, (struct MTH3D_tdstVector_ *)a3_fSpeed, 1.0f, parameter, parameter, hVisualMaterial);
}

void CreateType17AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    unsigned int ulCpt;
    float fPosAlea;
    float fScale;
    struct AGO_Part_ * p;
    float Pos[3];
    float Direction[3];
    struct MTH3D_tdstVector_ Direction2;
    if (!AGO_bPrevAGOWasExtraParam)
    {
        AGO_gExtraParameter1[0] = 1.0f;
        AGO_gExtraParameter1[1] = 1.0f;
        AGO_gExtraParameter1[2] = 0.5f;
        AGO_gExtraParameter2[0] = 4.0f;
        AGO_gExtraParameter2[1] = 255.0f;
        AGO_gExtraParameter2[2] = 1.0f;
        AGO_gExtraFloatParameter = 0.0f;
    }
    Direction[0] = 0.0f;
    Direction[1] = 0.0f;
    Direction[2] = 2.0f * AGO_gExtraFloatParameter;
    Direction2 = *p_stDirection;
    MTH3D_M_vNormalizeVector(&Direction2, &Direction2);
    g_AGO_AnimTimeScale = AGO_gExtraParameter2[2];
    ulCpt = (unsigned int)parameter;
    for (; ulCpt != 0; ulCpt--)
    {
        fPosAlea = FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[0], AGO_gExtraParameter1[0]);
        Pos[0] = p_stPosition->xX - fPosAlea * Direction2.xY;
        Pos[1] = p_stPosition->xY + fPosAlea * Direction2.xX;
        Pos[2] = p_stPosition->xZ;
        fScale = AGO_gExtraParameter1[1] + (FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[2], AGO_gExtraParameter1[2]));
        p = AGO_vCreatePart(0xc703, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 2.0f, fScale, fScale, hVisualMaterial);
        if (p)
        {
            p->a2_fScaleSpeed[0] = AGO_gExtraFloatParameter;
            p->a2_fScaleSpeed[1] = AGO_gExtraFloatParameter;
            p->fShadeSpeed = 255.0f / AGO_gExtraParameter2[0];
            p->Transparency = AGO_gExtraParameter2[1];
        }
    }
}

void CreateType18AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    float angle;
    int Number;
    int i;
    float cos1;
    float sin1;
    float scale;
    float fRadius;
    struct AGO_Part_ * p;
    float Pos[3];
    float Direction[3];
    if (!AGO_bPrevAGOWasExtraParam)
    {
        AGO_gExtraParameter1[0] = 1.05f;
        AGO_gExtraParameter1[1] = 0.25f;
        AGO_gExtraParameter1[2] = 1.0f;
        AGO_gExtraParameter2[0] = 100.0f;
        AGO_gExtraParameter2[1] = 160.0f;
        AGO_gExtraParameter2[2] = 1.53f;
        AGO_gExtraFloatParameter = 0.0f;
    }
    fRadius = p_stDirection->xX;
    Number = (int)parameter;
    for (i = 0; i < Number; i++)
    {
        angle = 6.2832f * (float)i / (float)Number;
        cos1 = (float)cos(angle);
        sin1 = (float)sin(angle);
        g_AGO_AnimTimeScale = AGO_gExtraParameter1[0] + (FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[1], AGO_gExtraParameter1[1]));
        Pos[0] = p_stPosition->xX + fRadius * cos1;
        Pos[1] = p_stPosition->xY + fRadius * sin1;
        Pos[2] = p_stPosition->xZ;
        Direction[0] = AGO_gExtraParameter1[2] * cos1 * fRadius;
        Direction[1] = AGO_gExtraParameter1[2] * sin1 * fRadius;
        Direction[2] = AGO_gExtraParameter2[2];
        scale = p_stDirection->xY + (FLOAT_RANGED_RANDOM(-p_stDirection->xZ, p_stDirection->xZ));
        p = AGO_vCreatePart(0xc703, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        if (p)
        {
            p->a2_fScaleSpeed[0] = AGO_gExtraFloatParameter;
            p->a2_fScaleSpeed[1] = AGO_gExtraFloatParameter;
            p->Transparency = AGO_gExtraParameter2[1];
            p->fShadeSpeed = 255.0f / AGO_gExtraParameter2[0];
        }
    }
}

void CreateType25AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter)
{
    float* p2;
    float* p1;
    unsigned int ulCpt;
    struct AGO_Part_* p;
    float scale;
    float Pos[3];
    float Direction[3];

    if (!AGO_bPrevAGOWasExtraParam)
    {
        AGO_gExtraParameter1[0] = 1.0f;
        AGO_gExtraParameter1[1] = 1.0f;
        AGO_gExtraParameter1[2] = 1.0f;
        AGO_gExtraParameter2[0] = 2.0f;
        AGO_gExtraParameter2[1] = 255.0f;
        AGO_gExtraParameter2[2] = 0.5f;
        AGO_gExtraMaterial = (int)hVisualMaterial;
        AGO_gExtraFloatParameter = 0.0f;
    }

    ulCpt = (unsigned int)parameter;
    while (ulCpt--)
    {
        p1 = (float*)&Pos; p1[0] = p_stPosition->xX; p1[1] = p_stPosition->xY; p1[2] = p_stPosition->xZ;
        Pos[2] += AGO_gExtraParameter1[1] * (FLOAT_RANGED_RANDOM(-0.2f, 0.2f));

        Direction[0] = AGO_gExtraParameter1[2] * (FLOAT_RANGED_RANDOM(0.0f, 0.3f));
        Direction[1] = AGO_gExtraParameter1[0] * (FLOAT_RANGED_RANDOM(16.0f, 20.0f));
        Direction[2] = p_stDirection->xY * (FLOAT_RANGED_RANDOM(0.4f, 0.6f));
        scale = p_stDirection->xX * (FLOAT_RANGED_RANDOM(0.4f, 0.6f));
        p = AGO_vCreatePart(0xc014, Pos, Direction, 0.5f, scale, p_stDirection->xZ, hVisualMaterial);
        if (p)
        {
            p->a2_fScaleSpeed[0] = AGO_gExtraParameter2[2];
            p->Transparency = AGO_gExtraParameter2[1];
            p->fShadeSpeed = 255.0f / AGO_gExtraParameter2[0];
            p->AdditionnalMaterial = AGO_gExtraMaterial;
            p->a3_fAdditionnalVector[0] = Direction[0];
            p->a3_fAdditionnalVector[1] = 40.0f + AGO_gExtraFloatParameter;
            if (p->a3_fAdditionnalVector[1] < 0.0f)
                p->a3_fAdditionnalVector[1] = 0.0f;
        }
    }
}

void AGO_Define_OrthogonalVectors(struct MTH3D_tdstVector_ *p_stDirection, struct MTH3D_tdstVector_ *p_stV1, struct MTH3D_tdstVector_ *p_stV2)
{
	struct MTH3D_tdstVector_ stV1, stV2, stV3;
	MTH_tdxReal xNorm1, xNorm2, xNorm3;

	stV1.xX = (-(p_stDirection->xY)); stV1.xY = p_stDirection->xX; stV1.xZ = MTH_C_ZERO;
	stV2.xX = (-(p_stDirection->xZ)); stV2.xY = MTH_C_ZERO; stV2.xZ = p_stDirection->xX;
	stV3.xX = MTH_C_ZERO; stV3.xY = (-(p_stDirection->xZ)); stV3.xZ = p_stDirection->xY;

	xNorm1 = stV1.xX * stV1.xX + stV1.xY * stV1.xY + stV1.xZ * stV1.xZ;
	xNorm2 = stV2.xX * stV2.xX + stV2.xY * stV2.xY + stV2.xZ * stV2.xZ;
	xNorm3 = stV3.xX * stV3.xX + stV3.xY * stV3.xY + stV3.xZ * stV3.xZ;

	if (MTH_M_bGreater(xNorm3, xNorm1))
	{
		stV1.xX = stV3.xX;
		stV1.xY = stV3.xY;
		stV1.xZ = stV3.xZ;
		xNorm1 = xNorm3;
	}
	if (MTH_M_bGreater(xNorm2, xNorm1))
	{
		stV1.xX = stV2.xX;
		stV1.xY = stV2.xY;
		stV1.xZ = stV2.xZ;
		xNorm1 = xNorm2;
	}

	xNorm1 = MTH_C_ONE / MTH_M_xSqrt(xNorm1);
	stV1.xX = stV1.xX * xNorm1;
	stV1.xY = stV1.xY * xNorm1;
	stV1.xZ = stV1.xZ * xNorm1;

	p_stV2->xX = p_stDirection->xY * stV1.xZ - p_stDirection->xZ * stV1.xY;
	p_stV2->xY = p_stDirection->xZ * stV1.xX - p_stDirection->xX * stV1.xZ;
	p_stV2->xZ = p_stDirection->xX * stV1.xY - p_stDirection->xY * stV1.xX;

	p_stV1->xX = stV1.xX;
	p_stV1->xY = stV1.xY;
	p_stV1->xZ = stV1.xZ;
}

void AGO_Define_OrthogonalVectorsV1Flat(struct MTH3D_tdstVector_* p_stDirection, struct MTH3D_tdstVector_* p_stV1, struct MTH3D_tdstVector_* p_stV2)
{
    float fNorm1;
    struct MTH3D_tdstVector_ stV;
    stV.xX = -p_stDirection->xY;
    stV.xY = p_stDirection->xX;
    stV.xZ = 0.0f;
    fNorm1 = stV.xX * stV.xX + stV.xY * stV.xY + stV.xZ * stV.xZ;
    AGO_MTH_INVSQRT_TO(fNorm1);
    stV.xX *= fNorm1;
    stV.xY *= fNorm1;
    stV.xZ *= fNorm1;
    p_stV2->xX = p_stDirection->xY * stV.xZ - p_stDirection->xZ * stV.xY;
    p_stV2->xY = p_stDirection->xZ * stV.xX - p_stDirection->xX * stV.xZ;
    p_stV2->xZ = p_stDirection->xX * stV.xY - p_stDirection->xY * stV.xX;
    p_stV1->xX = stV.xX;
    p_stV1->xY = stV.xY;
    p_stV1->xZ = stV.xZ;
}

void AGO_vTrianglesInit(void)
{
    g_NbAGO_Triangles = 0;
}

#define AGO_TRI_FADE 0x00002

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
    if (Parameter & 0x02)
        p->type |= AGO_TRI_FADE;
}

void AGO_vDisplayTriangles(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct AGO_Triangles_ *p;
    int i;

    g_AGO_NbEngineFramesSinceStart++;

    for (i = 0; i < g_NbAGO_Triangles; i++)
    {
        p = &(g_pAGO_Triangles[i]);

        if (p->type & AGO_TRI_FADE)
        {
            p->fTransparency=255.0f-255.0f*((float)(g_AGO_NbEngineFramesSinceStart-p->CreationTime-1))/((float)(p->DelayTime));
        }

        GLI_vSetGlobalAlpha(p->fTransparency);

        GLI_vDisplayWorldTriangle(
            p_stVpt,
            p->c,
            p->uv,
            p->VisualMaterial);

        if (g_AGO_NbEngineFramesSinceStart-p->CreationTime>=p->DelayTime)
        {
            p->type|=0x80000000;
        }
    }

    i = 0;
    while (i < g_NbAGO_Triangles)
    {
        p = &(g_pAGO_Triangles[i]);

        if (p->type & 0x80000000)
        {
            int j;
            struct AGO_Triangles_ *p1;
            struct AGO_Triangles_ *p2;

            for (j = i + 1; j < g_NbAGO_Triangles; j++)
            {
                p1 = &(g_pAGO_Triangles[j - 1]);
                p2 = &(g_pAGO_Triangles[j]);
                memcpy(p1, p2, sizeof(struct AGO_Triangles_));
            }

            g_NbAGO_Triangles--;
        }
        else i++;
    }
}

void AGO_vClearUnwanted110AGOsForDemos(void)
{
    unsigned int i;
    struct AGO_Part_* p;

    for (i = 0; i < g_ulNumberOfAgos; i++)
    {
        p = &g_AGO[i];
        if (((p->ulType & 0xff) == 17) && ((p->ulType & 0x1000000) != 0x1000000))
        {
            p->ulType |= 0x1000000;
        }
    }

    AGO_vDestroyAllParts();
}

void LUM_vInit(void)
{
    LUM_g_fSquaredDistance = 4.0f;
    LUM_g_NumberOfActiveLums = 0;
    LUM_g_NumberOfLums = 0;
    LUM_g_pMaterial = 0;
}

void LUM_vAddLum(float *pPosition, void *hVisualMaterial, float fDistance)
{
    if (LUM_g_NumberOfLums < 150)
    {
        LUM_g_LumPositions[LUM_g_NumberOfLums][0] = pPosition[0];
        LUM_g_LumPositions[LUM_g_NumberOfLums][1] = pPosition[1];
        LUM_g_LumPositions[LUM_g_NumberOfLums][2] = pPosition[2];
        LUM_g_LumPositions[LUM_g_NumberOfLums][3] = 1.0f;
        LUM_g_LumActivity[LUM_g_NumberOfLums] = 1;
        LUM_g_fSquaredDistance = fDistance * fDistance;
        LUM_g_NumberOfLums++;
        LUM_g_NumberOfActiveLums++;
        LUM_g_pMaterial = hVisualMaterial;
    }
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

void FUN_004a7c30(struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    unsigned long i;

    GLI_vEndWorldSprites();
    if (LUM_g_NumberOfLums != 0)
    {
        GLI_vSetGlobalAlpha(255.0f);
        for (i = 0; i < LUM_g_NumberOfLums; i++)
        {
            if (LUM_g_LumActivity[i])
                GLI_vDrawWorldSpriteOpt((struct MTH3D_tdstVector_ *)LUM_g_LumPositions[i], LUM_g_pMaterial, 1.0f, 1.0f, _p_stViewport, 1);
        }
        GLI_vEndWorldSprites();
    }
}

void FUN_004a7ca0(void)
{
    AGO_g_NbFootSteps = 0;
}
