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
#include "GLI/Specif/PC_DrawObj.h"

__inline void AGO_vCrossProductVector4D(struct MTH4D_tdstVector_* p_stDst, struct MTH4D_tdstVector_* p_stA, struct MTH4D_tdstVector_* p_stB);
__inline float AGO_xDotProductVector4D(struct MTH4D_tdstVector_* p_stA, struct MTH4D_tdstVector_* p_stB);

#define EXPLOSION_SPEED MTH_M_xLongToReal(3)

void __stdcall SND_fn_vSetNearestMicro(long bNearest);
void FUN_00499690(struct MTH3D_tdstVector_ *p_stPosition, float parameter);
void FUN_004996c0(struct MTH3D_tdstVector_ *p_stPosition, int lValue, float parameter);
void FUN_00499700(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection);
void TestAddAGOLight(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct MTH3D_tdstVector_ *_p_stPosition, struct GEO_tdstColor_ *_p_stColor, float _xFar);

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

#define AGO_G				MTH_M_xConstFloatToReal(9.81f)
#define AGO_G_SLOW			MTH_M_xConstFloatToReal(3.50f)

#define AGO_TYPEMASK		0x000000FF
#define AGO_STILL			0x00000000
#define AGO_FALLING			0x00000001
#define AGO_SINUSING		0x00000002
#define AGO_MOVING			0x00000003
#define AGO_GEISER			0x00000004
#define AGO_FALLING_SLOW	0x00000005
#define AGO_ROTATING_SLOW	0x00000006
#define AGO_MOVINGSINXY		0x00000007
#define AGO_SPIRALE			0x00000008
#define AGO_MOVING_AND_SLOWING 0x00000009
#define AGO_GOINGTO			0x0000000A
#define AGO_MOVINGSINXYUP	0x0000000B
#define AGO_2DSPIRALE		0x0000000C
#define AGO_FASEGOINGTO		0x0000000E
#define AGO_FIREWORKS		0x0000000F
#define AGO_FALLING_MEGAFAST 0x00000010
#define AGO_FRAME			0x00000011
#define AGO_GOTO			0x00000012

#define AGO_GOTO_STEP		MTH_M_xLongToReal(9)

#define AGO_SCALEMASK			0x00000F00
#define AGO_SCALING_SLOW		0x00000100
#define AGO_SCALING_MID			0x00000200
#define AGO_SCALING_FAST		0x00000300
#define AGO_SCALING_FASTEST		0x00000400
#define AGO_UNSCALING_FAST		0x00000500
#define AGO_UNSCALING_SLOW		0x00000600
#define AGO_UNSCALING_FASTEST	0x00000700
#define AGO_SCALING_MEGASLOW	0x00000800
#define AGO_SCALING_MEGAFASTY	0x00000900
#define AGO_SCALING_XTOY		0x00000A00
#define AGO_SCALING_YTOX		0x00000B00
#define AGO_SCALING_YTOX2		0x00000D00
#define AGO_BIG_RANDOM_SCALE	0x00000E00
#define AGO_SMALL_RANDOM_SCALE	0x00000F00

#define AGO_SHADEMASK		0x0000F000
#define AGO_SHADE_SLOW		0x00001000
#define AGO_SHADE_MID 		0x00002000
#define AGO_SHADE_FAST		0x00003000
#define AGO_SHADE_FASTEST   0x00004000
#define AGO_SHADE_MEGAFAST  0x00005000
#define AGO_SHADE_TWOFRAMES	0x00006000
#define AGO_APPEAR			0x00007000
#define AGO_WAIT			0x00008000
#define AGO_RANDOM_SHADE	0x00009000
#define AGO_UNSHADE			0x0000A000

#define AGO_TIMELIMITED		0x00010000
#define AGO_ENDASPLOUF		0x00020000
#define AGO_ZLIMITED		0x00040000
#define AGO_ZELDA			0x00080000
#define AGO_MUSTDIE			0x01000000
#define AGO_FOLLOWZ			0x02000000
#define AGO_LOOPANIM		0x04000000
#define AGO_BASEDSCALE		0x08000000

#define AGO_GEOMETRY_TYPE_MASK	0xF0000000
#define AGO_XYPLAN				0x10000000
#define AGO_ORTHOPLAN			0x20000000
#define AGO_ORIENTEDXYPLAN		0x30000000
#define AGO_REMANANCE			0x40000000
#define AGO_REMANANCE2			0x50000000
#define AGO_REMANANCE3			0x60000000

#define MAX_NUMBER_OF_ZELDA_AGOS	35

#define AGO_RAYMAN_PLOUF (AGO_STILL | AGO_XYPLAN | AGO_SCALING_FAST   |  AGO_SHADE_FAST)
#define AGO_RAYMAN_SMALL_PLOUF (AGO_STILL | AGO_XYPLAN | AGO_SCALING_SLOW |  AGO_SHADE_FAST)
#define AGO_RAYMAN_PLOUF_SKI (AGO_STILL | AGO_ORIENTEDXYPLAN | AGO_SCALING_SLOW |  AGO_SHADE_MEGAFAST)

#define LIMIT_AGO_TO_EVERY(timelimit) \
{ \
	static MTH_tdxReal NextBubble;					 \
	g_ffFrameTime = AGO_fGetTimeInSeconds();			 \
	if ((g_AGO_MustReinitStaticVars) || (NextBubble == MTH_C_ZERO)) NextBubble = g_ffFrameTime;	 \
	if (NextBubble > g_ffFrameTime) return;			 \
	NextBubble = g_ffFrameTime + timelimit;				 \
}

#define AGO_PC_M_vCopyVector(VectDest, VectA) \
{ \
	MTH_tdxReal *pfDest = (MTH_tdxReal *)(VectDest); \
	MTH_tdxReal *pfSrc = (MTH_tdxReal *)(VectA); \
	*pfDest++ = *pfSrc++; \
	*pfDest++ = *pfSrc++; \
	*pfDest++ = *pfSrc++; \
}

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

#define AGO_vVectorMulAdd(pfdest, pfsrc, mul) AGO_vVectorMulAddInternal((MTH_tdxReal *)(pfdest), (MTH_tdxReal *)(pfsrc), (MTH_tdxReal)(mul))

#define AGO_TRI_FADE 0x00002

MTH_tdxReal AGO_fGetTimeInSeconds(void);
void __cdecl InitGauges(void);
void __cdecl InitIcones(void);
void FUN_0049dde0(void);
void AGO_vDisplayPart(unsigned int ulPartNumber, struct GLD_tdstViewportAttributes_ *_p_stViewport);
void AGO_vProcessPart(unsigned int ulPartNumber, struct GLD_tdstViewportAttributes_ *_p_stViewport);
void AGO_vAddParticle(unsigned int PartType, struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter);
void AGO_vAddParticleContd(unsigned int PartType, struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter);
void AGO_Define_OrthogonalVectors(struct MTH3D_tdstVector_ *p_stDirection, struct MTH3D_tdstVector_ *p_stV1, struct MTH3D_tdstVector_ *p_stV2);
void AGO_vTrianglesInit(void);
void AGO_vCreateTriangle(float* c1, float* c2, float* c3, void* VisualMat, float U1, float V1, float U2, float V2, float U3, float V3, float DelayTime, unsigned int Parameter);
void AGO_vDisplayTriangles(struct GLD_tdstViewportAttributes_ *p_stVpt);
void LUM_vInit(void);
void LUM_vAddLum(float *pPosition, void *hVisualMaterial, float fDistance);
unsigned int LUM_TestPosition(float* pPosition);
void FUN_004a7c30(struct GLD_tdstViewportAttributes_ *_p_stViewport);
void FUN_004a7ca0(void);
void AGO_vCreateFootStep(float* Pos, float* Direction, struct MTH4D_tdstVector_ Normal, void* hVisualMaterial);
void FUN_004a7f00(void);
void FUN_004a7f50(struct GLD_tdstViewportAttributes_ *_p_stViewport);

float g_a3f_WindDirection[3] = { -0.5f, 0.5f, 0.0f };
int g_AGO_MustReinitStaticVars = 1;
int AGO_g_iIndexOfClippedSprite = -1;
char g_bCanResize2DSpriteWithPercentAccordingToViewportRatio = 1;
int g_pHeatSFXMaterial = NULL;
unsigned int g_ulNumberOfAgos = 0;
int AGO_g_OddFrame = 0;
char AGO_bPrevAGOWasExtraParam = 0;
int g_AGO_PloufMaterial = NULL;
int AGO_gExtraMaterial = NULL;
int AGO_g_BigRainMaterial = 0;
int AGO_g_WaterLightMaterial = 0;
unsigned char g_bUsingMapMondeAGOs = 0;
int AGO_g_b_DisplayingAGOs = 0;
int AGO_g_pCurrentMaterial = NULL;
char g_bForceWhiteFog = 0;
char g_DoSmallPlouf = 0;
float g_ffFrameTime = MTH_C_ZERO;
float g_ffLastFrameTime = MTH_C_ZERO;
float g_fTimeDifference = MTH_C_ZERO;
int g_NumberOfZeldaAgos = 0;
float g_fNextPlouf = MTH_C_ZERO;
char AGO_g_MainCharacterPreviousPositionIsValid = 0;
int AGO_g_VisualMaterialForAuras = NULL;
int HasAGO2BeenInit = 0;
unsigned int g_NbAGO_Triangles = 0;
unsigned int g_AGO_NbEngineFramesSinceStart = 0;
unsigned int AGO_g_NbFootSteps = 0;
int LUM_g_pMaterial;
struct MTH3D_tdstVector_ AGO_g_stMainCharacterFinalPosition;
float AGO_gExtraParameter2[3];
float AGO_gExtraParameter1[3];
unsigned int LUM_g_NumberOfActiveLums;
float LUM_g_fSquaredDistance;
char LUM_g_LumActivity[150];
float LUM_g_LumPositions[150][4];
int AGO_g_SuperObjectForAuras;
float g_AGO_AnimTimeScale;
unsigned int AGO_g_PreviousCurrentFrame;
float g_AGO_AnimTimeLag;
struct MTH3D_tdstVector_ AGO_g_stMainCharacterPreviousPosition;
unsigned int LUM_g_NumberOfLums;
struct MTH3D_tdstVector_ AGO_g_stMainCharacterCurrentPosition;
unsigned int AGO_g_CurrentFrame;
float AGO_gExtraFloatParameter;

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

__inline void AGO_vCrossProductVector4D(struct MTH4D_tdstVector_* p_stDst, struct MTH4D_tdstVector_* p_stA, struct MTH4D_tdstVector_* p_stB)
{
    if (p_stDst == p_stA || p_stDst == p_stB)
    {
        struct MTH4D_tdstVector_ stTmp;
        stTmp.xX = (p_stA->xY) * (p_stB->xZ) - (p_stA->xZ) * (p_stB->xY);
        stTmp.xY = (p_stA->xZ) * (p_stB->xX) - (p_stA->xX) * (p_stB->xZ);
        stTmp.xZ = (p_stA->xX) * (p_stB->xY) - (p_stA->xY) * (p_stB->xX);
        stTmp.xW = 1.0f;
        *p_stDst = stTmp;
    }
    else
    {
        p_stDst->xX = (p_stA->xY) * (p_stB->xZ) - (p_stA->xZ) * (p_stB->xY);
        p_stDst->xY = (p_stA->xZ) * (p_stB->xX) - (p_stA->xX) * (p_stB->xZ);
        p_stDst->xZ = (p_stA->xX) * (p_stB->xY) - (p_stA->xY) * (p_stB->xX);
        p_stDst->xW = 1.0f;
    }
}

__inline float AGO_xDotProductVector4D(struct MTH4D_tdstVector_* p_stA, struct MTH4D_tdstVector_* p_stB)
{
    return MTH3D_M_xDotProductVector(p_stA, p_stB);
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

MTH_tdxReal AGO_fGetTimeInSeconds(void)
{
    static MTH_tdxReal fMirrorTime;
    static int bDrawnMirrored;

    if (SCT_g_DrawingMirrored == 1)
    {
        bDrawnMirrored = 1;
        AGO_g_PreviousCurrentFrame = AGO_g_CurrentFrame;
        AGO_g_CurrentFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        fMirrorTime = MTH_M_xLongToReal(AGO_g_CurrentFrame);
        return fMirrorTime * MTH_M_xConstFloatToReal(0.001f);
    }
    if (bDrawnMirrored == 1)
    {
        bDrawnMirrored = 0;
        return fMirrorTime * MTH_M_xConstFloatToReal(0.001f);
    }
    AGO_g_PreviousCurrentFrame = AGO_g_CurrentFrame;
    AGO_g_CurrentFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    return MTH_M_xLongToReal(AGO_g_CurrentFrame) * MTH_M_xConstFloatToReal(0.001f);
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

struct AGO_Part_ *AGO_vCreatePart(unsigned long parm_ulType, struct MTH3D_tdstVector_ *pPosition,
                          struct MTH3D_tdstVector_ *pDirection, MTH_tdxReal TimeLimit,
                          MTH_tdxReal fScaleX, MTH_tdxReal fScaleY,
                          void *pVisualMaterial)
{
    struct AGO_Part_     *p;

    if ((parm_ulType & AGO_ZELDA) && (g_ulNumberOfAgos != AGO_MAX_NUMBER_OF_AGOS))
    {
        if (g_NumberOfZeldaAgos == MAX_NUMBER_OF_ZELDA_AGOS)
            return NULL;
        g_NumberOfZeldaAgos++;
    }

    if (g_ulNumberOfAgos == AGO_MAX_NUMBER_OF_AGOS)
    {
        long i = AGO_ulGetElderOne();
        if (i == -1)
            return NULL;
        p = &g_AGO[i];
    }
    else
    {

        p = &g_AGO[g_ulNumberOfAgos++];
    }

    p->ulType          = parm_ulType;
    AGO_PC_M_vCopyVector(p->a3_fPosition, pPosition);
    AGO_PC_M_vCopyVector(p->a3_fInitialPosition, pPosition);
    if (pDirection != NULL)
        AGO_PC_M_vCopyVector(p->a3_fDirection, pDirection);
    g_ffFrameTime  = AGO_fGetTimeInSeconds();
    p->fCreationTime   = g_ffFrameTime;
    p->Channel         = 0;
    p->fScale[0]       = fScaleX;
    p->fScale[1]       = fScaleY;
    p->CreationFrame   = AGO_g_CurrentFrame;
    p->LimitParam.fTimeLimit      = TimeLimit;
    p->VisualMaterial  = pVisualMaterial;
    p->AnimTime        = (unsigned long)((float)(long)gs_fCoefOfMultiplicationForAnimatedTexture + g_AGO_AnimTimeLag);
    p->fAnimTimeScale  = g_AGO_AnimTimeScale;
    p->Transparency    = MTH_M_xLongToReal(255);
    if ((parm_ulType == AGO_RAYMAN_PLOUF) && (pDirection != NULL))
        p->Transparency = pDirection->xX;
    if ((parm_ulType & AGO_SHADEMASK) == AGO_APPEAR)
        p->Transparency = MTH_M_xLongToReal(5);

	if ((parm_ulType & AGO_TYPEMASK) == AGO_ROTATING_SLOW)
	{

		p->a3_fInitialPosition[0] = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-3.5f), MTH_M_xConstFloatToReal(3.5f));
		p->a3_fInitialPosition[1] = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-3.5f), MTH_M_xConstFloatToReal(3.5f));
		p->a3_fInitialPosition[2] = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-3.5f), MTH_M_xConstFloatToReal(3.5f));
	}

	if (((parm_ulType & AGO_TYPEMASK) == AGO_MOVINGSINXY) || ((parm_ulType & AGO_TYPEMASK) == AGO_MOVINGSINXYUP))
	{
		if (parm_ulType & AGO_ZELDA)
		{

			p->a3_fInitialPosition[0] = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-1.5f), MTH_M_xConstFloatToReal(1.5f));

			p->a3_fInitialPosition[2] = FLOAT_RANGED_RANDOM(MTH_C_ONE, MTH_C_4);
		}
		else
		{

			p->a3_fInitialPosition[0] = FLOAT_RANGED_RANDOM(-MTH_C_Inv2, MTH_C_Inv2);

			p->a3_fInitialPosition[2] = FLOAT_RANGED_RANDOM(MTH_C_ONE, MTH_C_2);
		}
	}

	if ((parm_ulType & AGO_TYPEMASK) == AGO_SPIRALE)
	{

		p->a3_fInitialPosition[0] = FLOAT_RANGED_RANDOM(MTH_C_ZERO, MTH_M_xConstFloatToReal(0.005f));
		p->a3_fInitialPosition[1] = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.05f), MTH_M_xConstFloatToReal(0.05f));

		p->a3_fInitialPosition[2] = FLOAT_RANGED_RANDOM(MTH_C_5, MTH_M_xLongToReal(6));
		p->Transparency = MTH_M_xLongToReal(200);
	}

	if ((parm_ulType & AGO_TYPEMASK) == AGO_GOTO)
	{

		int j;

		p->LimitParam.fTimeLimit = MTH_C_ZERO;
		for (j = 0 ; j < 3 ; j++)
			p->a3_fInitialPosition[j] = (p->a3_fDirection[j] - p->a3_fPosition[j]) / AGO_GOTO_STEP;
	}

	if ((parm_ulType & AGO_TYPEMASK) == AGO_2DSPIRALE)
	{
		struct MTH3D_tdstVector_ V1,V2;
		MTH_tdxReal Sin1,Cos1,Angle;

		AGO_PC_M_vCopyVector(p->a3_fInitialPosition, pPosition);
		AGO_Define_OrthogonalVectors(pDirection, &V1, &V2);

		Angle = FLOAT_RANGED_RANDOM(MTH_C_ZERO, MTH_M_xConstFloatToReal(7.0f));
		p->fAnimTimeScale = Angle;

		*(MTH_tdxReal *)&p->AnimTime = FLOAT_RANGED_RANDOM(MTH_C_Inv2, MTH_C_ONE);

		Sin1 = MTH_M_xSin(Angle) * TimeLimit;
		Cos1 = MTH_M_xCos(Angle) * TimeLimit;
		p->a3_fPosition[0] = pPosition->xX + V1.xX * Sin1 + V2.xX * Cos1;
		p->a3_fPosition[1] = pPosition->xY + V1.xY * Sin1 + V2.xY * Cos1;
		p->a3_fPosition[2] = pPosition->xZ + V1.xZ * Sin1 + V2.xZ * Cos1;
	}

	if ((parm_ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_ORTHOPLAN)
		AGO_Define_OrthogonalVectors((struct MTH3D_tdstVector_ *)p->a3_fDirection, (struct MTH3D_tdstVector_ *)p->a3_fInitialPosition, (struct MTH3D_tdstVector_ *)p->a3_fAdditionnalVector);
	else if ((parm_ulType & AGO_GEOMETRY_TYPE_MASK) == 0x90000000)
	{
		struct MTH4D_tdstVector_ V1,V2;
		MTH_tdxReal Sin1,Cos1,Sin2,Cos2,Angle;

		AGO_Define_OrthogonalVectors((struct MTH3D_tdstVector_ *)p->a3_fDirection, (struct MTH3D_tdstVector_ *)&V1, (struct MTH3D_tdstVector_ *)&V2);
		Cos1 = MTH_M_xCos(TimeLimit);
		Sin1 = MTH_M_xSin(TimeLimit);
		Angle = TimeLimit + MTH_M_xConstFloatToReal(1.5707963f);
		Cos2 = MTH_M_xCos(Angle);
		Sin2 = MTH_M_xSin(Angle);
		p->a3_fInitialPosition[0] = Cos1 * V1.xX + Sin1 * V2.xX;
		p->a3_fInitialPosition[1] = Cos1 * V1.xY + Sin1 * V2.xY;
		p->a3_fInitialPosition[2] = Cos1 * V1.xZ + Sin1 * V2.xZ;
		p->a3_fAdditionnalVector[0] = Cos2 * V1.xX + Sin2 * V2.xX;
		p->a3_fAdditionnalVector[1] = Cos2 * V1.xY + Sin2 * V2.xY;
		p->a3_fAdditionnalVector[2] = Cos2 * V1.xZ + Sin2 * V2.xZ;
		p->ulType &= ~AGO_GEOMETRY_TYPE_MASK;
		p->ulType |= AGO_ORTHOPLAN;
	}

	return p;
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

static __inline void AGO_vVectorMulAddInternal(MTH_tdxReal *pfdest, MTH_tdxReal *pfsrc, MTH_tdxReal mul)
{
	pfdest[0] += pfsrc[0] * mul;
	pfdest[1] += pfsrc[1] * mul;
	pfdest[2] += pfsrc[2] * mul;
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
    GLI_vEnd2DSpritesWithUVs();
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

void AGO_vProcessAllParts(struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    struct AGO_Part_ *p;
    unsigned long i;
    unsigned long MustDestroy;
    unsigned long Type;
    MTH_tdxReal AlphaTemp;
    long Start;
    long CurrentTexture;
    long NextTexture;
    static int LastFrozen = 0;

    if (!AGO_g_MainCharacterPreviousPositionIsValid)
    {
        AGO_g_MainCharacterPreviousPositionIsValid = 1;
        AGO_GetMainCharacterPosition(&AGO_g_stMainCharacterFinalPosition);
    }
    else
    {
        AGO_g_stMainCharacterPreviousPosition = AGO_g_stMainCharacterFinalPosition;
        AGO_GetMainCharacterPosition(&AGO_g_stMainCharacterFinalPosition);
    }
    AGO_g_stMainCharacterCurrentPosition = AGO_g_stMainCharacterFinalPosition;

    GLI_vPrepareDisplayingAGOs(_p_stViewport);
    if (SCT_g_DrawingMirrored == 0 && !fn_bIsEngineInPause() && !EngineIsFrozen())
        GLI_vRemoveLights();

    g_ffFrameTime = AGO_fGetTimeInSeconds();
    if (g_ffLastFrameTime != MTH_C_ZERO)
    {
        if (fn_bIsEngineInPause() || EngineIsFrozen())
        {
            g_fTimeDifference = MTH_C_ZERO;
            g_ffFrameTime = g_ffLastFrameTime;
        }
        else
        {
            g_fTimeDifference = g_ffFrameTime - g_ffLastFrameTime;
            g_ffLastFrameTime = g_ffFrameTime;
        }
    }
    else
    {
        g_fTimeDifference = MTH_C_ZERO;
        g_ffLastFrameTime = g_ffFrameTime;
    }
    if (g_fTimeDifference > 0.083333336f)
        g_fTimeDifference = 0.016666668f;
    if (g_fTimeDifference < MTH_C_ZERO)
        g_fTimeDifference = MTH_C_ZERO;

    if ((g_bInGameMenu) && (!LastFrozen) && (g_bUsingMapMondeAGOs == 0))
    {
        LastFrozen = 1;
        g_ulNumberOfAgos = 0;
        g_NumberOfZeldaAgos = 0;
    }
    else if ((!g_bInGameMenu) && (LastFrozen) && (g_bUsingMapMondeAGOs == 0))
    {
        LastFrozen = 0;
        g_ulNumberOfAgos = 0;
        g_NumberOfZeldaAgos = 0;
    }

    if (g_bForceWhiteFog)
    {
        g_bForceWhiteFog++;
        if (g_bForceWhiteFog == 10)
        {
            g_bForceWhiteFog = 0;
        }
    }

    FUN_004a7f00();
    GLI_g_AnimatedTextureToUse = 0;
    FUN_004a7f50(_p_stViewport);
    AGO2_vProcessAllParts();
    GLI_g_AnimatedTextureToUse = 0;
    AGO2_vDisplayAllParts(_p_stViewport);
    AGO3_vBurryDiedParts();
    AGO3_vProcessAll();
    GLI_g_AnimatedTextureToUse = 0;
    AGO3_vDisplayAll(_p_stViewport);
    FUN_00401100();
    FUN_00401100(_p_stViewport);
    GLI_v_DisplayTobies(_p_stViewport);
    FUN_00401100(_p_stViewport);
    FUN_004a7c30(_p_stViewport);

    if (g_ulNumberOfAgos == 0)
    {
        AGO_vDisplayTriangles(_p_stViewport);
        return;
    }

    AGO_g_OddFrame = (AGO_g_OddFrame == 0) ? 1 : 0;
    AlphaTemp = GLI_vGetGlobalAlpha();

    i = 0;
    g_bTakeCareOfAnimationCoordination = 1;
    while (i < g_ulNumberOfAgos)
    {
        p = &g_AGO[i];
        Type = p->ulType;
        MustDestroy = 0;

        if (Type & AGO_TIMELIMITED)
        {
            if (g_ffFrameTime - p->fCreationTime > p->LimitParam.fTimeLimit)
                MustDestroy = 1;
        }
        else if (Type & 0x200000)
        {
            p->LimitParam.fTimeLimit -= MTH_C_ONE;
            if (p->LimitParam.fTimeLimit < 0.0)
                MustDestroy = 1;
        }
        if (Type & AGO_ZLIMITED)
        {
            if (p->a3_fPosition[2] > p->LimitParam.f_ZLimit)
                MustDestroy = 1;
        }
        else if (Type & 0x100000)
        {
            if (p->a3_fPosition[2] < p->LimitParam.f_ZLimit)
                MustDestroy = 1;
        }

        if (p->Transparency <= MTH_C_ZERO)
        {
            MustDestroy = 1;
        }

        g_bHasTextureAnimationFinished = 0;
        if (!(p->ulType & AGO_LOOPANIM))
            g_bOneShotAnim = 1;
        if ((p->ulType & AGO_TYPEMASK) == AGO_2DSPIRALE)
            g_AGO_AnimTimeScale = MTH_C_ONE;
        else
            g_AGO_AnimTimeScale = p->fAnimTimeScale;
        g_bTakeCareOfAnimationCoordination = (p->ulType & 0x400000) ? 0 : 1;
        g_BaseTimeForParticleAnimation = (float)p->AnimTime;
        p->pTempTexture = GLI_xRefreshAnimatedTextureIfNeeded(g_AGO[i].VisualMaterial);
        g_bOneShotAnim = 0;
        p->Displayed = 0;
        if (g_bHasTextureAnimationFinished)
            MustDestroy = 1;

        if ((MustDestroy) || (p->ulType & AGO_MUSTDIE))
        {
            if (p->ulType & AGO_ENDASPLOUF)
            if (p->ulType & AGO_ZELDA)
            {
                if (FLOAT_RANGED_RANDOM(MTH_M_xLongToReal(-6), MTH_C_ONE) > MTH_C_ZERO)
                {
                    AGO_vAddParticle(68,
                            (struct MTH3D_tdstVector_ *)p->a3_fPosition,
                            (struct MTH3D_tdstVector_ *)p->a3_fDirection,
                            p->VisualMaterial,
                            MTH_C_ONE);
                }
            }
            p->ulType |= AGO_MUSTDIE;
            i++;
        }
        else
        {
            i++;
        }
    }
    AGO_vDestroyAllParts();

    AGO_g_b_DisplayingAGOs = 1;
    AGO_g_pCurrentMaterial = NULL;
    if (g_ulNumberOfAgos != 0)
    {
        Start = 0;
        do
        {
            CurrentTexture = g_AGO[Start].pTempTexture;
            NextTexture = -1;
            GLI_vEndWorldSprites();
            GLI_g_AnimatedTextureToUse = CurrentTexture;
            for (i = Start; i < g_ulNumberOfAgos; i++)
            {
                if (g_AGO[i].pTempTexture == CurrentTexture)
                {
                    AGO_vProcessPart(i, _p_stViewport);
                    g_AGO[i].Displayed = 1;
                }
                else if ((NextTexture == -1) && !g_AGO[i].Displayed)
                {
                    NextTexture = g_AGO[i].pTempTexture;
                    Start = i;
                }
            }
        }
        while (NextTexture != -1);
    }

    GLI_vEndWorldSprites();
    g_bTakeCareOfAnimationCoordination = 0;
    AGO_g_pCurrentMaterial = NULL;
    AGO_vDisplayTriangles(_p_stViewport);
    AGO_g_b_DisplayingAGOs = 0;
    AGO_g_pCurrentMaterial = NULL;
    GLI_vSetGlobalAlpha(AlphaTemp);
    g_AGO_MustReinitStaticVars = 0;
}

void AGO_vReDisplayAllParts(struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    unsigned long i;
    MTH_tdxReal AlphaTemp;
    long Start;
    long CurrentTexture;
    long NextTexture;

    GLI_vPrepareDisplayingAGOs(_p_stViewport);
    if (SCT_g_DrawingMirrored == 0 && !fn_bIsEngineInPause() && !EngineIsFrozen())
        GLI_vRemoveLights();
    GLI_g_AnimatedTextureToUse = 0;
    FUN_004a7f50(_p_stViewport);
    GLI_g_AnimatedTextureToUse = 0;
    AGO2_vDisplayAllParts(_p_stViewport);
    AGO3_vDisplayAll(_p_stViewport);
    FUN_00401100(_p_stViewport);
    GLI_v_DisplayTobies(_p_stViewport);
    FUN_00401100(_p_stViewport);
    FUN_004a7c30(_p_stViewport);

    if (g_ulNumberOfAgos == 0)
    {
        AGO_vDisplayTriangles(_p_stViewport);
        return;
    }

    AlphaTemp = GLI_vGetGlobalAlpha();
    g_bTakeCareOfAnimationCoordination = 1;
    AGO_g_b_DisplayingAGOs = 1;
    AGO_g_pCurrentMaterial = NULL;
    if (g_ulNumberOfAgos != 0)
    {
        for (i = 0; i < g_ulNumberOfAgos; i++)
            g_AGO[i].Displayed = 0;
        Start = 0;
        do
        {
            CurrentTexture = g_AGO[Start].pTempTexture;
            NextTexture = -1;
            GLI_vEndWorldSprites();
            GLI_g_AnimatedTextureToUse = CurrentTexture;
            for (i = Start; i < g_ulNumberOfAgos; i++)
            {
                if (g_AGO[i].pTempTexture == CurrentTexture)
                {
                    AGO_vDisplayPart(i, _p_stViewport);
                    g_AGO[i].Displayed = 1;
                }
                else if ((NextTexture == -1) && !g_AGO[i].Displayed)
                {
                    NextTexture = g_AGO[i].pTempTexture;
                    Start = i;
                }
            }
        }
        while (NextTexture != -1);
    }

    GLI_vEndWorldSprites();
    g_bTakeCareOfAnimationCoordination = 0;
    AGO_g_pCurrentMaterial = NULL;
    AGO_vDisplayTriangles(_p_stViewport);
    AGO_g_b_DisplayingAGOs = 0;
    AGO_g_pCurrentMaterial = NULL;
    GLI_vSetGlobalAlpha(AlphaTemp);
    g_AGO_MustReinitStaticVars = 0;
}

void AGO_vDisplayPart(unsigned int ulPartNumber, struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    struct AGO_Part_ *p;
    float AddX = 0.0f;
    float AddY = 0.0f;
    float AddZ = 0.0f;

    p = &g_AGO[ulPartNumber];
    switch (p->ulType & AGO_TYPEMASK)
    {
    case AGO_MOVINGSINXY:
    case AGO_MOVINGSINXYUP:
        {
            float timet = (g_ffFrameTime - p->fCreationTime) * p->a3_fInitialPosition[2];
            AddX = MTH_M_xSin(timet) * p->a3_fInitialPosition[0];
            AddY = MTH_M_xCos(timet) * p->a3_fInitialPosition[0];
            p->a3_fPosition[0] += AddX;
            p->a3_fPosition[1] += AddY;
            p->a3_fPosition[2] += AddY + AddX;
        }
        break;
    case AGO_SPIRALE:
        {
            float *pp2 = p->a3_fPosition;
            float *pp = p->a3_fInitialPosition;
            float timet = (g_ffFrameTime - p->fCreationTime) * p->a3_fInitialPosition[2] + p->a3_fDirection[2];
            AddY = MTH_M_xCos(timet) * pp[0];
            AddX = MTH_M_xSin(timet) * pp[0] + MTH_M_xCos(timet) * pp[1];
            AddZ = MTH_M_xSin(timet) * pp[1];
            pp2[0] += AddX;
            pp2[1] += AddY;
            pp2[2] += AddZ;
        }
        break;
    case 33:
        p->Transparency = p->a3_fDirection[0] * 255.0f;
        break;
    }

    g_bOneShotAnim = (p->ulType & AGO_LOOPANIM) ? 0 : 1;
    if ((p->ulType & AGO_TYPEMASK) == AGO_2DSPIRALE)
        g_AGO_AnimTimeScale = 1.0f;
    else
        g_AGO_AnimTimeScale = p->fAnimTimeScale;

    if (p->Transparency >= 255.0f)
        GLI_vSetGlobalAlpha(255.0f);
    else
        GLI_vSetGlobalAlpha(p->Transparency);

    if (p->VisualMaterial == 0)
        return;

    if (!(p->ulType & AGO_MUSTDIE))
    {
        if ((p->ulType & AGO_TYPEMASK) == AGO_FRAME)
        {
            GLI_vDisplayFrame((struct MTH3D_tdstVector_ *)p->a3_fPosition, (struct MTH3D_tdstVector_ *)p->a3_fDirection, p->Transparency, _p_stViewport);
            if (SCT_g_DrawingMirrored == 0)
                p->ulType |= AGO_MUSTDIE;
        }
        else if ((p->ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_ORIENTEDXYPLAN)
        {
            struct MTH3D_tdstVector_ stV1, stV2;
            float fNorm;

            stV2.xX = -p->a3_fDirection[0];
            stV2.xY = -p->a3_fDirection[1];
            stV2.xZ = 0.0f;
            fNorm = MTH_M_xSqrt(stV2.xX * stV2.xX + stV2.xY * stV2.xY);
            if (fNorm >= 0.01f)
            {
                fNorm = MTH_M_xInv(fNorm);
                stV1.xX = -(p->a3_fDirection[1] * fNorm);
                stV1.xY = p->a3_fDirection[0] * fNorm;
                stV1.xZ = 0.0f;
                stV2.xX *= fNorm;
                stV2.xY *= fNorm;
                if (GLI_vDrawWorldOrthoPlanarSprite((struct MTH3D_tdstVector_ *)p->a3_fPosition, (struct GLI_tdstMaterial_ *)p->VisualMaterial, p->fScale[0], p->fScale[1], _p_stViewport, p->AnimTime, &stV1, &stV2, 0))
                    p->ulType |= AGO_MUSTDIE;
            }
            else
                p->ulType |= AGO_MUSTDIE;
        }
        else if ((p->ulType & AGO_GEOMETRY_TYPE_MASK) == 0x70000000)
        {
            GLI_vDrawWorldSemiLookatSprite((struct MTH3D_tdstVector_ *)p->a3_fPosition, (struct MTH3D_tdstVector_ *)p->a3_fDirection, (struct GLI_tdstMaterial_ *)p->VisualMaterial, p->fScale[0], _p_stViewport, (float)p->AnimTime, 1, 0.0f, 0.0f);
        }
        else if ((p->ulType & AGO_GEOMETRY_TYPE_MASK) == 0x80000000)
        {
            if (GLI_vDrawWorldSpriteWithUVAnimation((struct GLI_tdstMaterial_ *)p->VisualMaterial, (struct MTH3D_tdstVector_ *)p->a3_fPosition, p->fScale[0], p->fScale[1], (float)p->AnimTime))
                p->ulType |= AGO_MUSTDIE;
        }
        else if ((p->ulType & AGO_TYPEMASK) == 0x20)
        {
            struct MTH3D_tdstVector_ OldRegularPos, NewPos, vDir, vDir2, VX, VY;
            float Scale, Alpha, dPos, Time;
            int i;

            MTH3D_M_vSubVector(&vDir, (struct MTH3D_tdstVector_ *)p->a3_fDirection, (struct MTH3D_tdstVector_ *)p->a3_fPosition);
            MTH3D_M_vNormalizeVector(&vDir2, &vDir);
            AGO_Define_OrthogonalVectors(&vDir2, &VX, &VY);
            MTH3D_M_vMulScalarVector(&vDir, 0.1f, &vDir);
            MTH3D_M_vCopyVector(&OldRegularPos, (struct MTH3D_tdstVector_ *)p->a3_fPosition);
            Time = g_ffFrameTime * 50.0f;
            dPos = (float)(unsigned long)Time;
            dPos = Time - dPos;
            OldRegularPos.xX += vDir.xX * dPos;
            OldRegularPos.xY += vDir.xY * dPos;
            OldRegularPos.xZ += vDir.xZ * dPos;
            rand();
            for (i = 0; i < 10; i++)
            {
                MTH3D_M_vCopyVector(&NewPos, &OldRegularPos);
                MTH3D_M_vAddVector(&NewPos, &NewPos, &vDir);
                MTH3D_M_vCopyVector(&OldRegularPos, &NewPos);
                if (i < 5)
                {
                    Alpha = 30.0f * (float)i;
                    Scale = p->fScale[0] * (1.0f + (float)i * 0.2f);
                }
                else
                {
                    Alpha = 150.0f - 30.0f * (float)(i - 5);
                    Scale = p->fScale[0] * 2.0f - (float)(i - 5) * p->fScale[0] * 0.2f;
                }
                GLI_vSetGlobalAlpha(Alpha);
                GLI_vDrawWorldOrthoPlanarSprite(&NewPos, (struct GLI_tdstMaterial_ *)p->VisualMaterial, Scale, Scale, _p_stViewport, p->AnimTime, &VX, &VY, 0);
            }
        }
        else if ((p->ulType & AGO_TYPEMASK) == 0x19)
        {
            struct MTH3D_tdstVector_ OldModifiedPos, OldRegularPos, NewPos, vDir, vDir2, VX, VY;
            float scale, dx, dy, A2, Alpha;
            int i;

            MTH3D_M_vSubVector(&vDir, (struct MTH3D_tdstVector_ *)p->a3_fDirection, (struct MTH3D_tdstVector_ *)p->a3_fPosition);
            MTH3D_M_vNormalizeVector(&vDir2, &vDir);
            AGO_Define_OrthogonalVectors(&vDir2, &VX, &VY);
            MTH3D_M_vCopyVector(&OldModifiedPos, (struct MTH3D_tdstVector_ *)p->a3_fPosition);
            MTH3D_M_vMulScalarVector(&vDir, 0.2f, &vDir);
            scale = MTH3D_M_xNormVector(&vDir) * 0.2f;
            MTH3D_M_vCopyVector(&OldRegularPos, (struct MTH3D_tdstVector_ *)p->a3_fPosition);
            Alpha = FLOAT_RANGED_RANDOM(20.0f, 200.0f);
            for (i = 0; i < 5; i++)
            {
                MTH3D_M_vCopyVector(&NewPos, &OldRegularPos);
                MTH3D_M_vAddVector(&NewPos, &NewPos, &vDir);
                MTH3D_M_vCopyVector(&OldRegularPos, &NewPos);
                if (i == 4)
                {
                    dx = 0.0f;
                    dy = 0.0f;
                    A2 = 0.0f;
                }
                else
                {
                    dx = FLOAT_RANGED_RANDOM(-scale, scale);
                    dy = FLOAT_RANGED_RANDOM(-scale, scale);
                    A2 = Alpha;
                }
                NewPos.xX += VX.xX * dx + VY.xX * dy;
                NewPos.xY += VX.xY * dx + VY.xY * dy;
                NewPos.xZ += VX.xZ * dx + VY.xZ * dy;
                GLI_vDrawWorldSemiLookatSprite(&OldModifiedPos, &NewPos, (struct GLI_tdstMaterial_ *)p->VisualMaterial, p->fScale[0], _p_stViewport, (float)p->AnimTime, 0, (i == 0) ? 0.0f : Alpha, A2);
                MTH3D_M_vCopyVector(&OldModifiedPos, &NewPos);
            }
        }
        else if ((p->ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_REMANANCE || (p->ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_REMANANCE2 || (p->ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_REMANANCE3)
        {
            struct MTH3D_tdstVector_ stV1, stV2, stV3;
            float Val1, Val2;
            struct MTH3D_tdstVector_ TempPos;

            stV1.xX = p->a3_fPosition[0] - p->a3_fInitialPosition[0];
            stV1.xY = p->a3_fPosition[1] - p->a3_fInitialPosition[1];
            stV1.xZ = p->a3_fPosition[2] - p->a3_fInitialPosition[2];
            if ((p->ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_REMANANCE3)
                stV1.xZ = 0.0f;
            TempPos.xX = p->a3_fInitialPosition[0] + stV1.xX * 0.5f;
            TempPos.xY = p->a3_fInitialPosition[1] + stV1.xY * 0.5f;
            TempPos.xZ = p->a3_fInitialPosition[2] + stV1.xZ * 0.5f;
            stV2.xX = -stV1.xY;
            stV2.xY = stV1.xZ;
            stV2.xZ = 0.0f;
            if ((p->ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_REMANANCE3)
                stV2.xY = stV1.xX;
            Val1 = stV1.xX * stV1.xX + stV1.xY * stV1.xY;
            if (Val1 >= 0.05f)
            {
                Val2 = Val1 + stV1.xZ * stV1.xZ;
                Val1 = MTH_M_xSqrt(Val1);
                Val2 = MTH_M_xSqrt(Val2);
                p->fScale[0] = Val2 * 0.5f;
                Val1 = 1.0f / Val1;
                Val2 = 1.0f / Val2;
                stV2.xX *= Val1;
                stV2.xY *= Val1;
                stV1.xX *= Val2;
                stV1.xY *= Val2;
                stV1.xZ *= Val2;
                if ((p->ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_REMANANCE3)
                {
                    if (!g_bInGameMenu)
                        GLI_vDrawWorldOrthoPlanarSprite(&TempPos, (struct GLI_tdstMaterial_ *)p->VisualMaterial, 0.4f, p->fScale[0], _p_stViewport, p->AnimTime, &stV2, &stV1, 0);
                }
                else if ((p->ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_REMANANCE2)
                {
                    GLI_vDrawWorldOrthoPlanarSprite(&TempPos, (struct GLI_tdstMaterial_ *)p->VisualMaterial, 0.3f, p->fScale[0], _p_stViewport, p->AnimTime, &stV2, &stV1, 0);
                    stV3.xX = stV1.xY * stV2.xZ - stV1.xZ * stV2.xY;
                    stV3.xY = stV1.xZ * stV2.xX - stV1.xX * stV2.xZ;
                    stV3.xZ = stV1.xX * stV2.xY - stV1.xY * stV2.xX;
                    GLI_vDrawWorldOrthoPlanarSprite(&TempPos, (struct GLI_tdstMaterial_ *)p->VisualMaterial, 0.3f, p->fScale[0], _p_stViewport, p->AnimTime, &stV3, &stV1, 0);
                }
                else if (AGO_g_OddFrame)
                {
                    GLI_vDrawWorldOrthoPlanarSprite(&TempPos, (struct GLI_tdstMaterial_ *)p->VisualMaterial, 0.1f, p->fScale[0], _p_stViewport, p->AnimTime, &stV2, &stV1, 0);
                }
                else
                {
                    stV3.xX = stV1.xY * stV2.xZ - stV1.xZ * stV2.xY;
                    stV3.xY = stV1.xZ * stV2.xX - stV1.xX * stV2.xZ;
                    stV3.xZ = stV1.xX * stV2.xY - stV1.xY * stV2.xX;
                    GLI_vDrawWorldOrthoPlanarSprite(&TempPos, (struct GLI_tdstMaterial_ *)p->VisualMaterial, 0.1f, p->fScale[0], _p_stViewport, p->AnimTime, &stV3, &stV1, 0);
                }
            }
        }
        else if ((p->ulType & AGO_TYPEMASK) == 0x14)
        {
            float FragTransparency, Z, Scale, xx2, zz2, dt, Angle;
            float x1[3], x2[3], x3[3], x4[3];
            struct MTH3D_tdstVector_ Position;
            int i;

            Position = AGO_g_stMainCharacterCurrentPosition;
            Position.xZ += p->a3_fPosition[2];
            xx2 = p->a3_fDirection[2] / 10.0f;
            zz2 = p->fScale[1];
            Angle = p->a3_fDirection[0];
            Z = Position.xZ;
            Z += (p->a3_fDirection[0] / 0.6283185f) * xx2;
            FragTransparency = p->Transparency;
            dt = FragTransparency / p->a3_fAdditionnalVector[1];
            Scale = p->fScale[0];
            x3[0] = Position.xX + MTH_M_xSin(Angle) * Scale;
            x3[1] = Position.xY + MTH_M_xCos(Angle) * Scale;
            x3[2] = Z;
            i = (int)p->a3_fAdditionnalVector[1];
            while (Angle - 0.6283185f >= p->a3_fAdditionnalVector[0] && i != 0)
            {
                x1[0] = x3[0];
                x1[1] = x3[1];
                x1[2] = x3[2];
                Angle -= 0.6283185f;
                Z -= xx2;
                x3[0] = Position.xX + MTH_M_xSin(Angle) * Scale;
                x3[1] = Position.xY + MTH_M_xCos(Angle) * Scale;
                x3[2] = Z;
                x2[0] = x1[0];
                x2[1] = x1[1];
                x2[2] = x1[2] - zz2;
                x4[0] = x3[0];
                x4[1] = x3[1];
                x4[2] = x3[2] - zz2;
                GLI_vSetGlobalAlpha(FragTransparency);
                FragTransparency -= dt;
                GLI_vDrawWorldQuadOpt(_p_stViewport, (struct MTH3D_tdstVector_ *)x3, (struct MTH3D_tdstVector_ *)x1, (struct MTH3D_tdstVector_ *)x2, (struct MTH3D_tdstVector_ *)x4, (struct GLI_tdstMaterial_ *)p->VisualMaterial);
                i--;
            }
            GLI_vSetGlobalAlpha(p->Transparency * (float)rand() / (float)RAND_MAX);
            p->a3_fDirection[0] += p->a3_fDirection[1] * g_fTimeDifference;
            p->fScale[0] += p->a2_fScaleSpeed[0] * g_fTimeDifference;
            p->a3_fDirection[1] += 3.0f * g_fTimeDifference;
        }
        else if ((p->ulType & AGO_TYPEMASK) == 0x16)
        {
            float FragTransparency, Z, Scale, xx2, zz2, dt, Angle;
            float x1[3], x2[3], x3[3], x4[3];
            int i;

            xx2 = p->a3_fDirection[2] / 12.0f;
            zz2 = p->fScale[1];
            Angle = p->a3_fDirection[0];
            Z = p->a3_fPosition[2] + (p->a3_fDirection[0] / 0.52359873f) * xx2;
            FragTransparency = p->Transparency;
            dt = FragTransparency / p->a3_fAdditionnalVector[1];
            Scale = p->fScale[0];
            x3[0] = p->a3_fPosition[0] + MTH_M_xSin(Angle) * Scale;
            x3[1] = p->a3_fPosition[1] + MTH_M_xCos(Angle) * Scale;
            x3[2] = Z;
            i = (int)p->a3_fAdditionnalVector[1];
            while (Angle - 0.52359873f >= p->a3_fAdditionnalVector[0] && i != 0)
            {
                x1[0] = x3[0];
                x1[1] = x3[1];
                x1[2] = x3[2];
                Angle -= 0.52359873f;
                Z -= xx2;
                x3[0] = p->a3_fPosition[0] + MTH_M_xSin(Angle) * Scale;
                x3[1] = p->a3_fPosition[1] + MTH_M_xCos(Angle) * Scale;
                x3[2] = Z;
                Scale += 0.2f;
                x2[0] = x1[0];
                x2[1] = x1[1];
                x2[2] = x1[2] - zz2;
                x4[0] = x3[0];
                x4[1] = x3[1];
                x4[2] = x3[2] - zz2;
                GLI_vSetGlobalAlpha(FragTransparency);
                FragTransparency -= dt;
                GLI_vDrawWorldQuadOpt(_p_stViewport, (struct MTH3D_tdstVector_ *)x3, (struct MTH3D_tdstVector_ *)x1, (struct MTH3D_tdstVector_ *)x2, (struct MTH3D_tdstVector_ *)x4, (struct GLI_tdstMaterial_ *)p->VisualMaterial);
                i--;
            }
            p->a3_fDirection[0] += 2.0f * (p->a3_fDirection[1] * g_fTimeDifference);
            p->fScale[0] += 3.0f * (p->a2_fScaleSpeed[0] * g_fTimeDifference);
            p->a3_fDirection[1] += 6.0f * g_fTimeDifference;
            for (i = 0; i < 3; i++)
                p->a3_fPosition[i] += p->fAnimTimeScale * g_a3f_WindDirection[i] * g_fTimeDifference;
        }
        else if ((p->ulType & AGO_TYPEMASK) == 0x17)
        {
            float v1[3];
            float v2[3];
            float x1[3];
            float x2[3];
            float x3[3];
            float x4[3];
            int i;

            v1[0] = p->a3_fDirection[0];
            v1[1] = p->a3_fDirection[1];
            v1[2] = p->a3_fDirection[2];
            v2[0] = -v1[1];
            v2[1] = v1[0];
            v2[2] = 0.0f;
            for (i = 0; i < 3; i++)
            {
                x1[i] = p->a3_fPosition[i];
                x2[i] = x1[i] + p->fScale[0] * v1[i];
                x3[i] = x2[i] + p->fScale[1] * v2[i];
                x4[i] = x1[i] + p->fScale[1] * v2[i];
            }
            GLI_vSetGlobalAlpha(p->Transparency);
            GLI_vDrawWorldQuadOpt(_p_stViewport, (struct MTH3D_tdstVector_ *)x1, (struct MTH3D_tdstVector_ *)x2, (struct MTH3D_tdstVector_ *)x3, (struct MTH3D_tdstVector_ *)x4, (struct GLI_tdstMaterial_ *)p->VisualMaterial);
            p->a3_fPosition[0] += p->a3_fAdditionnalVector[0] * p->a3_fDirection[0] * g_fTimeDifference;
            p->a3_fPosition[1] += p->a3_fDirection[1] * (p->a3_fAdditionnalVector[0] * g_fTimeDifference);
            if (p->a3_fAdditionnalVector[1] == 1.0f)
            {
                p->Transparency += 700.0f * g_fTimeDifference;
                if (p->Transparency >= p->a3_fAdditionnalVector[2])
                {
                    p->a3_fAdditionnalVector[1] = 0.0f;
                    p->Transparency = p->a3_fAdditionnalVector[2];
                }
            }
            else
            {
                p->Transparency -= 400.0f * g_fTimeDifference;
                if (p->Transparency <= 0.0f)
                {
                    p->ulType |= AGO_MUSTDIE;
                    p->Transparency = 0.0f;
                }
            }
        }
        else if ((p->ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_ORTHOPLAN)
        {
            if (GLI_vDrawWorldOrthoPlanarSprite((struct MTH3D_tdstVector_ *)p->a3_fPosition, (struct GLI_tdstMaterial_ *)p->VisualMaterial, p->fScale[0], p->fScale[1], _p_stViewport, p->AnimTime, (struct MTH3D_tdstVector_ *)p->a3_fInitialPosition, (struct MTH3D_tdstVector_ *)p->a3_fAdditionnalVector, 0))
                p->ulType |= AGO_MUSTDIE;
        }
        else if ((p->ulType & AGO_GEOMETRY_TYPE_MASK) == AGO_XYPLAN)
        {
            if (GLI_vDrawWorldPlanarSprite((struct MTH3D_tdstVector_ *)p->a3_fPosition, (struct GLI_tdstMaterial_ *)p->VisualMaterial, p->fScale[0], p->fScale[1], _p_stViewport, p->AnimTime))
                p->ulType |= AGO_MUSTDIE;
        }
        else
        {
            if (p->ulType & AGO_BASEDSCALE)
                p->a3_fPosition[2] += p->fScale[1];
            if (GLI_vDrawWorldSpriteOpt((struct MTH3D_tdstVector_ *)p->a3_fPosition, (struct GLI_tdstMaterial_ *)p->VisualMaterial, p->fScale[0], p->fScale[1], _p_stViewport, p->AnimTime))
                p->ulType |= AGO_MUSTDIE;
            if (p->ulType & AGO_BASEDSCALE)
                p->a3_fPosition[2] -= p->fScale[1];
        }
    }

    if ((p->ulType & AGO_TYPEMASK) == AGO_MOVINGSINXY || (p->ulType & AGO_TYPEMASK) == AGO_MOVINGSINXYUP)
    {
        p->a3_fPosition[0] -= AddX;
        p->a3_fPosition[1] -= AddY;
        p->a3_fPosition[2] -= AddY + AddX;
    }
    if ((p->ulType & AGO_TYPEMASK) == AGO_SPIRALE)
    {
        p->a3_fPosition[0] -= AddX;
        p->a3_fPosition[1] -= AddY;
        p->a3_fPosition[2] -= AddZ;
    }
}

void AGO_vProcessPart(unsigned int ulPartNumber, struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    struct AGO_Part_ *p;
    unsigned long ulTemp;
    MTH_tdxReal TempValue;

    p = &g_AGO[ulPartNumber];

    ulTemp = (p->ulType & AGO_TYPEMASK);

    switch(ulTemp)
    {

        case AGO_STILL:
            break;

        case AGO_FALLING_MEGAFAST:
            p->a3_fDirection[2] += -(MTH_M_xConstFloatToReal(39.24f) * g_fTimeDifference);
            AGO_vVectorMulAdd(p->a3_fPosition, p->a3_fDirection, g_fTimeDifference);
            break;

        case AGO_GEISER:
        case AGO_FALLING:
            p->a3_fDirection[2] += -(AGO_G * g_fTimeDifference);
            AGO_vVectorMulAdd(p->a3_fPosition, p->a3_fDirection, g_fTimeDifference);
            break;

        case AGO_FALLING_SLOW:
            p->a3_fDirection[2] += -(AGO_G_SLOW * g_fTimeDifference);
            AGO_vVectorMulAdd(p->a3_fPosition, p->a3_fDirection, g_fTimeDifference);
            break;

        case AGO_MOVING:
            AGO_vVectorMulAdd(p->a3_fPosition, p->a3_fDirection, g_fTimeDifference);
            break;

        case 24:
            AGO_vVectorMulAdd(p->a3_fPosition, p->a3_fDirection, g_fTimeDifference);
            p->a3_fDirection[2] *= (MTH_tdxReal)pow(p->a3_fAdditionnalVector[0], g_fTimeDifference);
            break;

        case AGO_FASEGOINGTO:
            {
                MTH_tdxReal Val1, Val2;
                int Finished = 0;
                int i;

                for (i = 0 ; i < 3 ; i++)
                {
                    Val1 = p->a3_fDirection[i] - p->a3_fPosition[i];
                    if (MTH_M_xAbs(Val1) <= MTH_M_xConstFloatToReal(0.1f))
                        Finished++;
                    else
                    {
                        p->a3_fInitialPosition[i] = p->a3_fPosition[i];
                        Val2 = MTH_M_xConstFloatToReal(6.5f) * Val1 * g_fTimeDifference;
                        if (MTH_M_xAbs(Val2) >= MTH_M_xAbs(Val1))
                        {
                            Finished++;
                            p->a3_fPosition[i] = p->a3_fDirection[i];
                        }
                        else
                            p->a3_fPosition[i] += Val2;
                    }
                }
                if (Finished)
                    p->ulType |= AGO_MUSTDIE;
            }
        break;

        case AGO_GOINGTO:
            {
                MTH_tdxReal Val1, Val2;
                int Finished = 0;
                int i;

                for (i = 0 ; i < 3 ; i++)
                {
                    Val1 = p->a3_fDirection[i] - p->a3_fPosition[i];
                    if (MTH_M_xAbs(Val1) <= MTH_M_xConstFloatToReal(0.1f))
                        Finished++;
                    else
                    {
                        p->a3_fInitialPosition[i] = p->a3_fPosition[i];
                        Val2 = MTH_M_xConstFloatToReal(1.5f) * Val1 * g_fTimeDifference;
                        if (MTH_M_xAbs(Val2) >= MTH_M_xAbs(Val1))
                        {
                            Finished++;
                            p->a3_fPosition[i] = p->a3_fDirection[i];
                        }
                        else
                            p->a3_fPosition[i] += Val2;
                    }
                }
                if (Finished)
                    p->ulType |= AGO_MUSTDIE;
            }
        break;

        case AGO_GOTO:
            {
                int i;

                for (i = 0 ; i < 3 ; i++)
                    p->a3_fPosition[i] = p->a3_fPosition[i] + p->a3_fInitialPosition[i];
                p->LimitParam.fTimeLimit += MTH_C_ONE;
                if (p->LimitParam.fTimeLimit >= MTH_M_xSub(AGO_GOTO_STEP, MTH_C_ONE))
                    p->ulType |= AGO_MUSTDIE;
            }
        break;

        case AGO_MOVING_AND_SLOWING:
            {

                MTH_tdxReal *pp = p->a3_fDirection;
                MTH_tdxReal *pp2 = p->a3_fPosition;

                TempValue = MTH_M_xConstFloatToReal(-1.6f) * g_fTimeDifference;
                pp[0] += TempValue;
                pp[1] += TempValue;
                pp[2] += TempValue;

                AGO_vVectorMulAdd(pp2, pp, g_fTimeDifference);
            }
            break;

        case AGO_MOVINGSINXYUP:
        case AGO_MOVINGSINXY:
            {
                MTH_tdxReal *pp = p->a3_fDirection;
                MTH_tdxReal *pp2 = p->a3_fPosition;

                AGO_vVectorMulAdd(pp2, pp, g_fTimeDifference);
            }
            break;

        case 19:
            {
                MTH_tdxReal Shade;

                p->a3_fPosition[0] += FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
                p->a3_fPosition[1] += FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
                p->a3_fPosition[2] += FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.2f), MTH_M_xConstFloatToReal(0.5f));
                TempValue = FLOAT_RANGED_RANDOM(MTH_M_xLongToReal(6), MTH_M_xLongToReal(10));
                Shade = FLOAT_RANGED_RANDOM(MTH_M_xLongToReal(100), MTH_M_xLongToReal(150));
                p->fScale[0] -= TempValue * g_fTimeDifference;
                p->fScale[1] -= TempValue * g_fTimeDifference;
                p->Transparency -= Shade * g_fTimeDifference;
                if ((p->fScale[0] <= MTH_C_ZERO) || (p->fScale[1] <= MTH_C_ZERO) || (p->Transparency <= MTH_C_ZERO))
                {
                    p->Transparency = MTH_C_ZERO;
                    p->fScale[0] = MTH_M_xConstFloatToReal(0.01f);
                    p->fScale[1] = MTH_M_xConstFloatToReal(0.01f);
                    p->ulType |= AGO_MUSTDIE;
                }
            }
            break;

        case AGO_SPIRALE:
            {
                if (p->a3_fInitialPosition[0] < MTH_M_xConstFloatToReal(0.25f))
                {
                    p->a3_fInitialPosition[0] = p->a3_fInitialPosition[0] * MTH_M_xConstFloatToReal(1.51f);
                    p->a3_fInitialPosition[1] = p->a3_fInitialPosition[1] * MTH_M_xConstFloatToReal(1.1f);
                }
                else
                if (p->a3_fInitialPosition[0] < MTH_M_xConstFloatToReal(0.5f))
                {
                    p->a3_fInitialPosition[0] = p->a3_fInitialPosition[0] * MTH_M_xConstFloatToReal(1.1f);

                    p->a3_fInitialPosition[1] = p->a3_fInitialPosition[1] * MTH_M_xConstFloatToReal(1.01f);
                }
                else
                {
                    p->a3_fInitialPosition[0] = p->a3_fInitialPosition[0] * MTH_M_xConstFloatToReal(0.9f);
                    p->a3_fInitialPosition[1] = p->a3_fInitialPosition[1] * MTH_M_xConstFloatToReal(0.98f);
                }
            }

            break;

        case AGO_2DSPIRALE:
        {
            struct MTH3D_tdstVector_ V1, V2;
            MTH_tdxReal Sin1, Cos1, Angle;

            p->fAnimTimeScale += g_fTimeDifference * MTH_M_xConstFloatToReal(6.5f) * (*((MTH_tdxReal *)(&p->AnimTime)));

            (*((MTH_tdxReal *)(&p->AnimTime))) += g_fTimeDifference * MTH_M_xConstFloatToReal(0.20f);
            p->LimitParam.fTimeLimit -= g_fTimeDifference;
            if (p->LimitParam.fTimeLimit <= MTH_M_xConstFloatToReal(0.01f))
            {
                p->ulType |= AGO_MUSTDIE;
            }

            Angle = p->fAnimTimeScale;
            Sin1 = MTH_M_xSin(Angle) * p->LimitParam.fTimeLimit;
            Cos1 = MTH_M_xCos(Angle) * p->LimitParam.fTimeLimit;

            AGO_Define_OrthogonalVectors((struct MTH3D_tdstVector_ *)p->a3_fDirection, &V1, &V2);
            p->a3_fPosition[0] = p->a3_fInitialPosition[0] + V1.xX * Sin1 + V2.xX * Cos1;
            p->a3_fPosition[1] = p->a3_fInitialPosition[1] + V1.xY * Sin1 + V2.xY * Cos1;
            p->a3_fPosition[2] = p->a3_fInitialPosition[2] + V1.xZ * Sin1 + V2.xZ * Cos1;
        }
        break;

        case AGO_ROTATING_SLOW:
        {
            MTH_tdxReal cosx, sinx, cosy,siny,cosz, sinz;
            MTH_tdxReal X,Y,Z;
            MTH_tdxReal pos0,pos1,pos2;

            X = MTH_M_xConstFloatToReal(0.707f);
            Y = MTH_M_xConstFloatToReal(0.50f);
            Z = MTH_M_xConstFloatToReal(0.50f);

            pos0 = p->a3_fInitialPosition[0] * g_ffFrameTime;
            pos1 = p->a3_fInitialPosition[1] * g_ffFrameTime;
            pos2 = p->a3_fInitialPosition[2] * g_ffFrameTime;

            cosx = MTH_M_xCos(pos0); sinx = MTH_M_xSin(pos0);
            cosy = MTH_M_xCos(pos1); siny = MTH_M_xSin(pos1);
            cosz = MTH_M_xCos(pos2); sinz = MTH_M_xSin(pos2);

            p->a3_fPosition[0] = p->a3_fDirection[0] +
                MTH_M_xMul(p->LimitParam.fTimeLimit,
                (
                (cosy * cosz) * X +
                (-(siny * cosx * cosz) - cosx * sinz) * Y +
                (-(siny * cosx * cosz) + sinx * sinz) * Z
                ));
            p->a3_fPosition[1] = p->a3_fDirection[1] +
                MTH_M_xMul(p->LimitParam.fTimeLimit,
                (cosy * sinz) * X +
                (cosx * cosz - sinx * (sinz * siny)) * Y +
                (-(cosx * (sinz * siny)) - sinx * cosz) * Z
                );
            p->a3_fPosition[2] = p->a3_fDirection[2] +
                MTH_M_xMul(p->LimitParam.fTimeLimit,
                (
                siny * X +
                (sinx * siny) * Y +
                (cosx * cosy) * Z
                ));

            p->LimitParam.fTimeLimit -= MTH_M_xMul(MTH_M_xConstFloatToReal(4.5f), g_fTimeDifference);
            if (p->LimitParam.fTimeLimit <= MTH_M_xConstFloatToReal(0.01f))
                p->ulType |= AGO_MUSTDIE;
        }
        break;

        default: break;

    }

    if ((p->ulType & AGO_ENDASPLOUF) && (g_AGO_PloufMaterial != 0) && (!(p->ulType & AGO_ZELDA)))
    {
        if (p->a3_fPosition[2] <= p->LimitParam.fTimeLimit)
        {

            p->a3_fPosition[2] = p->LimitParam.fTimeLimit;
            p->ulType = AGO_RAYMAN_SMALL_PLOUF;
            p->fScale[0] = MTH_M_xConstFloatToReal(0.1f);
            p->fScale[1] = MTH_M_xConstFloatToReal(0.1f);
            p->fCreationTime = g_ffFrameTime;
            p->Transparency = MTH_M_xLongToReal(250);
            p->VisualMaterial = g_AGO_PloufMaterial;
        }
    }

    TempValue = MTH_C_ZERO;

    switch (p->ulType & AGO_SCALEMASK)
    {
        case AGO_SCALING_MEGAFASTY:
            p->fScale[0] += MTH_M_xConstFloatToReal(5.3f) * g_fTimeDifference;
            p->fScale[1] += MTH_M_xConstFloatToReal(20.5f) * g_fTimeDifference;
            break;

        case AGO_SCALING_XTOY:
            p->fScale[0] += EXPLOSION_SPEED * MTH_M_xLongToReal(20) * g_fTimeDifference;
            p->fScale[1] -= EXPLOSION_SPEED * MTH_M_xConstFloatToReal(5.5f) * g_fTimeDifference;
            if (p->fScale[0] >= MTH_C_5)
            {
                p->ulType &= (~AGO_SCALEMASK);
                p->ulType |= AGO_SCALING_YTOX;
            }
            break;
        case AGO_SCALING_YTOX:
            p->fScale[0] -= MTH_M_xMul3(EXPLOSION_SPEED, MTH_M_xLongToReal(20), g_fTimeDifference);

            if (p->fScale[0] <= MTH_C_ONE)
            {
                p->fScale[0] = MTH_C_2;
                p->ulType &= (~AGO_SCALEMASK);
                p->ulType |= AGO_SCALING_YTOX2;
            }
            break;
        case AGO_SCALING_YTOX2:
            p->fScale[0] -= MTH_M_xMul3(EXPLOSION_SPEED, MTH_M_xConstFloatToReal(5.5f), g_fTimeDifference);
            p->fScale[1] += EXPLOSION_SPEED * MTH_M_xConstFloatToReal(20.5f) * g_fTimeDifference;
            if (p->fScale[1] >= MTH_M_xLongToReal(10))
            {
                p->ulType |= AGO_MUSTDIE;
            }
            break;
        case AGO_SCALING_MEGASLOW:
            TempValue = MTH_M_xConstFloatToReal(0.05f);
            break;
        case AGO_SCALING_SLOW:
            TempValue = MTH_M_xConstFloatToReal(1.3f);
            break;
        case AGO_SCALING_MID:
            TempValue = MTH_M_xConstFloatToReal(3.7f);
            break;
        case AGO_SCALING_FAST:
            TempValue = MTH_M_xConstFloatToReal(6.5f);
            break;
        case AGO_SCALING_FASTEST:
            TempValue = MTH_M_xConstFloatToReal(9.5f);
            break;
        case AGO_UNSCALING_FAST:
            TempValue = MTH_M_xConstFloatToReal(-0.5f);
            break;
        case AGO_UNSCALING_FASTEST:
            p->fScale[0] += p->a2_fScaleSpeed[0] * g_fTimeDifference;
            p->fScale[1] += p->a2_fScaleSpeed[1] * g_fTimeDifference;
            break;
        case AGO_UNSCALING_SLOW:
            TempValue = MTH_M_xConstFloatToReal(-0.2f);
            break;
        default:
            break;
    }

    if (TempValue != MTH_C_ZERO)
    {
        TempValue = MTH_M_xMul(TempValue, g_fTimeDifference);
        p->fScale[0] += TempValue;
        p->fScale[1] += TempValue;
    }

    if ( (p->ulType & AGO_SCALEMASK) == AGO_BIG_RANDOM_SCALE)
    {
        p->fScale[1]=p->fScale[0] = FLOAT_RANGED_RANDOM(MTH_C_ZERO, MTH_C_ONE);
    }
    else if ( (p->ulType & AGO_SCALEMASK) == AGO_SMALL_RANDOM_SCALE)
    {
        p->fScale[1]=p->fScale[0] = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.2f), MTH_M_xConstFloatToReal(0.6f));
    }

    if (p->fScale[0] <= MTH_C_ZERO)
    {
        p->fScale[0] = MTH_M_xConstFloatToReal(0.01f);
        p->ulType |= AGO_MUSTDIE;
    }
    if (p->fScale[1] <= MTH_C_ZERO)
    {
        p->fScale[1] = MTH_M_xConstFloatToReal(0.01f);
        p->ulType |= AGO_MUSTDIE;
    }

    switch (p->ulType & AGO_SHADEMASK)
    {
        case AGO_WAIT:
            if (g_ffFrameTime-p->fCreationTime>p->LimitParam.fTimeLimit)
            {
                p->ulType&=~AGO_SHADEMASK;
                p->ulType|=AGO_SHADE_FAST;

            }
            break;
        case AGO_APPEAR:
            p->Transparency += MTH_M_xLongToReal(350) * g_fTimeDifference;
            if (p->Transparency >= MTH_M_xLongToReal(255))
            {
                p->Transparency = MTH_M_xLongToReal(255);
                p->ulType &= ~AGO_SHADEMASK;
                p->ulType |= AGO_WAIT;
                p->fCreationTime = g_ffFrameTime;
            }
            break;
        case AGO_SHADE_SLOW:
            p->Transparency -= MTH_M_xMul(MTH_M_xLongToReal(100), g_fTimeDifference);
            break;
        case AGO_SHADE_MID:
            p->Transparency -= MTH_M_xMul(MTH_M_xLongToReal(160), g_fTimeDifference);
            break;
        case AGO_SHADE_FAST:
            p->Transparency -= MTH_M_xMul(MTH_M_xLongToReal(260), g_fTimeDifference);
            break;
        case AGO_SHADE_FASTEST:
            p->Transparency -= MTH_M_xMul(MTH_M_xLongToReal(350), g_fTimeDifference);
            break;
        case AGO_SHADE_MEGAFAST:
            p->Transparency -= MTH_M_xMul(MTH_M_xLongToReal(850), g_fTimeDifference);
            break;
        case AGO_SHADE_TWOFRAMES:
            p->Transparency -= MTH_M_xMul(MTH_M_xLongToReal(2500), g_fTimeDifference);
            break;
        case AGO_RANDOM_SHADE:
            p->Transparency = FLOAT_RANGED_RANDOM(MTH_M_xLongToReal(100), MTH_M_xLongToReal(255));
            break;
        case AGO_UNSHADE:
            p->Transparency += MTH_M_xLongToReal(100) * g_fTimeDifference;
            break;
        case 0xB000:
            p->Transparency = (MTH_C_ONE - (g_ffFrameTime - p->fCreationTime) / p->LimitParam.fTimeLimit) * MTH_M_xLongToReal(255);
            break;
        case 0xC000:
            p->Transparency -= p->fShadeSpeed * g_fTimeDifference;
            break;
        case 0xF000:
            if (p->CreationFrame != AGO_g_PreviousCurrentFrame)
            {
                p->ulType |= AGO_MUSTDIE;
                p->Transparency = MTH_C_ZERO;
            }
            break;
        default:
            break;
    }

    if ((p->Transparency < MTH_C_ZERO) && ((p->ulType & AGO_SHADEMASK) != AGO_APPEAR))
    {
        p->ulType |= AGO_MUSTDIE;
        p->Transparency = MTH_C_ZERO;
    }

    if (!(p->ulType & AGO_MUSTDIE))
        AGO_vDisplayPart(ulPartNumber, _p_stViewport);
}

void CreateType5AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter)
{
    float Pos[3];
    float Direction[3];

    p_stPosition->xZ += 0.6f;

    g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(0.7f, 2.0f);
    Pos[0] = p_stPosition->xX;
    Pos[1] = 0.5f + p_stPosition->xY;
    Pos[2] = 0.8f + p_stPosition->xZ;
    Direction[0] = 1.0f;
    Direction[1] = 0.56f;
    Direction[2] = -0.53f;
    AGO_vCreatePart(0x1103, Pos, Direction, parameter, 0.8f, 0.8f, hVisualMaterial);

    g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(0.7f, 2.0f);
    Pos[0] = p_stPosition->xX;
    Pos[1] = p_stPosition->xY - 0.5f;
    Pos[2] = 1.5f + p_stPosition->xZ;
    Direction[0] = -0.5f;
    Direction[1] = -0.98f;
    Direction[2] = 0.23f;
    AGO_vCreatePart(0x1103, Pos, Direction, parameter, 0.5f, 0.6f, hVisualMaterial);

    g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(0.7f, 2.0f);
    Pos[0] = p_stPosition->xX;
    Pos[1] = 0.5f + p_stPosition->xY;
    Pos[2] = p_stPosition->xZ - 0.5f;
    Direction[0] = 0.5f;
    Direction[1] = 0.16f;
    Direction[2] = 0.13f;
    AGO_vCreatePart(0x1103, Pos, Direction, parameter, 0.3f, 0.3f, hVisualMaterial);

    g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(0.7f, 2.0f);
    Pos[0] = p_stPosition->xX;
    Pos[1] = p_stPosition->xY - 0.5f;
    Pos[2] = p_stPosition->xZ;
    Direction[0] = 1.0f;
    Direction[1] = -0.29f;
    Direction[2] = -0.63f;
    AGO_vCreatePart(0x1103, Pos, Direction, parameter, 1.0f, 1.0f, hVisualMaterial);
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

void CreateType83AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection,
                     void *hVisualMaterial, MTH_tdxReal parameter)
{
    struct MTH3D_tdstVector_ Pos;
    struct MTH3D_tdstVector_ Direction;
    MTH_tdxReal scale;

    LIMIT_AGO_TO_EVERY(MTH_M_xConstFloatToReal(0.05f));
    Pos.xX = p_stPosition->xX + MTH_C_5 * p_stDirection->xX + MTH_C_2 * FLOAT_RANGED_RANDOM(-MTH_C_2, MTH_C_2);
    Pos.xY = p_stPosition->xY + MTH_C_5 * p_stDirection->xY + MTH_C_2 * FLOAT_RANGED_RANDOM(-MTH_C_2, MTH_C_2);
    Pos.xZ = p_stPosition->xZ + MTH_C_5 * p_stDirection->xZ - MTH_M_xLongToReal(4);
    scale = FLOAT_RANGED_RANDOM(MTH_M_xMul(parameter, MTH_M_xConstFloatToReal(0.20f)), MTH_M_xMul(parameter, MTH_M_xConstFloatToReal(0.25f)));
    Direction.xX = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
    Direction.xY = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
    Direction.xZ = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(2.5f), MTH_M_xConstFloatToReal(4.5f));

    AGO_vCreatePart(AGO_ZELDA | AGO_MOVINGSINXY | AGO_APPEAR, &Pos, &Direction, MTH_C_Inv2, scale, scale, hVisualMaterial);
}

void CreateType104AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter)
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

void CreateType1202AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    int i;
    struct AGO_Part_ * p;
    float scaley;
    float scalex;
    float Pos[3];
    float Direction[3];
    for (i = 0; i < 2; i++)
    {
        Copy_a3f_Array(Pos, p_stPosition);
        Pos[0] += FLOAT_RANGED_RANDOM(-20.0f, 20.0f);
        Pos[1] += FLOAT_RANGED_RANDOM(-20.0f, 20.0f);
        Pos[2] += FLOAT_RANGED_RANDOM(2.2f, 6.6f);
        Direction[0] = -0.5f;
        Direction[1] = 0.5f;
        Direction[2] = 0.0f;
        scalex = FLOAT_RANGED_RANDOM(25.0f, 45.0f);
        scaley = FLOAT_RANGED_RANDOM(25.0f, 45.0f);
        p = AGO_vCreatePart(0x17, Pos, Direction, 0.5f, scalex, scaley, hVisualMaterial);
        if (p)
        {
            p->AdditionnalMaterial = AGO_gExtraMaterial;
            p->a3_fAdditionnalVector[0] = FLOAT_RANGED_RANDOM(120.0f, 200.0f);
            p->a3_fAdditionnalVector[1] = 1.0f;
            p->a3_fAdditionnalVector[2] = FLOAT_RANGED_RANDOM(50.0f, 150.0f);
            p->Transparency = 5.0f;
        }
    }
}

void CreateType1203AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    int i;
    struct AGO_Part_ * p;
    float scale;
    float Pos[3];
    float Direction[3];
    p_stPosition->xX += FLOAT_RANGED_RANDOM(-8.0f, 2.0f);
    p_stPosition->xY += FLOAT_RANGED_RANDOM(-2.0f, 8.0f);
    for (i = 0; i < 1; i++)
    {
        Copy_a3f_Array(Pos, p_stPosition);
        Pos[2] += FLOAT_RANGED_RANDOM(-0.2f, 0.2f);
        Direction[0] = FLOAT_RANGED_RANDOM(0.0f, 0.3f);
        Direction[1] = FLOAT_RANGED_RANDOM(16.0f, 20.0f);
        Direction[2] = FLOAT_RANGED_RANDOM(0.9f, 1.9f);
        scale = FLOAT_RANGED_RANDOM(0.2f, 0.4f);
        p = AGO_vCreatePart(0x4016, Pos, Direction, 0.5f, scale, scale, hVisualMaterial);
        if (p)
        {
            p->Transparency = 200.0f;
            p->a2_fScaleSpeed[0] = 1.0f;
            p->fAnimTimeScale = FLOAT_RANGED_RANDOM(50.0f, 130.0f);
            p->a3_fAdditionnalVector[0] = Direction[0];
            p->a3_fAdditionnalVector[1] = 20.0f;
        }
    }
}

void CreateType1204AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    struct AGO_Part_ *p;
    int i;
    float scale;
    float Pos[3];
    float Direction[3];

    LIMIT_AGO_TO_EVERY(0.5f)
    for (i = 0; i < 1; i++)
    {
        Copy_a3f_Array(Pos, p_stPosition);
        Pos[2] = FLOAT_RANGED_RANDOM(0.0f, 0.3f);
        Direction[0] = FLOAT_RANGED_RANDOM(0.0f, 0.3f);
        Direction[1] = FLOAT_RANGED_RANDOM(32.0f, 40.0f);
        Direction[2] = FLOAT_RANGED_RANDOM(0.5f, 0.6f);
        scale = FLOAT_RANGED_RANDOM(0.4f, 0.5f);
        p = AGO_vCreatePart(0x3014, Pos, Direction, 0.5f, scale, 0.5f * scale, hVisualMaterial);
        if (p)
        {
            p->a2_fScaleSpeed[0] = 0.5f;
            p->AdditionnalMaterial = AGO_gExtraMaterial;
            p->a3_fAdditionnalVector[0] = Direction[0];
            p->a3_fAdditionnalVector[1] = 40.0f;
        }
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

void CreateType3AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    struct AGO_Part_ * p;
    unsigned int ulCpt;
    float fScale;
    float Pos[3];
    float Direction[3];
    if (!AGO_bPrevAGOWasExtraParam)
    {
        AGO_gExtraParameter1[0] = 0.3f;
        AGO_gExtraParameter1[1] = 0.15f;
        AGO_gExtraParameter1[2] = 50.0f;
        AGO_gExtraParameter2[0] = 0.5f;
        AGO_gExtraParameter2[1] = 0.2f;
        AGO_gExtraParameter2[2] = 0.5f;
        AGO_gExtraMaterial = NULL;
        AGO_gExtraFloatParameter = 3.0f;
    }
    ulCpt = (unsigned int)parameter;
    for (; ulCpt != 0; ulCpt--)
    {
        Copy_a3f_Array(Pos, p_stPosition);
        Pos[0] += FLOAT_RANGED_RANDOM(-p_stDirection->xY, p_stDirection->xY);
        Pos[1] += FLOAT_RANGED_RANDOM(-p_stDirection->xY, p_stDirection->xY);
        Direction[0] = 0.0f;
        Direction[1] = 0.0f;
        Direction[2] = (float)rand() * p_stDirection->xZ / (float)RAND_MAX;
        fScale = AGO_gExtraParameter1[0] + (FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[1], AGO_gExtraParameter1[1]));
        g_AGO_AnimTimeLag = 60.0f * FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[2], 0.0f);
        g_AGO_AnimTimeScale = AGO_gExtraParameter2[0] + (FLOAT_RANGED_RANDOM(-AGO_gExtraParameter2[1], AGO_gExtraParameter2[1]));
        AGO_vCreatePart(0x04100001, Pos, Direction, p_stDirection->xX, fScale, fScale, hVisualMaterial);
        if (AGO_gExtraMaterial)
        {
            g_AGO_AnimTimeScale = 1.0f;
            g_AGO_AnimTimeLag = 0.0f;
            Direction[0] = 0.0f;
            Direction[1] = 0.0f;
            Direction[2] = 0.0f;
            fScale *= AGO_gExtraParameter2[2];
            p = AGO_vCreatePart(0x100705, Pos, Direction, p_stDirection->xX, fScale, fScale, (void*)AGO_gExtraMaterial);
            if (p)
            {
                p->a2_fScaleSpeed[0] = p->a2_fScaleSpeed[1] = fScale * AGO_gExtraFloatParameter;
                p->Transparency = 128.0f;
            }
        }
    }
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

void CreateType6AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter)
{
    unsigned int ulCpt;
    struct AGO_Part_* p;
    float fDist;
    float fTime;
    float scale;
    float Pos[3];
    float Direction[3];
    struct MTH3D_tdstVector_ stHit;
    float fT;

    if (!AGO_bPrevAGOWasExtraParam)
    {
        AGO_gExtraParameter1[0] = 5.0f;
        AGO_gExtraParameter1[1] = 0.15f;
        AGO_gExtraParameter1[2] = 0.75f;
        AGO_gExtraParameter2[0] = 0.0f;
        AGO_gExtraParameter2[1] = 5.0f;
        AGO_gExtraParameter2[2] = 1.0f;
    }

    ulCpt = (unsigned int)parameter;
    while (ulCpt--)
    {
        Direction[0] = p_stDirection->xX;
        Direction[1] = p_stDirection->xY;
        Direction[2] = p_stDirection->xZ;
        fTime = AGO_gExtraParameter1[0] + (FLOAT_RANGED_RANDOM(-AGO_gExtraParameter2[0], AGO_gExtraParameter2[0]));
        scale = AGO_gExtraParameter1[1];
        do
        {
            Pos[0] = p_stPosition->xX + (FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[2], AGO_gExtraParameter1[2]));
            Pos[1] = p_stPosition->xY + (FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[2], AGO_gExtraParameter1[2]));
            Pos[2] = p_stPosition->xZ + (FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[2], AGO_gExtraParameter1[2]));

            fDist = MTH3D_M_xVectorGap((struct MTH3D_tdstVector_*)Pos, p_stPosition);
        } while (fDist > AGO_gExtraParameter1[2]);

        fDist = INT_fn_xDistancePointToLine((struct MTH3D_tdstVector_*)Pos, p_stPosition, p_stDirection, &fT, &stHit);
        fDist = AGO_gExtraParameter2[1] * ((fDist * fDist) / (AGO_gExtraParameter1[2] * AGO_gExtraParameter1[2]));
        fTime *= 1.0f / (1.0f + fDist);
        p = AGO_vCreatePart(0xb018, Pos, Direction, fTime, scale, scale, hVisualMaterial);
        if (p)
            p->a3_fAdditionnalVector[0] = AGO_gExtraParameter2[2];
    }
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

void CreateType22AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    struct AGO_Part_ * p;
    unsigned int ulCpt;
    float Pos[3];
    float Direction[3];
    if (!AGO_bPrevAGOWasExtraParam)
    {
        AGO_gExtraParameter1[0] = 6.0f;
        AGO_gExtraParameter1[1] = 1.0f;
        AGO_gExtraParameter1[2] = 0.2f;
        AGO_gExtraParameter2[0] = 100.0f;
        AGO_gExtraParameter2[1] = 255.0f;
    }
    ulCpt = (unsigned int)parameter;
    for (; ulCpt != 0; ulCpt--)
    {
        Direction[0] = FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[0], AGO_gExtraParameter1[0]);
        Direction[1] = FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[0], AGO_gExtraParameter1[0]);
        Direction[2] = FLOAT_RANGED_RANDOM(AGO_gExtraParameter1[1], p_stDirection->xZ);
        Pos[0] = FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[2], AGO_gExtraParameter1[2]) + p_stPosition->xX;
        Pos[1] = FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[2], AGO_gExtraParameter1[2]) + p_stPosition->xY;
        Pos[2] = p_stPosition->xZ;
        p = AGO_vCreatePart(0x0401c010, Pos, Direction, p_stDirection->xY, p_stDirection->xX, p_stDirection->xX, hVisualMaterial);
        if (p)
        {
            p->Transparency = AGO_gExtraParameter2[1];
            p->fShadeSpeed = 255.0f / AGO_gExtraParameter2[0];
        }
    }
}

void CreateType24AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    unsigned int ulCpt;
    struct AGO_Part_ *p;
    float fScale;
    float fTime;
    float Pos[3];
    float Direction[3];

    if (!AGO_bPrevAGOWasExtraParam)
    {
        AGO_gExtraParameter1[0] = 5.0f;
        AGO_gExtraParameter1[1] = 8.0f;
        AGO_gExtraParameter1[2] = 0.5f;
        AGO_gExtraParameter2[0] = 0.5f;
        AGO_gExtraParameter2[1] = 0.5f;
        AGO_gExtraParameter2[2] = 0.5f;
        AGO_gExtraFloatParameter = 1.0f;
    }

    g_AGO_AnimTimeScale = AGO_gExtraFloatParameter;

    for (ulCpt = (unsigned int)parameter; ulCpt; ulCpt--)
    {
        Direction[0] = p_stDirection->xX;
        Direction[1] = p_stDirection->xY;
        Direction[2] = p_stDirection->xZ;
        fTime = AGO_gExtraParameter1[0] + FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[1], AGO_gExtraParameter1[1]);
        fScale = AGO_gExtraParameter2[0];
        Pos[0] = p_stPosition->xX + FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[2], AGO_gExtraParameter1[2]);
        Pos[1] = p_stPosition->xY + FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[2], AGO_gExtraParameter1[2]);
        Pos[2] = p_stPosition->xZ + FLOAT_RANGED_RANDOM(-AGO_gExtraParameter1[2], AGO_gExtraParameter1[2]);
        p = AGO_vCreatePart(0xB718, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, fTime, fScale, fScale, hVisualMaterial);
        if (p)
        {
            p->a2_fScaleSpeed[0] = AGO_gExtraParameter2[2];
            p->a2_fScaleSpeed[1] = AGO_gExtraParameter2[2];
            p->a3_fAdditionnalVector[0] = AGO_gExtraParameter2[1];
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

void AGO_vAddParticle(unsigned int PartType, struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    float Pos[3];
    float Direction[3];
    int i;
    float scale;
    g_AGO_AnimTimeScale = 1.0f;
    g_AGO_AnimTimeLag = 0;
    if (!HasAGO2BeenInit)
    {
        HasAGO2BeenInit = 1;
        AGO2_vFirstInitAndRegisterAGO2Types();
    }
    if (PartType >= 10000)
    {
        if (AGO_bPrevAGOWasExtraParam)
        {
            AGO3_vAddPart(PartType - 10000, p_stPosition, p_stDirection, hVisualMaterial, parameter, (struct MTH3D_tdstVector_ *)AGO_gExtraParameter1, (struct MTH3D_tdstVector_ *)AGO_gExtraParameter2, (struct MTH3D_tdstVector_ *)AGO_gExtraMaterial, AGO_gExtraFloatParameter);
            AGO_bPrevAGOWasExtraParam = 0;
        }
        else
            AGO3_vAddPart(PartType - 10000, p_stPosition, p_stDirection, hVisualMaterial, parameter, NULL, NULL, NULL, 0.0f);
        return;
    }

    Copy_a3f_Array(Pos, p_stPosition);
    Copy_a3f_Array(Direction, p_stDirection);
    if (EngineIsFrozen() || fn_bIsEngineInPause())
    {
        if (PartType != 110 && PartType != 125 && PartType != 120 && PartType != 50 && PartType != 4600 && PartType != 4601)
            return;
    }
    switch (PartType)
    {
    case 1:
        parameter += 1.0f;
        AGO_vCreatePart(AGO_STILL | AGO_TIMELIMITED, (struct MTH3D_tdstVector_ *)Pos, NULL, 2.0f, parameter, parameter, hVisualMaterial);
        break;
    case 2:
        parameter += 1.0f;
        AGO_vCreatePart(AGO_STILL | AGO_TIMELIMITED, (struct MTH3D_tdstVector_ *)Pos, NULL, Direction[0], parameter, parameter, hVisualMaterial);
        break;
    case 3:
        CreateType3AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 4:
        FUN_004a2430(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 5:
        CreateType5AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 6:
        CreateType6AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 7:
        g_AGO_PloufMaterial = (int)hVisualMaterial;
        g_ffFrameTime = AGO_fGetTimeInSeconds();
        if (g_fNextPlouf == 0.0f)
            g_fNextPlouf = g_ffFrameTime;
        if (g_fNextPlouf > g_ffFrameTime)
            return;
        g_fNextPlouf = g_ffFrameTime + 0.2f;
        if (Direction[0] > 300.0f)
            Direction[0] = 250.0f;
        if (g_DoSmallPlouf)
        {
            AGO_vCreatePart(AGO_STILL | AGO_XYPLAN | AGO_SCALING_SLOW | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, Direction[0], Direction[2], Direction[2], hVisualMaterial);
        }
        else
        {
            AGO_vCreatePart(AGO_STILL | AGO_XYPLAN | AGO_SCALING_FAST | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, Direction[0], Direction[2], Direction[2], hVisualMaterial);
        }
        break;
    case 8:
        CreateType8AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 9:
    {
        scale = FLOAT_RANGED_RANDOM(0.5f, 0.8f);
        AGO_vCreatePart(AGO_STILL | AGO_UNSCALING_FAST | AGO_SHADE_FASTEST, (struct MTH3D_tdstVector_ *)Pos, NULL, parameter, scale, scale, hVisualMaterial);
        for (i = 8; i; i--)
        {
            Direction[0] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
            Direction[1] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
            Direction[2] = FLOAT_RANGED_RANDOM(-0.2f, 6.0f);
            scale = FLOAT_RANGED_RANDOM(0.19f, 0.35f);
            AGO_vCreatePart(AGO_FALLING | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        }
    }
    break;
    case 10:
    {
        LIMIT_AGO_TO_EVERY(0.1f);
        Direction[0] = 0.0f; Direction[1] = 0.0f; Direction[2] = 0.0f;
        scale = 0.4f;
        AGO_vCreatePart(AGO_FALLING_SLOW | AGO_UNSCALING_SLOW | AGO_SHADE_SLOW, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
    }
    break;
    case 11:
    {
        float fRadius = p_stDirection->xX;
        float cos1, sin1;
        int Number = (int)p_stDirection->xY;
        for (i = 0; i < Number; i++)
        {
            float angle = 6.28f * (float)i / (float)Number;
            cos1 = MTH_M_xCos(angle);
            sin1 = MTH_M_xSin(angle);
            g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(0.2f, 3.0f);
            Pos[0] = p_stPosition->xX + fRadius * cos1; Pos[1] = p_stPosition->xY + fRadius * sin1; Pos[2] = p_stPosition->xZ;
            Direction[0] = fRadius * cos1; Direction[1] = fRadius * sin1; Direction[2] = 1.53f;
            scale = FLOAT_RANGED_RANDOM(0.2f, 1.2f);
            AGO_vCreatePart(AGO_MOVING | AGO_SCALING_FAST | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        }
    }
    break;
    case 12:
        for (i = 8; i; i--)
        {
            Direction[0] = p_stDirection->xX * FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
            Direction[1] = p_stDirection->xX * FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
            Direction[2] = p_stDirection->xX * FLOAT_RANGED_RANDOM(-0.2f, 6.0f);
            AGO_vCreatePart(AGO_FALLING | 0xB000, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, p_stDirection->xX, parameter, parameter, hVisualMaterial);
        }
        break;
    case 13:
        CreateType13AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 14:
        FUN_004a2790(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 15:
        CreateType15AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 16:
        break;
    case 17:
        CreateType17AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 18:
        CreateType18AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 19:
    {
        float fNorm;
        fNorm = p_stDirection->xX * p_stDirection->xX + p_stDirection->xY * p_stDirection->xY + p_stDirection->xZ * p_stDirection->xZ;
        if (fNorm <= 0.001f) return;
        fNorm = 1.0f / MTH_M_xSqrt(fNorm);
        p_stDirection->xX *= fNorm; p_stDirection->xY *= fNorm; p_stDirection->xZ *= fNorm;
        Copy_a3f_Array(Direction, p_stDirection);
        scale = 0.5f;
        AGO_vCreatePart(AGO_STILL | AGO_ORTHOPLAN | AGO_SCALING_SLOW | AGO_SHADE_MID, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
    }
    break;
    case 20:
    {
        float fNorm;
        fNorm = p_stDirection->xX * p_stDirection->xX + p_stDirection->xY * p_stDirection->xY + p_stDirection->xZ * p_stDirection->xZ;
        if (fNorm <= 0.001f) return;
        fNorm = 1.0f / MTH_M_xSqrt(fNorm);
        p_stDirection->xX *= fNorm; p_stDirection->xY *= fNorm; p_stDirection->xZ *= fNorm;
        Copy_a3f_Array(Direction, p_stDirection);
        scale = 0.5f;
        AGO_vCreatePart(AGO_STILL | AGO_ORTHOPLAN | AGO_SCALING_FASTEST | AGO_SHADE_MEGAFAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
    }
    break;
    case 21:
    {
        CreateType21AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
    }
    break;
    case 22:
        CreateType22AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 23:
    {
        AGO_vTransformHandVector(Pos, Direction);
        Copy_a3f_Array(Direction, p_stPosition);
        scale = FLOAT_RANGED_RANDOM(0.1f, 0.15f);
        for (i = 0; i < 3; i++) Pos[i] = Direction[i] + FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        AGO_vCreatePart(AGO_FASEGOINGTO, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        break;
    }
    break;
    case 24:
        CreateType24AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 25:
        CreateType25AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 26:
    {
        LIMIT_AGO_TO_EVERY(FLOAT_RANGED_RANDOM(0.0f, 0.5f));
        if (Pos[2] > parameter) return;
        scale = FLOAT_RANGED_RANDOM(0.02f, 0.1f);
        Direction[0] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        Direction[1] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        Direction[2] = FLOAT_RANGED_RANDOM(1.0f, 4.0f);
        AGO_vCreatePart(AGO_MOVINGSINXY | AGO_SCALING_MEGASLOW | AGO_ZLIMITED, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        Pos[1] += 0.2f; Pos[2] += 0.2f;
        if (Pos[2] < parameter)
            AGO_vCreatePart(AGO_MOVINGSINXY | AGO_SCALING_MEGASLOW | AGO_ZLIMITED, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        Pos[1] -= 0.5f; Pos[2] += 0.1f;
        if (Pos[2] < parameter)
            AGO_vCreatePart(AGO_MOVINGSINXY | AGO_SCALING_MEGASLOW | AGO_ZLIMITED, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
    }
    break;
    case 27:
    {
        LIMIT_AGO_TO_EVERY(FLOAT_RANGED_RANDOM(0.0f, 0.5f));
        if (parameter > 7.0f) parameter = 7.0f;
        scale = FLOAT_RANGED_RANDOM(0.02f, 0.1f);
        Direction[0] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        Direction[1] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        Direction[2] = FLOAT_RANGED_RANDOM(2.0f, 4.0f);
        AGO_vCreatePart(AGO_MOVINGSINXY | AGO_SCALING_MEGASLOW | AGO_TIMELIMITED, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        Pos[1] += 0.2f; Pos[2] += 0.2f;
        AGO_vCreatePart(AGO_MOVINGSINXY | AGO_SCALING_MEGASLOW | AGO_TIMELIMITED, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        Pos[1] -= 0.5f; Pos[2] += 0.1f;
        AGO_vCreatePart(AGO_MOVINGSINXY | AGO_SCALING_MEGASLOW | AGO_TIMELIMITED, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
    }
    break;
    case 28:
    {
        CreateType28AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
    }
    break;
    case 29:
    {
        for (i = 0; i < 3; i++)
        {
            Pos[i] = ((float *)p_stPosition)[i] + 8.0f * ((float *)p_stDirection)[i] + FLOAT_RANGED_RANDOM(-4.0f, 4.0f);
            Direction[i] = FLOAT_RANGED_RANDOM(-0.5f, 0.5f);
        }
        scale = FLOAT_RANGED_RANDOM(0.12f, 0.19f);
        AGO_vCreatePart(AGO_MOVINGSINXY | AGO_APPEAR | AGO_ZELDA, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 0.5f, scale, scale, hVisualMaterial);
    }
    break;
    case 30:
    {
        scale = FLOAT_RANGED_RANDOM(0.5f, 0.8f);
        AGO_vCreatePart(AGO_STILL | AGO_UNSCALING_FAST | AGO_SHADE_FASTEST, (struct MTH3D_tdstVector_ *)Pos, NULL, parameter, scale, scale, hVisualMaterial);
        for (i = parameter; i; i--)
        {
            Direction[0] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
            Direction[1] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
            Direction[2] = FLOAT_RANGED_RANDOM(-0.2f, 3.0f);
            scale = FLOAT_RANGED_RANDOM(0.1f, 0.15f);
            AGO_vCreatePart(AGO_FALLING | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        }
    }
    break;
    case 31:
    {
        LIMIT_AGO_TO_EVERY(0.5f);
        Direction[0] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
        Direction[1] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
        Direction[2] = FLOAT_RANGED_RANDOM(0.0f, 6.0f);
        scale = FLOAT_RANGED_RANDOM(0.35f, 0.65f);
        AGO_vCreatePart(AGO_SPIRALE | AGO_SHADE_SLOW, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
    }
    break;
    case 32:
        if (Direction[0] > 300.0f)
            Direction[0] = 250.0f;
        AGO_vCreatePart(AGO_STILL | AGO_XYPLAN | AGO_SCALING_MID | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, Direction[0], Direction[2], Direction[2], hVisualMaterial);
        break;
    case 33:
    {
        scale = FLOAT_RANGED_RANDOM(-parameter, parameter);
        Pos[0] -= scale * p_stDirection->xY;
        Pos[1] += scale * p_stDirection->xX;
        AGO_vCreatePart(AGO_STILL | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, NULL, 2.0f, 2.0f, 2.0f, hVisualMaterial);
    }
    break;
    case 35:
    {
        CreateType35AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
    }
    break;
    case 39:
    {
        scale = p_stDirection->xY * 0.5f;
        AGO_vCreatePart(AGO_STILL | AGO_SCALING_SLOW | AGO_SHADE_SLOW | AGO_BASEDSCALE, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.01f, scale, scale, hVisualMaterial);
    }
    break;
    case 42:
    {
        g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(0.7f, 1.8f);
        scale = FLOAT_RANGED_RANDOM(0.2f, 0.8f);
        Pos[0] += FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        Pos[1] += FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
        Direction[0] = FLOAT_RANGED_RANDOM(-0.2f, 0.2f);
        Direction[1] = FLOAT_RANGED_RANDOM(-0.2f, 0.2f);
        Direction[2] = FLOAT_RANGED_RANDOM(1.0f, 2.0f);
        AGO_vCreatePart(AGO_MOVING | AGO_SCALING_SLOW, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 0.01f, scale, scale, hVisualMaterial);
    }
    break;
    case 45:
    {
        for (i = 9; i; i--)
        {
            Direction[0] = FLOAT_RANGED_RANDOM(-2.0f * parameter, 2.0f * parameter);
            Direction[1] = FLOAT_RANGED_RANDOM(-2.0f * parameter, 2.0f * parameter);
            Direction[2] = FLOAT_RANGED_RANDOM(-0.2f * parameter, 6.0f * parameter);
            scale = FLOAT_RANGED_RANDOM(0.8f * parameter, 0.16f * parameter);
            AGO_vCreatePart(AGO_FALLING | AGO_UNSCALING_FAST | AGO_SHADE_MID, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        }
    }
    break;
    case 46:
    {
        g_AGO_AnimTimeScale = 0.7f;
        AGO_vCreatePart(AGO_STILL | AGO_SCALING_SLOW, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.01f, 0.5f * parameter, 0.5f * parameter, hVisualMaterial);
        Pos[0] += FLOAT_RANGED_RANDOM(-2.0f * parameter, 2.0f * parameter);
        Pos[1] += FLOAT_RANGED_RANDOM(-2.0f * parameter, 2.0f * parameter);
        g_AGO_AnimTimeScale = 1.25f;
        AGO_vCreatePart(AGO_STILL | AGO_SCALING_SLOW, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.01f, 0.5f * parameter, 0.5f * parameter, hVisualMaterial);
    }
    break;
    case 47:
    {
        AGO_vCreatePart(AGO_STILL | AGO_SCALING_FASTEST | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.01f, parameter, parameter, hVisualMaterial);
    }
    break;
    case 48:
    {
        if (parameter >= 9.0f)
        {
            AGO_vCreatePart(AGO_STILL | AGO_XYPLAN | AGO_SCALING_FASTEST | AGO_SHADE_MID, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.1f, parameter * 0.7f, parameter * 0.7f, hVisualMaterial);
        }
        else
        {
            AGO_vCreatePart(AGO_STILL | AGO_XYPLAN | AGO_SCALING_FASTEST | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.1f, 0.05f * parameter, 0.05f * parameter, hVisualMaterial);
        }
    }
    break;
    case 49:
    {
        struct AGO_Part_ * p;
        p = AGO_vCreatePart(AGO_STILL | AGO_SCALING_XTOY | AGO_SHADE_MEGAFAST, (struct MTH3D_tdstVector_ *)Pos, NULL, 255.0f, 0.7f * parameter, 0.7f * parameter, hVisualMaterial);
        if (p) p->Transparency = 300.0f;
    }
    break;
    case 50:
    {
        Copy_a3f_Array(AGO_gExtraParameter1, Pos);
        Copy_a3f_Array(AGO_gExtraParameter2, Direction);
        AGO_gExtraFloatParameter = parameter;
        AGO_gExtraMaterial = (int)hVisualMaterial;
        AGO_bPrevAGOWasExtraParam = 1;
    }
    break;
    case 51:
    {
        struct AGO_Part_ * p;
        p = AGO_vCreatePart(AGO_STILL | AGO_REMANANCE2 | AGO_SHADE_MEGAFAST, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.1f, 1.0f, 1.0f, hVisualMaterial);
        if (p) for (i = 0; i < 3; i++) p->a3_fInitialPosition[i] = Direction[i];
    }
    break;
    case 52:
    {
        CreateType52AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
    }
    break;
    case 55:
    {
        int j;
        scale = Direction[0];
        i = ((int)Direction[1]) + 1;
        for (; i; i--)
        {
            for (j = 0; j < 3; j++) Direction[j] = FLOAT_RANGED_RANDOM(-parameter, parameter);
            AGO_vCreatePart(AGO_MOVING | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 1.0f, scale, scale, hVisualMaterial);
        }
    }
    break;
    case 60:
    {
        CreateType60AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
    }
    break;
    case 62:
    {
        CreateType62AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
    }
    break;
    case 65:
    {
        CreateType65AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
    }
    break;
    case 67:
    {
        CreateType67AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
    }
    break;
    default:
        AGO_vAddParticleContd(PartType, p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    }
    if (PartType != 50)
        AGO_bPrevAGOWasExtraParam = 0;
}

void AGO_vAddParticleContd(unsigned int PartType, struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, float parameter)
{
    float Pos[3];
    float Direction[3];
    int i;
    float scale;
    g_AGO_AnimTimeScale = 1.0f;
    Copy_a3f_Array(Pos, p_stPosition);
    Copy_a3f_Array(Direction, p_stDirection);
    switch (PartType)
    {
    case 68:
    {
        int j;
        switch (GAM_MultiVP_fn_ucGetNumberOfPlayers())
        {
        case 1:
            i = 6;
            break;
        case 2:
            i = 3;
            break;
        default:
            i = 1;
            break;
        }
        for (j = i; j; j--)
        {
            Direction[0] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
            Direction[1] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
            Direction[2] = FLOAT_RANGED_RANDOM(-0.2f, 4.0f);
            scale = FLOAT_RANGED_RANDOM(0.05f, 0.12f);
            AGO_vCreatePart(AGO_FALLING_SLOW | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        }
    }
    break;
    case 69:
    {
        struct AGO_Part_ *p;
        int j;
        AGO_vTransformHandVector(Pos, Direction);
        for (j = 0; j < 3; j++)
        {
            for (i = 0; i < 3; i++) Direction[i] = Pos[i] + FLOAT_RANGED_RANDOM(-1.5f, 1.5f);
            p = AGO_vCreatePart(AGO_STILL | AGO_REMANANCE2 | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.1f, 5.0f, 5.0f, hVisualMaterial);
            if (p) for (i = 0; i < 3; i++) p->a3_fInitialPosition[i] = Direction[i];
        }
    }
    break;
    case 71:
    {
        struct AGO_Part_ *p;
        AGO_vTransformHandVector(Pos, Direction);
        scale = FLOAT_RANGED_RANDOM(0.3f * parameter, 0.3f * parameter);
        p = AGO_vCreatePart(AGO_STILL | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.1f, scale, scale, hVisualMaterial);
        if (p) p->Transparency = 500.0f;
    }
    break;
    case 72:
        CreateType72AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 83:
        CreateType83AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 99:
        scale = FLOAT_RANGED_RANDOM(0.5f, 0.8f);
        AGO_vCreatePart(AGO_STILL | AGO_UNSCALING_FAST | AGO_SHADE_FASTEST, (struct MTH3D_tdstVector_ *)Pos, NULL, parameter, scale, scale, hVisualMaterial);
        for (i = (int)(4.0f * (parameter + 1.0f)); i; i--)
        {
            Direction[0] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
            Direction[1] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
            Direction[2] = FLOAT_RANGED_RANDOM(-0.2f, 6.0f);
            scale = FLOAT_RANGED_RANDOM(0.19f, 0.35f);
            AGO_vCreatePart(AGO_FALLING | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        }
        break;
    case 100:
        break;
    case 101:
        break;
    case 102:
        break;
    case 103:
        break;
    case 104:
        CreateType104AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 105:
    {
        int j;
        scale = Direction[0];
        i = ((int)Direction[1]) + 1;
        for (; i; i--)
        {
            for (j = 0; j < 3; j++) Direction[j] = FLOAT_RANGED_RANDOM(-parameter, parameter);
            AGO_vCreatePart(AGO_FALLING_MEGAFAST | AGO_BIG_RANDOM_SCALE | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 1.0f, scale, scale, hVisualMaterial);
        }
    }
    break;
    case 110:
    {
        struct AGO_Part_ *p;
        if (parameter < 0.0f)
            parameter = 0.0f;
        else if (parameter > 249.0f)
            parameter = 255.0f;
        p = AGO_vCreatePart(AGO_FRAME, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, 1.0f, 1.0f, hVisualMaterial);
        if (p) p->Transparency = parameter;
    }
    break;
    case 120:
        AddGauge(Pos, Direction, parameter, (void *)AGO_gExtraMaterial, hVisualMaterial);
        break;
    case 125:
        if (AGO_bPrevAGOWasExtraParam)
        {
            AddIconeWithUVs(Pos, Direction, parameter, hVisualMaterial, AGO_gExtraParameter1, AGO_gExtraParameter2);
        }
        else
        {
            AddIcone(Pos, Direction, parameter, hVisualMaterial);
        }
        break;
    case 132:
    {
        static float XAngle;
        static float YAngle;
        static float ZAngle;
        float Norm;
        scale = FLOAT_RANGED_RANDOM(0.6f * parameter, 0.8f * parameter);
        Direction[0] = 0.5773502691896f * MTH_M_xCos(XAngle) - 0.5773502691896f * MTH_M_xSin(YAngle);
        Direction[1] = 0.5773502691896f * MTH_M_xSin(XAngle) + 0.5773502691896f * MTH_M_xCos(YAngle) + 0.5773502691896f * MTH_M_xCos(ZAngle) - 0.5773502691896f * MTH_M_xSin(XAngle);
        Direction[2] = 0.5773502691896f * MTH_M_xCos(XAngle) - 0.5773502691896f * MTH_M_xCos(YAngle) + 0.5773502691896f * MTH_M_xSin(ZAngle) - 0.5773502691896f * MTH_M_xCos(YAngle);
        XAngle += g_fTimeDifference * 1.0f;
        YAngle += g_fTimeDifference * 6.9f;
        ZAngle += g_fTimeDifference * 3.1564f;
        Norm = Direction[0] * Direction[0] + Direction[1] * Direction[1] + Direction[2] * Direction[2];
        Norm = 1.0f / MTH_M_xSqrt(Norm);
        Direction[0] *= Norm;
        Direction[1] *= Norm;
        Direction[2] *= Norm;
        AGO_vCreatePart(AGO_STILL | AGO_ORTHOPLAN | AGO_SHADE_FASTEST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 0.1f, scale, scale, hVisualMaterial);
        Pos[0] += p_stDirection->xX;
        Pos[1] += p_stDirection->xY;
        Pos[2] += p_stDirection->xZ;
        Norm = Direction[0];
        Direction[0] = Direction[2];
        Direction[2] = Norm;
        AGO_vCreatePart(AGO_STILL | AGO_ORTHOPLAN | AGO_SHADE_FASTEST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 0.1f, scale, scale, hVisualMaterial);
    }
    break;
    case 151:
    {
        struct AGO_Part_ *p;
        scale = FLOAT_RANGED_RANDOM(0.1f, 0.5f);
        p = AGO_vCreatePart(AGO_MOVING | AGO_UNSHADE | AGO_TIMELIMITED, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, scale, scale, hVisualMaterial);
        if (p) p->Transparency = 0.01f;
    }
    break;
    case 155:
    {
        int j;
        scale = Direction[0];
        i = ((int)Direction[1]) + 1;
        for (; i; i--)
        {
            for (j = 0; j < 3; j++) Direction[j] = FLOAT_RANGED_RANDOM(-parameter, parameter);
            AGO_vCreatePart(AGO_MOVING | AGO_SHADE_MEGAFAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 1.0f, scale, scale, hVisualMaterial);
        }
    }
    break;
    case 156:
        parameter += 1.0f;
        g_AGO_AnimTimeScale = 0.3333333f;
        AGO_vCreatePart(AGO_STILL | AGO_TIMELIMITED, (struct MTH3D_tdstVector_ *)Pos, NULL, 2.0f, parameter, parameter, hVisualMaterial);
        break;
    case 157:
        AGO_vCreatePart(AGO_STILL | AGO_XYPLAN | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos, NULL, 2.0f, parameter, parameter, hVisualMaterial);
        break;
    case 158:
        CreateType158AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 163:
    {
        struct AGO_Part_ *p;
        unsigned int i;
        for (i = 0; i < g_ulNumberOfAgos; i++)
        {
            p = &(g_AGO[i]);
            if (p->ulType == 0x60000000)
            {
                if ((AGO_CompareVector(p->a3_fInitialPosition, Pos)) &&
                    (AGO_CompareVector(p->a3_fPosition, Direction))) return;
                if ((AGO_CompareVector(p->a3_fInitialPosition, Direction)) &&
                    (AGO_CompareVector(p->a3_fPosition, Pos))) return;
            }
        }
        p = &(g_AGO[g_ulNumberOfAgos]);
        AGO_vCreatePart(AGO_STILL | AGO_REMANANCE3, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.1f, 1.0f, 1.0f, hVisualMaterial);
        for (i = 0; i < 3; i++)
            p->a3_fInitialPosition[i] = Direction[i];
        g_bUsingMapMondeAGOs = 1;
    }
    break;
    case 167:
        if (parameter <= 0.01f) g_DoSmallPlouf = 0;
        else g_DoSmallPlouf = 1;
        break;
    case 170:
        break;
    case 171:
        break;
    case 175:
    {
        int j;
        float fNorm1 = 0.0f;
        struct MTH3D_tdstVector_ V1, V2;
        float V3[3], V4[3];
        if (parameter == 0.0f) return;
        parameter *= 0.5f;
        for (i = 0; i < 3; i++)
        {
            V4[i] = Direction[i];
            Direction[i] -= Pos[i];
            fNorm1 += Direction[i] * Direction[i];
        }
        if (fNorm1 != 0.0f)
        {
            fNorm1 = 1.0f / MTH_M_xSqrt(fNorm1);
            for (i = 0; i < 3; i++) Direction[i] *= fNorm1;
            AGO_Define_OrthogonalVectors((struct MTH3D_tdstVector_ *)Direction, &V1, &V2);
            for (j = 0; j < 12; j++)
            {
                fNorm1 = 0.0f;
                for (i = 0; i < 3; i++)
                {
                    V3[i] = ((float *)&V1)[i] * FLOAT_RANGED_RANDOM(-8.0f, 8.0f) + ((float *)&V2)[i] * FLOAT_RANGED_RANDOM(-8.0f, 8.0f);
                    fNorm1 += V3[i] * V3[i];
                }
                if (fNorm1 != 0.0f)
                {
                    fNorm1 = parameter * (1.0f / MTH_M_xSqrt(fNorm1));
                    for (i = 0; i < 3; i++) V3[i] = V4[i] + fNorm1 * V3[i];
                }
                scale = FLOAT_RANGED_RANDOM(0.05f, 0.3f);
                AGO_vCreatePart(AGO_GOTO, (struct MTH3D_tdstVector_ *)V3, (struct MTH3D_tdstVector_ *)Pos, 2.0f, scale, scale, hVisualMaterial);
            }
        }
    }
    break;
    case 176:
    {
        float Pos2[3];
        float sx;
        float scale;
        sx = 10.0f * g_ffFrameTime;
        scale = parameter;
        g_AGO_AnimTimeScale = 0.5f;
        parameter *= 2.0f;
        Pos2[0] = Pos[0];
        Pos2[1] = Pos[1];
        Pos2[2] = Pos[2] + 2.125f;
        AGO_vCreatePart(AGO_STILL | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos2, NULL, 1.0f, 0.25f * parameter, 0.25f * parameter, hVisualMaterial);
        parameter = scale * FLOAT_RANGED_RANDOM(0.5f, 2.0f);
        Pos2[0] = Pos[0];
        Pos2[1] = 1.0f + Pos[1];
        Pos2[2] = Pos[2] + 1.0f + MTH_M_xSin(45.654655f + 1.1654f * sx);
        AGO_vCreatePart(AGO_STILL | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos2, NULL, 1.0f, 0.25f * parameter, 0.25f * parameter, hVisualMaterial);
        parameter = scale * FLOAT_RANGED_RANDOM(0.5f, 2.0f);
        Pos2[0] = Pos[0] + MTH_M_xSin(3.01321f + 2.0f * sx);
        Pos2[1] = Pos[1] + MTH_M_xCos(3.01321f + 2.0f * sx);
        Pos2[2] = 2.564f + Pos[2] + MTH_M_xSin(2.0f * sx) * MTH_M_xCos(2.0f * sx);
        AGO_vCreatePart(AGO_STILL | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos2, NULL, 1.0f, 0.25f * parameter, 0.25f * parameter, hVisualMaterial);
        parameter = scale * FLOAT_RANGED_RANDOM(0.5f, 2.0f);
        Pos2[0] = Pos[0] - MTH_M_xCos(10.0f + sx);
        Pos2[1] = Pos[1] + MTH_M_xSin(10.0f + sx);
        Pos2[2] = 2.5f + Pos[2] + MTH_M_xSin(1.1231f * sx);
        AGO_vCreatePart(AGO_STILL | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos2, NULL, 1.0f, 0.25f * parameter, 0.25f * parameter, hVisualMaterial);
        parameter = scale * FLOAT_RANGED_RANDOM(0.5f, 2.0f);
        Pos2[0] = Pos[0] + MTH_M_xSin(0.1546f * sx);
        Pos2[1] = Pos[1] + MTH_M_xCos(0.1546f * sx);
        Pos2[2] = 2.0f + Pos[2] + MTH_M_xCos(1.65446f * sx);
        AGO_vCreatePart(AGO_STILL | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos2, NULL, 1.0f, 0.25f * parameter, 0.25f * parameter, hVisualMaterial);
    }
    break;
    case 177:
    {
        int j;
        Pos[2] += 2.125f;
        for (j = 0; j < 1; j++)
        {
            Direction[0] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
            Direction[1] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
            Direction[2] = FLOAT_RANGED_RANDOM(1.0f, 4.0f);
            AGO_vCreatePart(AGO_FALLING_SLOW | AGO_SHADE_FASTEST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 1.0f, 0.1f, 0.1f, hVisualMaterial);
        }
    }
    break;
    case 178:
    {
        float Direction[4];
        Pos[2] += 2.12f;
        Direction[0] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
        Direction[1] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
        Direction[2] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
        parameter *= 3.0f;
        AGO_vCreatePart(AGO_STILL | AGO_ORTHOPLAN | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 1.0f, parameter, parameter, hVisualMaterial);
    }
    break;
    case 260:
        GLI_fn_vDoCompleteFadeOut(15);
        break;
    case 261:
        break;
    case 262:
        FUN_0047b550(Pos[0] == 0.0f ? FALSE : TRUE, (struct GEO_tdstColor_ *)p_stDirection, parameter);
        break;
    case 300:
        break;
    case 500:
    {
        unsigned long IntParam = (unsigned long)parameter;
        AGO_vCreateTriangle(
            AGO_gExtraParameter1,
            AGO_gExtraParameter2,
            Pos,
            (void *)AGO_gExtraMaterial,
            0.0f, 0.0f,
            1.0f, 0.0f,
            1.0f, 1.0f,
            AGO_gExtraFloatParameter,
            IntParam);
        if (IntParam & 1)
        {
            AGO_vCreateTriangle(
                Direction,
                AGO_gExtraParameter1,
                Pos,
                (void *)AGO_gExtraMaterial,
                0.0f, 1.0f,
                0.0f, 0.0f,
                1.0f, 1.0f,
                AGO_gExtraFloatParameter,
                IntParam);
        }
    }
    break;
    case 1201:
        AGO_vCreatePart(0x13, (struct MTH3D_tdstVector_ *)Pos, NULL, 0.5f, parameter, parameter, hVisualMaterial);
        break;
    case 1202:
        CreateType1202AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 1203:
        CreateType1203AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 1204:
        CreateType1204AGO(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 1205:
        SND_fn_vSetNearestMicro((int)parameter);
        break;
    case 1242:
        break;
    case 2021:
        FUN_004a1580(p_stPosition, p_stDirection, hVisualMaterial, parameter);
        break;
    case 2022:
    {
        struct AGO_Part_ *p;
        unsigned int Limit;
        unsigned int i;
        Limit = (unsigned int)Direction[0];
        g_AGO_AnimTimeScale = 10.0f;
        p = AGO_vCreatePart(AGO_STILL | AGO_TIMELIMITED | AGO_LOOPANIM, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 0.15f, FLOAT_RANGED_RANDOM(parameter, 2.0f * parameter), FLOAT_RANGED_RANDOM(parameter, 2.0f * parameter), hVisualMaterial);
        if (p)
        {
            p->Transparency = 50.0f;
            p->Channel = Limit;
        }
        for (i = 0; i < g_ulNumberOfAgos; i++)
        {
            {
                struct AGO_Part_ *q = &g_AGO[i];
                if (q->Channel == Limit)
                {
                    g_AGO[i].a3_fPosition[0] = Pos[0];
                    g_AGO[i].a3_fPosition[1] = Pos[1];
                    g_AGO[i].a3_fPosition[2] = Pos[2];
                }
            }
        }
    }
    break;
    case 2023:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        struct AGO2_Part_ * p;
        unsigned int can;
        can = (unsigned int)p_stDirection->xX;
        p_stDirection->xX = 500.0f;
        p_stDirection->xY = 1.0f;
        p_stDirection->xZ = 10.0f;
        AGO_gExtraParameter1[0] = FLOAT_RANGED_RANDOM(0.4f, 0.4f);
        AGO_gExtraParameter1[1] = 1.0f;
        AGO2_vClearParticlesOfThatTypeWithChannel(15, can);
        p = AGO2_vCreatePart(15, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, AGO_gExtraParameter1[0], AGO_gExtraParameter1[1], AGO_gExtraParameter1[2], NULL, (unsigned int)p_stDirection->xX);
        if (p)
        {
            p->Channel = can;
        }
    }
    break;
    case 2024:
    {
        int FUN_00401100(unsigned long, float *, void *, float, float);

        FUN_00401100((unsigned long)parameter, Pos, hVisualMaterial, p_stDirection->xY, p_stDirection->xX);
    }
    break;
    case 2025:
        AGO_vCreatePart(0x19 | 0xF000, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 1.0f, parameter, parameter, hVisualMaterial);
        break;
    case 2026:
        AGO_vCreatePart(0x20 | 0xF000, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 1.0f, 0.3f, 0.3f, hVisualMaterial);
        break;
    case 2027:
        break;
    case 2028:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        struct AGO2_Part_ * p;
        unsigned int can;
        can = (unsigned int)p_stDirection->xX;
        p_stDirection->xX = 500.0f;
        p_stDirection->xY = 1.0f;
        p_stDirection->xZ = 10.0f;
        AGO_gExtraParameter1[0] = FLOAT_RANGED_RANDOM(0.4f, 0.4f);
        AGO_gExtraParameter1[1] = 1.0f;
        AGO2_vClearParticlesOfThatTypeWithChannel(16, can);
        p = AGO2_vCreatePart(16, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, AGO_gExtraParameter1[0], AGO_gExtraParameter1[1], AGO_gExtraParameter1[2], NULL, (unsigned int)p_stDirection->xX);
        if (p)
        {
            p->Channel = can;
        }
    }
    break;
    case 2029:
    {
        struct MTH3D_tdstVector_ V1, V2;
        float R1, R2;
        float DIST;
        float SPEED;
        AGO_Define_OrthogonalVectors((struct MTH3D_tdstVector_ *)Direction, &V1, &V2);
        R1 = FLOAT_RANGED_RANDOM(-10.0f, 10.0f);
        R2 = FLOAT_RANGED_RANDOM(-10.0f, 10.0f);
        DIST = FLOAT_RANGED_RANDOM(5.0f, 20.0f);
        SPEED = FLOAT_RANGED_RANDOM(200.0f, 1000.0f);
        Pos[0] += R1 * V1.xX + R2 * V2.xX + DIST * Direction[0];
        Pos[1] += R1 * V1.xY + R2 * V2.xY + DIST * Direction[1];
        Pos[2] += R1 * V1.xZ + R2 * V2.xZ + DIST * Direction[2];
        Direction[0] *= SPEED;
        Direction[1] *= SPEED;
        Direction[2] *= SPEED;
        parameter *= FLOAT_RANGED_RANDOM(0.2f, 0.4f);
        AGO_vCreatePart(AGO_MOVING | AGO_SHADE_MEGAFAST | AGO_ZELDA, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 1.0f, parameter, parameter, hVisualMaterial);
    }
    break;
    case 2030:
    {
        struct AGO_Part_ *p;
        float fNorm;
        float b = 1.5f;
        float a = 0.2f;
        float c = 2.0f;
        fNorm = Direction[0] * Direction[0] + Direction[1] * Direction[1];
        if (fNorm > 0.0f)
        {
            fNorm = -1.0f / MTH_M_xSqrt(fNorm);
            Direction[0] *= fNorm;
            Direction[1] *= fNorm;
            Direction[2] = 0.0f;
            p = AGO_vCreatePart(AGO_STILL | AGO_ORIENTEDXYPLAN | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, c, a, b, hVisualMaterial);
            if (p)
            {
                p->Transparency = 255.0f;
            }
        }
    }
    break;
    case 2031:
    {
        float scale;
        unsigned int i;
        for (i = 0; i < 12; i++)
        {
            Direction[0] = 2.0f * MTH_M_xCos(0.52333337f * i);
            Direction[1] = 2.0f * MTH_M_xSin(0.52333337f * i);
            Direction[2] = FLOAT_RANGED_RANDOM(0.25f, 0.5f);
            scale = FLOAT_RANGED_RANDOM(0.5f, 1.0f);
            g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(0.5f, 2.0f);
            AGO_vCreatePart(AGO_MOVING | 0x80000000 | AGO_SCALING_MEGASLOW | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 2.0f, scale, scale, hVisualMaterial);
        }
        g_AGO_AnimTimeScale = 1.0f;
        AGO_vCreatePart(AGO_STILL | 0x80000000 | AGO_SCALING_MEGASLOW | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 2.0f, 1.0f, 1.0f, hVisualMaterial);
    }
    break;
    case 2032:
        break;
    case 2033:
        break;
    case 2034:
        break;
    case 2900:
        if (parameter == 1.0f)
        {
            g_pHeatSFXMaterial = (int)hVisualMaterial;
        }
        else
        {
            g_pHeatSFXMaterial = 0;
        }
        break;
    case 2901:
        break;
    case 2902:
        break;
    case 3000:
        AGO_g_VisualMaterialForAuras = (int)hVisualMaterial;
        AGO_g_SuperObjectForAuras = AGO_g_SuperObjectForAGOs;
        break;
    case 3001:
    {
        struct AGO_V4D_ NPosition, NDirection;
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        NPosition.xX = p_stPosition->xX;
        NPosition.xY = p_stPosition->xY;
        NPosition.xZ = p_stPosition->xZ;
        NPosition.xW = 1.0f;
        NDirection.xX = p_stDirection->xX;
        NDirection.xY = p_stDirection->xY;
        NDirection.xZ = p_stDirection->xZ;
        NDirection.xW = 1.0f;
        if (parameter == 0.0f)
        {
            AGO2_vClearParticlesOfThatType(2);
            break;
        }
        AGO2_vCreatePart(2, &NPosition, &NDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, 0.0f, 0.0f, 0.0f, 0.0f, NULL, (unsigned int)parameter);
    }
    break;
    case 3002:
        g_AGO_PloufMaterial = (int)hVisualMaterial;
        break;
    case 3003:
    {
        static struct AGO_V4D_ Pos;
        static struct AGO_V4D_ Dest;
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        g_bForceWhiteFog = 1;
        Pos.xX = p_stPosition->xX;
        Pos.xY = p_stPosition->xY;
        Pos.xZ = p_stPosition->xZ;
        Dest.xX = p_stDirection->xX;
        Dest.xY = p_stDirection->xY;
        Dest.xZ = p_stDirection->xZ;
        AGO2_vCreatePart(3, &Pos, &Dest, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, 0.0f, 0.0f, 0.0f, 0.0f, NULL, 0);
    }
    break;
    case 3004:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        AGO2_vCreatePart(4, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, 0.0f, 0.0f, 0.0f, 0.0f, NULL, (unsigned int)parameter);
    }
    break;
    case 3005:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        AGO2_vCreatePart(5, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, 0.0f, 0.0f, 0.0f, 0.0f, NULL, (unsigned int)parameter);
    }
    break;
    case 3006:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        if (parameter == 0.0f)
        {
            AGO2_vClearParticlesOfThatType(6);
            break;
        }
        AGO2_vCreatePart(6, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, 0.0f, 0.0f, 0.0f, 0.0f, NULL, (unsigned int)parameter);
    }
    break;
    case 3007:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        if (parameter == 0.0f)
        {
            AGO2_vClearParticlesOfThatType(7);
            break;
        }
        AGO2_vCreatePart(7, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, 0.0f, 0.0f, 0.0f, 0.0f, NULL, (unsigned int)parameter);
    }
    break;
    case 3100:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        AGO2_vCreatePart(10, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, 0.0f, 0.0f, 0.0f, NULL, 1);
    }
    break;
    case 3101:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        AGO2_vCreatePart(13, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, 0.0f, 0.0f, 0.0f, NULL, 1);
    }
    break;
    case 3102:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        unsigned int can;
        if (AGO_bPrevAGOWasExtraParam)
        {
            p_stPosition->xZ += 3.0f;
            p_stDirection->xX = 100.0f;
            p_stDirection->xY = 2.5f;
            p_stDirection->xZ = 15.0f;
            AGO_gExtraParameter1[0] = 2.0f;
            AGO_gExtraParameter1[1] = 1.5f;
            p_stPosition->xZ += 1.0f;
            p_stDirection->xX = 4000.0f;
            p_stDirection->xY = 1.01f;
            p_stDirection->xZ = 15.0f;
            AGO_gExtraParameter1[0] = 255.0f;
            AGO_gExtraParameter1[1] = 255.0f;
            AGO_gExtraParameter1[2] = 5.0f;
            if (!AGO2_bIsTypeAlreadyExists(15))
            {
                can = (unsigned int)p_stDirection->xX;
                AGO2_vCreatePart(15, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, 1.2f, AGO_gExtraParameter1[0], AGO_gExtraParameter1[1], AGO_gExtraParameter1[2], NULL, can);
            }
        }
    }
    break;
    case 3450:
        if (AGO_bPrevAGOWasExtraParam)
        {
            AGO_vCreatePart(AGO_STILL | AGO_SHADE_TWOFRAMES, (struct MTH3D_tdstVector_ *)Pos, NULL, 2.0f, parameter, parameter, hVisualMaterial);
        }
        break;
    case 3400:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        if (AGO_bPrevAGOWasExtraParam)
        {
            AGO2_vCreatePart(15, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, AGO_gExtraParameter1[0], AGO_gExtraParameter1[1], AGO_gExtraParameter1[2], NULL, (unsigned int)p_stDirection->xX);
        }
    }
    break;
    case 3500:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        if (AGO_bPrevAGOWasExtraParam)
        {
            if (AGO_gExtraMaterial != (int)hVisualMaterial)
                AGO_vCreatePart(AGO_STILL | AGO_TIMELIMITED, p_stPosition, NULL, 2.0f, 1.5f * parameter, 1.5f * parameter, (void *)AGO_gExtraMaterial);
            AGO2_vCreatePart(14, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, AGO_gExtraParameter1[0], AGO_gExtraParameter1[1], AGO_gExtraParameter1[2], NULL, (unsigned int)p_stDirection->xX);
        }
    }
    break;
    case 3200:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        AGO2_vCreatePart(11, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, 0.0f, 0.0f, 0.0f, NULL, 1);
    }
    break;
    case 3201:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        AGO2_vCreatePart(12, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, 0.0f, 0.0f, 0.0f, NULL, 1);
    }
    break;
    case 3008:
        break;
    case 3009:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        AGO2_vCreatePart(8, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, (void *)AGO_gExtraMaterial, 0.0f, 0.0f, 0.0f, 0.0f, NULL, 10);
    }
    break;
    case 3010:
        break;
    case 3014:
    {
        float Color[4];
        Color[0] = p_stDirection->xX;
        Color[1] = p_stDirection->xY;
        Color[2] = p_stDirection->xZ;
        Color[3] = 0.0f;
        TestAddAGOLight(NULL, p_stPosition, (struct GEO_tdstColor_ *)Color, parameter);
    }
    break;
    case 3015:
    {
        float Color[4];
        Color[0] = 50.0f;
        Color[1] = 120.0f;
        Color[2] = 255.0f;
        Color[3] = 0.0f;
        TestAddAGOLight(NULL, p_stPosition, (struct GEO_tdstColor_ *)Color, 500.0f);
    }
    break;
    case 3016:
    {
        float Color[4];
        Color[0] = 0.0f;
        Color[1] = 255.0f;
        Color[2] = 0.0f;
        Color[3] = 0.0f;
        TestAddAGOLight(NULL, p_stPosition, (struct GEO_tdstColor_ *)Color, 500.0f);
    }
    break;
    case 3017:
    {
        float Color[4];
        Color[0] = 0.0f;
        Color[1] = 127.0f;
        Color[2] = 255.0f;
        Color[3] = 0.0f;
        TestAddAGOLight(NULL, p_stPosition, (struct GEO_tdstColor_ *)Color, 500.0f);
    }
    break;
    case 3018:
    {
        float Color[4];
        Color[0] = 0.0f;
        Color[1] = 255.0f;
        Color[2] = 255.0f;
        Color[3] = 0.0f;
        TestAddAGOLight(NULL, p_stPosition, (struct GEO_tdstColor_ *)Color, 500.0f);
    }
    break;
    case 3019:
    {
        float Color[4];
        Color[0] = 0.0f;
        Color[1] = 0.0f;
        Color[2] = 255.0f;
        Color[3] = 0.0f;
        TestAddAGOLight(NULL, p_stPosition, (struct GEO_tdstColor_ *)Color, 500.0f);
    }
    break;
    case 3020:
        break;
    case 3030:
        break;
    case 3031:
    {
        struct AGO_Part_ *p;
        float fNorm;
        fNorm = p_stDirection->xX * p_stDirection->xX + p_stDirection->xY * p_stDirection->xY + p_stDirection->xZ * p_stDirection->xZ;
        if (!(fNorm <= 0.001f))
        {
            fNorm = 1.0f / MTH_M_xSqrt(fNorm);
            p_stDirection->xX *= fNorm; p_stDirection->xY *= fNorm; p_stDirection->xZ *= fNorm;
            Copy_a3f_Array(Direction, p_stDirection);
            p = AGO_vCreatePart(AGO_STILL | 0x90000000 | 0xF000, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, AGO_gExtraFloatParameter, parameter, parameter, hVisualMaterial);
            if (p)
                p->Transparency = AGO_gExtraParameter1[0];
        }
    }
    break;
    case 3251:
        break;
    case 3252:
    {
        float fNorm;
        fNorm = p_stDirection->xX * p_stDirection->xX + p_stDirection->xY * p_stDirection->xY + p_stDirection->xZ * p_stDirection->xZ;
        if (!(fNorm <= 0.001f))
        {
            fNorm = 1.0f / MTH_M_xSqrt(fNorm);
            p_stDirection->xX *= fNorm; p_stDirection->xY *= fNorm; p_stDirection->xZ *= fNorm;
            Copy_a3f_Array(Direction, p_stDirection);
            AGO_vCreatePart(AGO_STILL | AGO_ORTHOPLAN | AGO_SCALING_SLOW | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, parameter, 0.01f, 0.01f, hVisualMaterial);
        }
    }
    break;
    case 3299:
        break;
    case 3300:
        AGO_g_BigRainMaterial = (int)hVisualMaterial;
        break;
    case 3301:
    {
        struct AGO_V4D_ NPosition, NDirection;
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        NPosition.xX = p_stPosition->xX;
        NPosition.xY = p_stPosition->xY;
        NPosition.xZ = p_stPosition->xZ;
        NPosition.xW = 1.0f;
        NDirection.xX = p_stDirection->xX;
        NDirection.xY = p_stDirection->xY;
        NDirection.xZ = p_stDirection->xZ;
        NDirection.xW = 1.0f;
        if (parameter == 0.0f)
        {
            AGO2_vClearParticlesOfThatType(19);
            break;
        }
        AGO2_vCreatePart(19, &NPosition, &NDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, 0.0f, 0.0f, 0.0f, 0.0f, NULL, (unsigned int)parameter);
    }
    break;
    case 4000:
        LUM_vInit();
        break;
    case 4001:
        LUM_vAddLum(Pos, hVisualMaterial, parameter);
        break;
    case 4002:
        LUM_TestPosition(Pos);
        break;
    case 4003:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        AGO2_vCreatePart(17, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, 0.0f, 0.0f, 0.0f, NULL, 20);
    }
    break;
    case 4010:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        AGO2_vCreatePart(18, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, 0.0f, 0.0f, 0.0f, NULL, 0);
    }
    break;
    case 4011:
    {
        struct AGO_V4D_ Vector1, Vector2, Vector3, Vector4;
        AGO2_vCreatePart(18, (struct AGO_V4D_ *)p_stPosition, (struct AGO_V4D_ *)p_stDirection, &Vector1, &Vector2, &Vector3, &Vector4, hVisualMaterial, NULL, parameter, 1.0f, 0.0f, 0.0f, NULL, 0);
    }
    break;
    case 4012:
        AGO_vCreatePart(AGO_STILL | 0xF000, (struct MTH3D_tdstVector_ *)Pos, NULL, 1.0f, parameter, parameter, hVisualMaterial);
        break;
    case 4500:
        break;
    case 4600:
        break;
    case 4601:
        break;
    case 4602:
        GLI_fn_vDoCompleteFadeOut(10);
        break;
    case 4603:
    {
        int FUN_00401100(struct MTH3D_tdstVector_ *, void *, long);

        FUN_00401100((struct MTH3D_tdstVector_ *)Pos, hVisualMaterial, (long)parameter);
    }
    break;
    case 4604:
        g_AGO_PloufMaterial = (int)hVisualMaterial;
        g_ffFrameTime = AGO_fGetTimeInSeconds();
        if (g_fNextPlouf == 0.0f)
            g_fNextPlouf = g_ffFrameTime;
        if (g_fNextPlouf > g_ffFrameTime)
            return;
        g_fNextPlouf = g_ffFrameTime + 0.2f;
        if (Direction[0] > 300.0f)
            Direction[0] = 250.0f;
        if (g_DoSmallPlouf)
        {
            AGO_vCreatePart(AGO_STILL | AGO_XYPLAN | AGO_SCALING_SLOW | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, Direction[0], Direction[2], Direction[2], hVisualMaterial);
        }
        else
        {
            AGO_vCreatePart(AGO_STILL | AGO_XYPLAN | AGO_SCALING_SLOW | AGO_SHADE_SLOW, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, Direction[0], Direction[2], Direction[2], hVisualMaterial);
        }
        break;
    case 5000:
        break;
    default:
        AGO_vCreatePart(AGO_STILL | AGO_TIMELIMITED | AGO_LOOPANIM, (struct MTH3D_tdstVector_ *)Pos, NULL, 2.0f, 1.0f, 1.0f, hVisualMaterial);
        break;
    case 4605:
    {
        int j;
        for (j = 0; j < 3; j++)
        {
            Direction[0] = FLOAT_RANGED_RANDOM(-p_stDirection->xZ, p_stDirection->xZ);
            Direction[1] = FLOAT_RANGED_RANDOM(-p_stDirection->xZ, p_stDirection->xZ);
            Direction[2] = FLOAT_RANGED_RANDOM(1.2f *p_stDirection->xZ, 1.8f *p_stDirection->xZ);
            AGO_vCreatePart(AGO_FALLING | AGO_SHADE_FAST, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 1.0f, 0.5f *p_stDirection->xX, 0.5f *p_stDirection->xY, hVisualMaterial);
        }
    }
    break;
    case 4606:
        GLI_vAddLifeBars(88.563f, 87.26f, Pos[2], Direction[0], Direction[1], Direction[2], hVisualMaterial, parameter);
        break;
    case 4607:
        for (i = 0; i < 5; i++)
        {
            float Pos1[3];
            Pos1[0] = Pos[0] + FLOAT_RANGED_RANDOM(0.0f, 1.0f) * (Direction[0] - Pos[0]);
            Pos1[1] = Pos[1] + FLOAT_RANGED_RANDOM(0.0f, 1.0f) * (Direction[1] - Pos[1]);
            Pos1[2] = Pos[2];
            AGO_vCreatePart(AGO_STILL | AGO_XYPLAN | AGO_SCALING_SLOW | AGO_SHADE_MEGAFAST, (struct MTH3D_tdstVector_ *)Pos1, NULL, 1.0f, 0.2f, 0.2f, hVisualMaterial);
        }
        break;
    case 4608:
    {
        struct MTH4D_tdstVector_ Normal;
        Normal.xX = AGO_gExtraParameter1[0];
        Normal.xY = AGO_gExtraParameter1[1];
        Normal.xZ = AGO_gExtraParameter1[2];
        Normal.xW = 0.0f;
        AGO_vCreateFootStep(Pos, Direction, Normal, hVisualMaterial);
    }
    break;
    case 5001:
        break;
    case 5002:
        break;
    case 5003:
        break;
    case 5004:
        break;
    case 5005:
        break;
    case 5006:
        break;
    case 5007:
        break;
    case 5008:
        break;
    case 5009:
        break;
    case 5010:
        break;
    case 5011:
        break;
    case 5012:
        break;
    case 5013:
        break;
    case 5606:
        GLI_vAddBigBossLifeBars(91.563f, 90.76f, Direction[0], Direction[1], Direction[2], hVisualMaterial, parameter);
        break;
    case 7000:
        CreateType1204AGO((struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, hVisualMaterial, parameter);
        break;
    case 7001:
        break;
    case 7002:
        break;
    case 7005:
        FUN_00499690(p_stPosition, parameter);
        break;
    case 7006:
        FUN_004996c0(p_stPosition, (int)p_stDirection->xX, parameter);
        break;
    case 7007:
        FUN_00499700(p_stPosition, p_stDirection);
        break;
    case 7008:
    {
        float fSizeX;
        float fSizeY;
        fSizeX = p_stDirection->xX + FLOAT_RANGED_RANDOM(-p_stDirection->xZ, p_stDirection->xZ);
        fSizeY = p_stDirection->xY + FLOAT_RANGED_RANDOM(-p_stDirection->xZ, p_stDirection->xZ);
        Direction[0] = FLOAT_RANGED_RANDOM(0.0f, parameter);
        AGO_vCreatePart(0xF021, (struct MTH3D_tdstVector_ *)Pos, (struct MTH3D_tdstVector_ *)Direction, 1.0f, fSizeX, fSizeY, hVisualMaterial);
    }
    break;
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

void AGO_vCreateFootStep(float* Pos, float* Direction, struct MTH4D_tdstVector_ Normal, void* hVisualMaterial)
{
    unsigned long i;
    unsigned long Mini;
    struct MTH4D_tdstVector_ Temp;
    struct tdstFootStep_* p;

    if (AGO_g_NbFootSteps == 100)
    {
        p = AGO_g_FootSteps;
        Mini = 0;
        for (i = 1; i < 100; i++)
            if (p[i].fAlpha < p[Mini].fAlpha)
                Mini = i;
        p = &AGO_g_FootSteps[Mini];
    }
    else
        p = &AGO_g_FootSteps[AGO_g_NbFootSteps++];

    p->Position.xX = Pos[0]; p->Position.xY = Pos[1]; p->Position.xZ = Pos[2]; p->Position.xW = 1.0f;
    p->Direction1.xX = Direction[0]; p->Direction1.xY = Direction[1]; p->Direction1.xZ = Direction[2]; p->Direction1.xW = 0.0f;

    AGO_vCrossProductVector4D(&p->Direction2, &p->Direction1, &Normal);
    AGO_vCrossProductVector4D(&Temp, &p->Direction2, &Normal);

    if (AGO_xDotProductVector4D(&Temp, &p->Direction1) > 0.0f)
    {
        p->Direction1.xX = Temp.xX;
        p->Direction1.xY = Temp.xY;
        p->Direction1.xZ = Temp.xZ;
    }
    else
    {
        p->Direction1.xX = -Temp.xX;
        p->Direction1.xY = -Temp.xY;
        p->Direction1.xZ = -Temp.xZ;
    }

    p->fAlpha = 1.0f;
    p->hVisualMaterial = hVisualMaterial;
}

void FUN_004a7f00(void)
{
    unsigned long i;
    float fDecrease;

    fDecrease = 0.01f * g_fTimeDifference;
    for (i = 0; i < AGO_g_NbFootSteps; i++)
    {
        if (AGO_g_FootSteps[i].fAlpha > 0.0f)
            AGO_g_FootSteps[i].fAlpha -= fDecrease;
    }
}

void FUN_004a7f50(struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    unsigned long i;

    for (i = 0; i < AGO_g_NbFootSteps; i++)
    {
        if (AGO_g_FootSteps[i].fAlpha > 0.0f)
        {
            GLI_vSetGlobalAlpha(255.0f * AGO_g_FootSteps[i].fAlpha);
            GLI_vDrawWorldOrthoPlanarSprite(&AGO_g_FootSteps[i].Position, AGO_g_FootSteps[i].hVisualMaterial, 0.75f, 0.75f, _p_stViewport, 1, &AGO_g_FootSteps[i].Direction2, &AGO_g_FootSteps[i].Direction1, 0);
        }
    }
    GLI_vSetGlobalAlpha(255.0f);
}
