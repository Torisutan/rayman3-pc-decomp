#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "IPT.h"
#include "ago.h"
#include "LDR/Specif/u_memory.h"
#include "LDR/Specif/u_string.h"
#include "GLI.h"
#include "GLI/Specif/PC_DrawObj.h"

#define COS(a) AGO2_g_pfCosTable[(int)((a) * 81.48733f) & 511]
#define FRAC(a) (float)(unsigned int)(a)
#define SIN(a) AGO2_g_pfCosTable[(128 - (int)((a) * -81.48733f)) & 511]

struct AGO2_WallExplosionPart_ {
    struct AGO_V4D_ Vertices[8];
    struct AGO_V4D_ Colors[8];
    float UVs[8][2];
    unsigned short Indices[36];
    unsigned int NbVertices;
    unsigned int NbIndices;
    unsigned int Flags;
};

struct AGO2_WallExplosion_ {
    int pMaterial;
    unsigned int NbExplosionParts;
    int pOriginalSPO;
    struct AGO2_WallExplosionPart_ Parts[15];
};

struct AGO2_FlowParticle_ {
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    float xTransparency;
    unsigned int Flags;
    unsigned int Pads[2];
    struct AGO_V4D_ PreviousPosition;
};

struct AGO2_BalloonPart_ {
    struct MTH3D_tdstVector_ CenterPosition;
    struct MTH3D_tdstVector_ Points[4];
    struct MTH3D_tdstVector_ RotationAngles;
    struct MTH3D_tdstVector_ Direction;
    float VertexUVs[2][2];
    float fTransparency;
    float fTransparencySpeed;
    unsigned int HasBeenDisplayed;
    float f_GSpeed;
};

struct AGO2_LeavesParticle_ {
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    struct AGO_V4D_ StillPosition;
    struct AGO_V4D_ V1;
    struct AGO_V4D_ V2;
    struct AGO_V4D_ UsedV1;
    struct AGO_V4D_ UsedV2;
    struct AGO_V4D_ Parameters;
    float xTransparency;
    unsigned int Flags;
    float Pads[2];
};

struct AGO2_RainParticle_ {
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    float xTransparency;
    unsigned int Flags;
    unsigned int Pads[2];
};

struct AGO2_BeeParticle_ {
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    float xTransparency;
    unsigned int Flags;
    int Pads[2];
    struct AGO_V4D_ PreviousPosition;
    struct AGO_V4D_ Parameters;
};

struct AGO2_MiniStruct_Sprite_ {
    struct AGO_V4D_ Position;
    float xTransparency;
    float xSize[2];
    unsigned int AnimTime;
    unsigned int ulType;
};

struct AGO2_Types_ {
    unsigned char (*pCreationFunction)(unsigned int, struct AGO2_Part_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, void*, void*, float, float, float, float, struct HIE_tdstSuperObject_*, unsigned int);
    void (*pStartDisplayFunction)(struct GLD_tdstViewportAttributes_*);
    void (*pDisplayFunction)(struct AGO2_Part_*);
    void (*pEndDisplayFunction)(struct GLD_tdstViewportAttributes_*);
    void (*pProcessFunction)(struct AGO2_Part_*);
    void (*pTransparencyFunction)(struct AGO2_Part_*);
    void (*pSizingFunction)(struct AGO2_Part_*);
};

struct AGO2_Types_ g_pAGO2Types[50];

unsigned int g_ulNumberOfAgos2 = 0;
unsigned char g_pAGO2TypesDisplayed[50];
struct AGO_V4D_ AGO_g_CameraDirectionForRain;
int g_AGO2_p_stViewport;
struct AGO_V4D_ AGO_g_BeeTargetPosition;
struct AGO2_Part_ g_pAGO2Parts[300];
float AGO2_g_pfCosTable[512];
struct AGO_V4D_ AGO_g_CameraCoordinatesForRain;

#define AGO2_M_vCrossProductVector(p_stDst, p_stA, p_stB) { (p_stDst)->xX = AGO2_xMulSubMul((p_stA)->xY, (p_stB)->xZ, (p_stA)->xZ, (p_stB)->xY); (p_stDst)->xY = AGO2_xMulSubMul((p_stA)->xZ, (p_stB)->xX, (p_stA)->xX, (p_stB)->xZ); (p_stDst)->xZ = AGO2_xMulSubMul((p_stA)->xX, (p_stB)->xY, (p_stA)->xY, (p_stB)->xX); }

#define AGO2_M_xRand FLOAT_RANGED_RANDOM

static __inline float AGO2_xSqrNorm(float xX, float xY, float xZ)
{
    float xSqr;
    MTH_SQR3_TO(xSqr, xX, xY, xZ);
    return xSqr;
}

static __inline float AGO2_xSqrNormVector(struct MTH3D_tdstVector_* p_stVector)
{
    return AGO2_xSqrNorm(p_stVector->xX, p_stVector->xY, p_stVector->xZ);
}

static __inline float AGO2_xSqrt(float xValue)
{
    float xResult;
    MTH_SQRT_TO(xResult, xValue);
    return xResult;
}

static __inline void AGO2_vNormalizeVector(struct MTH3D_tdstVector_* p_stVector)
{
    float xNorm = AGO2_xSqrt(AGO2_xSqrNorm(p_stVector->xX, p_stVector->xY, p_stVector->xZ));

    if (xNorm != 0.0f)
        MTH3D_M_vMulScalarVector(p_stVector, 1.0f / xNorm, p_stVector);
}

static __inline float AGO2_xDotProduct(float ax, float bx, float ay, float by, float az, float bz)
{
    float xResult;
    xResult = ax * bx + ay * by + az * bz;
    return xResult;
}

static __inline float AGO2_xDotVector(struct MTH3D_tdstVector_* p_stA, struct MTH3D_tdstVector_* p_stB)
{
    return AGO2_xDotProduct(p_stA->xX, p_stB->xX, p_stA->xY, p_stB->xY, p_stA->xZ, p_stB->xZ);
}

static __inline float AGO2_xMulSubMul(float xA, float xB, float xC, float xD)
{
    float xResult;
    xResult = xA * xB - xC * xD;
    return xResult;
}

static __inline void AGO2_vCylinderPoint(struct MTH3D_tdstVector_* pDst, struct MTH3D_tdstVector_* pBase, float c, struct MTH3D_tdstVector_* pV1, float s, struct MTH3D_tdstVector_* pV2)
{
    pDst->xX = pBase->xX + c * pV1->xX + s * pV2->xX;
    pDst->xY = pBase->xY + c * pV1->xY + s * pV2->xY;
    pDst->xZ = pBase->xZ + c * pV1->xZ + s * pV2->xZ;
}

static __inline void AGO2_vRotateIceVector(struct MTH3D_tdstVector_* pDst, struct MTH3D_tdstVector_* pSrc)
{
    float y = 0.5318607f * pSrc->xY + 0.84683186f * pSrc->xZ;
    float z = 0.84683186f * -pSrc->xY + 0.5318607f * pSrc->xZ;

    pDst->xX = -0.4441306f * pSrc->xX + -0.8959621f * z;
    pDst->xY = y;
    pDst->xZ = -0.8959621f * -pSrc->xX - -0.4441306f * z;
}

static __inline void AGO2_vAddToVector(struct AGO_V4D_* p_stVector, float xX, float xY, float xZ)
{
    p_stVector->xX = xX + p_stVector->xX;
    p_stVector->xY = xY + p_stVector->xY;
    p_stVector->xZ = xZ + p_stVector->xZ;
}

static __inline float AGO2_xSqrDistance(struct MTH3D_tdstVector_* p_stA, struct MTH3D_tdstVector_* p_stB)
{
    return AGO2_xSqrNorm(p_stA->xX - p_stB->xX, p_stA->xY - p_stB->xY, p_stA->xZ - p_stB->xZ);
}

static __inline float AGO2_xNorm3(float xX, float xY, float xZ)
{
    float xSqr;
    float xNorm;
    MTH_SQR3_TO(xSqr, xX, xY, xZ);
    MTH_SQRT_TO(xNorm, xSqr);
    return xNorm;
}

static __inline void AGO2_vNormalizeVector3(struct MTH3D_tdstVector_* p_stVector)
{
    float xNorm = AGO2_xNorm3(p_stVector->xX, p_stVector->xY, p_stVector->xZ);
    if (xNorm != 0.0f)
        MTH3D_M_vMulScalarVector(p_stVector, 1.0f / xNorm, p_stVector);
}

static __inline void AGO2_vNormalizeV4D(struct AGO_V4D_* p_stVector)
{
    float* d = (float*)p_stVector;
    float xNorm = AGO2_xNorm3(p_stVector->xX, p_stVector->xY, p_stVector->xZ);
    if (xNorm != 0.0f)
        MTH3D_M_vMulScalarVector(p_stVector, 1.0f / xNorm, p_stVector);
}

static __inline void AGO2_vCrossProductVector(struct MTH3D_tdstVector_* p_stDst, struct MTH3D_tdstVector_* p_stA, struct MTH3D_tdstVector_* p_stB)
{
    float* d = (float*)p_stDst;
    float* b = (float*)p_stB;
    AGO2_M_vCrossProductVector(p_stDst, p_stA, p_stB);
}

void FUN_004b2990(void)
{
    int i;
    float xAngle;

    xAngle = 0.0f;
    for (i = 0; i < 512; i++)
    {
        AGO2_g_pfCosTable[i] = (float)cos(xAngle);
        xAngle += 0.012271847f;
    }
}

void AGO2_vReInit(void)
{
    g_ulNumberOfAgos2 = 0;
    AGO2_MEM_Init();
    FUN_004b2990();
}

void AGO2_vFirstInitAndRegisterAGO2Types(void)
{
    memset(g_pAGO2Types, 0, sizeof(g_pAGO2Types));
    g_ulNumberOfAgos2 = 0;
    AGO2_vReInit();

    g_pAGO2Types[0].pStartDisplayFunction = NULL;
    g_pAGO2Types[0].pDisplayFunction = NULL;
    g_pAGO2Types[0].pEndDisplayFunction = NULL;
    g_pAGO2Types[0].pProcessFunction = NULL;
    g_pAGO2Types[0].pTransparencyFunction = NULL;
    g_pAGO2Types[0].pSizingFunction = NULL;
    g_pAGO2Types[0].pCreationFunction = NULL;

    g_pAGO2Types[1].pStartDisplayFunction = NULL;
    g_pAGO2Types[1].pDisplayFunction = AGO2_DisplayOrdinarySprite;
    g_pAGO2Types[1].pEndDisplayFunction = NULL;
    g_pAGO2Types[1].pProcessFunction = AGO2_ProcessSimpleParticleWithSpeedAndGravity;
    g_pAGO2Types[1].pTransparencyFunction = AGO2_FadeNormal;
    g_pAGO2Types[1].pSizingFunction = AGO2_ShrinkNormal;
    g_pAGO2Types[1].pCreationFunction = AGO2_CreateOrdinaryParticle;

    g_pAGO2Types[2].pStartDisplayFunction = GLI_v_StartDrawingRain;
    g_pAGO2Types[2].pDisplayFunction = AGO2_DisplayRainParticleSpriteGroup;
    g_pAGO2Types[2].pEndDisplayFunction = GLI_v_StopDrawingRain;
    g_pAGO2Types[2].pProcessFunction = AGO2_ProcessRainParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit;
    g_pAGO2Types[2].pTransparencyFunction = NULL;
    g_pAGO2Types[2].pSizingFunction = NULL;
    g_pAGO2Types[2].pCreationFunction = AGO2_CreateSerialCameraParticleRain;

    g_pAGO2Types[3].pStartDisplayFunction = NULL;
    g_pAGO2Types[3].pDisplayFunction = AGO2_DisplayLightning;
    g_pAGO2Types[3].pEndDisplayFunction = NULL;
    g_pAGO2Types[3].pProcessFunction = AGO2_ProcessLightning;
    g_pAGO2Types[3].pTransparencyFunction = NULL;
    g_pAGO2Types[3].pSizingFunction = NULL;
    g_pAGO2Types[3].pCreationFunction = AGO2_CreateLightning;

    g_pAGO2Types[4].pStartDisplayFunction = GLI_v_StartDrawingRain;
    g_pAGO2Types[4].pDisplayFunction = AGO2_DisplayFlow;
    g_pAGO2Types[4].pEndDisplayFunction = GLI_v_StopDrawingRain;
    g_pAGO2Types[4].pProcessFunction = AGO2_ProcessFlow;
    g_pAGO2Types[4].pTransparencyFunction = AGO2_FadeFlow;
    g_pAGO2Types[4].pSizingFunction = NULL;
    g_pAGO2Types[4].pCreationFunction = AGO2_CreateFlow;

    g_pAGO2Types[5].pStartDisplayFunction = GLI_v_StartDrawingRain;
    g_pAGO2Types[5].pDisplayFunction = AGO2_DisplayFlowMotionBlur;
    g_pAGO2Types[5].pEndDisplayFunction = GLI_v_StopDrawingRain;
    g_pAGO2Types[5].pProcessFunction = AGO2_ProcessFlow;
    g_pAGO2Types[5].pTransparencyFunction = AGO2_FadeFlow;
    g_pAGO2Types[5].pSizingFunction = NULL;
    g_pAGO2Types[5].pCreationFunction = AGO2_CreateFlow;

    g_pAGO2Types[6].pStartDisplayFunction = GLI_v_StartDrawingRain;
    g_pAGO2Types[6].pDisplayFunction = AGO2_DisplayFlow;
    g_pAGO2Types[6].pEndDisplayFunction = GLI_v_StopDrawingRain;
    g_pAGO2Types[6].pProcessFunction = AGO2_ProcessSnowParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit;
    g_pAGO2Types[6].pTransparencyFunction = NULL;
    g_pAGO2Types[6].pSizingFunction = NULL;
    g_pAGO2Types[6].pCreationFunction = AGO2_CreateSerialCameraParticleSnow;

    g_pAGO2Types[7].pStartDisplayFunction = GLI_v_StartDrawingRain;
    g_pAGO2Types[7].pDisplayFunction = AGO2_DisplayLeaves;
    g_pAGO2Types[7].pEndDisplayFunction = GLI_v_StopDrawingRain;
    g_pAGO2Types[7].pProcessFunction = AGO2_ProcessLeavesParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit;
    g_pAGO2Types[7].pTransparencyFunction = NULL;
    g_pAGO2Types[7].pSizingFunction = NULL;
    g_pAGO2Types[7].pCreationFunction = AGO2_CreateSerialCameraParticleLeaves;

    g_pAGO2Types[8].pStartDisplayFunction = NULL;
    g_pAGO2Types[8].pDisplayFunction = AGO2_DisplayBees;
    g_pAGO2Types[8].pEndDisplayFunction = NULL;
    g_pAGO2Types[8].pProcessFunction = AGO2_ProcessBees;
    g_pAGO2Types[8].pTransparencyFunction = NULL;
    g_pAGO2Types[8].pSizingFunction = NULL;
    g_pAGO2Types[8].pCreationFunction = AGO2_CreateBees;

    g_pAGO2Types[9].pStartDisplayFunction = GLI_v_StartDrawingRain;
    g_pAGO2Types[9].pDisplayFunction = AGO2_DisplayFlow;
    g_pAGO2Types[9].pEndDisplayFunction = GLI_v_StopDrawingRain;
    g_pAGO2Types[9].pProcessFunction = AGO2_ProcessFire;
    g_pAGO2Types[9].pTransparencyFunction = AGO2_FadeFire;
    g_pAGO2Types[9].pSizingFunction = AGO2_ShrinkFire;
    g_pAGO2Types[9].pCreationFunction = AGO2_CreateFire;

    g_pAGO2Types[10].pStartDisplayFunction = NULL;
    g_pAGO2Types[10].pDisplayFunction = AGO2_DisplayFireWall;
    g_pAGO2Types[10].pEndDisplayFunction = NULL;
    g_pAGO2Types[10].pProcessFunction = AGO2_ProcessEmpty;
    g_pAGO2Types[10].pTransparencyFunction = NULL;
    g_pAGO2Types[10].pSizingFunction = NULL;
    g_pAGO2Types[10].pCreationFunction = AGO2_CreateFireWall;

    g_pAGO2Types[11].pStartDisplayFunction = NULL;
    g_pAGO2Types[11].pDisplayFunction = AGO2_DisplayFFRing;
    g_pAGO2Types[11].pEndDisplayFunction = NULL;
    g_pAGO2Types[11].pProcessFunction = AGO2_ProcessEmpty;
    g_pAGO2Types[11].pTransparencyFunction = NULL;
    g_pAGO2Types[11].pSizingFunction = NULL;
    g_pAGO2Types[11].pCreationFunction = AGO2_CreateFFRing;

    g_pAGO2Types[12].pStartDisplayFunction = NULL;
    g_pAGO2Types[12].pDisplayFunction = AGO2_DisplayFFWhirl;
    g_pAGO2Types[12].pEndDisplayFunction = NULL;
    g_pAGO2Types[12].pProcessFunction = AGO2_ProcessEmpty;
    g_pAGO2Types[12].pTransparencyFunction = NULL;
    g_pAGO2Types[12].pSizingFunction = NULL;
    g_pAGO2Types[12].pCreationFunction = AGO2_CreateFFRing;

    g_pAGO2Types[13].pStartDisplayFunction = NULL;
    g_pAGO2Types[13].pDisplayFunction = AGO2_DisplayFireWall2;
    g_pAGO2Types[13].pEndDisplayFunction = NULL;
    g_pAGO2Types[13].pProcessFunction = AGO2_ProcessEmpty;
    g_pAGO2Types[13].pTransparencyFunction = NULL;
    g_pAGO2Types[13].pSizingFunction = NULL;
    g_pAGO2Types[13].pCreationFunction = AGO2_CreateFireWall;

    g_pAGO2Types[14].pStartDisplayFunction = NULL;
    g_pAGO2Types[14].pDisplayFunction = AGO2_DisplayBalloon;
    g_pAGO2Types[14].pEndDisplayFunction = NULL;
    g_pAGO2Types[14].pProcessFunction = AGO2_ProcessBalloon;
    g_pAGO2Types[14].pTransparencyFunction = NULL;
    g_pAGO2Types[14].pSizingFunction = NULL;
    g_pAGO2Types[14].pCreationFunction = AGO2_CreateBalloon;

    g_pAGO2Types[15].pStartDisplayFunction = NULL;
    g_pAGO2Types[15].pDisplayFunction = AGO2_DisplayForceField;
    g_pAGO2Types[15].pEndDisplayFunction = NULL;
    g_pAGO2Types[15].pProcessFunction = AGO2_ProcessForceField;
    g_pAGO2Types[15].pTransparencyFunction = NULL;
    g_pAGO2Types[15].pSizingFunction = NULL;
    g_pAGO2Types[15].pCreationFunction = AGO2_CreateForceField;

    g_pAGO2Types[16].pStartDisplayFunction = NULL;
    g_pAGO2Types[16].pDisplayFunction = AGO2_DisplayIce;
    g_pAGO2Types[16].pEndDisplayFunction = NULL;
    g_pAGO2Types[16].pProcessFunction = AGO2_ProcessIce;
    g_pAGO2Types[16].pTransparencyFunction = NULL;
    g_pAGO2Types[16].pSizingFunction = NULL;
    g_pAGO2Types[16].pCreationFunction = AGO2_CreateIce;

    g_pAGO2Types[17].pStartDisplayFunction = NULL;
    g_pAGO2Types[17].pDisplayFunction = AGO2_DisplayCylinder;
    g_pAGO2Types[17].pEndDisplayFunction = NULL;
    g_pAGO2Types[17].pProcessFunction = AGO2_ProcessDieAtOnce;
    g_pAGO2Types[17].pTransparencyFunction = NULL;
    g_pAGO2Types[17].pSizingFunction = NULL;
    g_pAGO2Types[17].pCreationFunction = AGO2_CreateCylinder;

    g_pAGO2Types[18].pStartDisplayFunction = NULL;
    g_pAGO2Types[18].pDisplayFunction = AGO2_DisplayAuraStorm;
    g_pAGO2Types[18].pEndDisplayFunction = NULL;
    g_pAGO2Types[18].pProcessFunction = AGO2_ProcessDieAtOnce;
    g_pAGO2Types[18].pTransparencyFunction = NULL;
    g_pAGO2Types[18].pSizingFunction = NULL;
    g_pAGO2Types[18].pCreationFunction = AGO2_CreateCylinder;

    g_pAGO2Types[19].pStartDisplayFunction = GLI_v_StartDrawingRain;
    g_pAGO2Types[19].pDisplayFunction = AGO2_DisplayRainParticleSpriteGroup;
    g_pAGO2Types[19].pEndDisplayFunction = GLI_v_StopDrawingRain;
    g_pAGO2Types[19].pProcessFunction = AGO2_ProcessRainNearCameraParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit;
    g_pAGO2Types[19].pTransparencyFunction = NULL;
    g_pAGO2Types[19].pSizingFunction = NULL;
    g_pAGO2Types[19].pCreationFunction = AGO2_CreateSerialCameraParticleRain;
}

struct AGO2_Part_ *AGO2_vCreatePart(unsigned int ulParticleType, struct AGO_V4D_ *Position, struct AGO_V4D_ *Direction, struct AGO_V4D_ *Vector1, struct AGO_V4D_ *Vector2, struct AGO_V4D_ *Vector3, struct AGO_V4D_ *Vector4, void *pMaterial1, void *pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_ *pLaunchingCharacter, unsigned int ParticleNumber)
{
    float *p2;
    float *p1;
    struct AGO2_Part_ *p;
    unsigned char (*pCreation)(unsigned int ulParticleType, struct AGO2_Part_ *p, struct AGO_V4D_ *Position, struct AGO_V4D_ *Direction, struct AGO_V4D_ *Vector1, struct AGO_V4D_ *Vector2, struct AGO_V4D_ *Vector3, struct AGO_V4D_ *Vector4, void *pMaterial1, void *pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_ *pLaunchingCharacter, unsigned int ParticleNumber);

    if (g_ulNumberOfAgos2 != 300 && ulParticleType < 50
        && g_pAGO2Types[ulParticleType].pDisplayFunction
        && g_pAGO2Types[ulParticleType].pProcessFunction
        && (pCreation = g_pAGO2Types[ulParticleType].pCreationFunction) != NULL)
    {
    p = &g_pAGO2Parts[g_ulNumberOfAgos2];
    memset(p, 0, sizeof(struct AGO2_Part_));
    p->ulType = 0;
    p->AnimTime = (long)g_ffFrameTime;
    p->fAnimTimeScale = 1.0f;
    p->ulBaseID = ulParticleType;
    p1 = (float *)&p->Position; p2 = (float *)Position;
    *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
    p1 = (float *)&p->Direction; p2 = (float *)Direction;
    *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
    p->pMaterial1 = (long)pMaterial1;
    p->pMaterial2 = (long)pMaterial2;
    p->pDisplayFnct = g_pAGO2Types[ulParticleType].pDisplayFunction;
    p->pProcessFnct = g_pAGO2Types[ulParticleType].pProcessFunction;
    p->pTransparencyFunction = g_pAGO2Types[ulParticleType].pTransparencyFunction;
    p->pSizingFunction = g_pAGO2Types[ulParticleType].pSizingFunction;
    p->pLauchingCharacter = pLaunchingCharacter;
    p->xTransparencySpeed = 100.0f;
    p->xShrinkingSpeed = 1.0f;
    p->xTransparency = 255.0f;
    p->xLimit = 0.0f;
    p->Channel = 0;

    if (pCreation(ulParticleType, p, Position, Direction, Vector1, Vector2, Vector3, Vector4, pMaterial1, pMaterial2, xParam1, xParam2, xParam3, xParam4, pLaunchingCharacter, ParticleNumber))
        g_ulNumberOfAgos2++;

    return p;
    }
    return NULL;
}

void AGO2_vDestroyAllParts(void)
{
    unsigned int Source;
    unsigned int NumToSkip;
    struct AGO2_Part_* psrc;
    struct AGO2_Part_* pdst;
    unsigned int Limit;

    Source = 0;
    NumToSkip = 0;
    Limit = g_ulNumberOfAgos2;
    pdst = g_pAGO2Parts;
    psrc = pdst;
    while (Source < Limit)
    {
        if (psrc->ulType & 1)
        {
            if (psrc->hGroup)
            {
                AGO2_MEM_FreeFromHandle(psrc->hGroup);
            }
            NumToSkip++;
        }
        else
        {
            if (psrc != pdst)
            {
                memcpy(pdst, psrc, sizeof(struct AGO2_Part_));
            }
            pdst++;
        }
        psrc++;
        Source++;
    }
    g_ulNumberOfAgos2 -= NumToSkip;
}

void AGO2_vProcessAllParts(void)
{
    unsigned int i;
    struct AGO2_Part_* p;

    AGO2_vDestroyAllParts();

    for (i = 0; i < g_ulNumberOfAgos2; i++)
    {
        p = &g_pAGO2Parts[i];

        if (p->pProcessFnct)
            p->pProcessFnct(p);

        if (p->pTransparencyFunction)
            p->pTransparencyFunction(p);

        if (p->pSizingFunction)
            p->pSizingFunction(p);
    }
}

void AGO2_vDisplayAllParts(struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    unsigned int i;
    unsigned int j;
    struct AGO2_Part_ *p;
    float xAlphaTemp;
    unsigned int BaseID;
    void *pCurrentMaterial;
    unsigned int NextMaterialIndex;
    unsigned int DisplayPending;
    unsigned int SkipThisOne;

    g_AGO2_p_stViewport = (int)_p_stViewport;
    xAlphaTemp = GLI_vGetGlobalAlpha();
    memset(g_pAGO2TypesDisplayed, 0, sizeof(g_pAGO2TypesDisplayed));
    for (i = 0; i < g_ulNumberOfAgos2; i++)
        g_pAGO2Parts[i].InternalHasBeenDisplayed = 0;
    while (1)
    {
        for (i = 0; i < g_ulNumberOfAgos2 && g_pAGO2TypesDisplayed[g_pAGO2Parts[i].ulBaseID] == 1; i++);
        if (i >= g_ulNumberOfAgos2)
            break;
        BaseID = g_pAGO2Parts[i].ulBaseID;
        g_pAGO2TypesDisplayed[BaseID] = 1;
        do
        {
            pCurrentMaterial = NULL;
            DisplayPending = 0;
            NextMaterialIndex = g_ulNumberOfAgos2;
            for (j = i; j < g_ulNumberOfAgos2; j++)
            {
                p = &g_pAGO2Parts[j];
                if (p->ulBaseID == BaseID && !p->InternalHasBeenDisplayed)
                {
                    SkipThisOne = 0;
                    if (!DisplayPending)
                    {
                        if (g_pAGO2Types[BaseID].pStartDisplayFunction)
                            g_pAGO2Types[BaseID].pStartDisplayFunction(_p_stViewport);
                        DisplayPending = 1;
                        pCurrentMaterial = (void *)p->pMaterial1;
                    }
                    else if ((void *)p->pMaterial1 != pCurrentMaterial)
                    {
                        NextMaterialIndex = j;
                        SkipThisOne = 1;
                    }
                    g_AGO_AnimTimeScale = p->fAnimTimeScale;
                    if (!SkipThisOne)
                    {
                        if (p->pDisplayFnct)
                            p->pDisplayFnct(p);
                        p->InternalHasBeenDisplayed = 1;
                    }
                }
            }
            if (DisplayPending && g_pAGO2Types[BaseID].pEndDisplayFunction)
                g_pAGO2Types[BaseID].pEndDisplayFunction(_p_stViewport);
        } while (NextMaterialIndex != g_ulNumberOfAgos2);
    }
    GLI_vEndWorldSprites();
    g_AGO_AnimTimeScale = 1.0f;
    GLI_vSetGlobalAlpha(xAlphaTemp);
}

struct AGO2_Part_* AGO2_bIsTypeAlreadyExists(unsigned int PartType)
{
    unsigned int i;
    i = 0;
    for (; i < g_ulNumberOfAgos2 && g_pAGO2Parts[i].ulBaseID != PartType; i++);
    if (i == g_ulNumberOfAgos2) return NULL;
    return &g_pAGO2Parts[i];
}

void AGO2_vClearParticlesOfThatType(unsigned int PartType)
{
    unsigned int i;
    for (i = 0; i < g_ulNumberOfAgos2; i++)
        if (g_pAGO2Parts[i].ulBaseID == PartType)
            g_pAGO2Parts[i].ulType |= 1;
}

void AGO2_vClearParticlesOfThatTypeWithChannel(unsigned int PartType, unsigned int Channel)
{
    unsigned int i;
    for (i = 0; i < g_ulNumberOfAgos2; i++)
        if (g_pAGO2Parts[i].ulBaseID == PartType && g_pAGO2Parts[i].Channel == Channel)
            g_pAGO2Parts[i].ulType |= 1;
}

void AGO2_DisplayOrdinarySprite(struct AGO2_Part_* p)
{
    GLI_vSetGlobalAlpha(p->xTransparency);
    if (GLI_vDrawWorldSpriteOpt((struct MTH3D_tdstVector_*)&p->Position, (struct GLI_tdstMaterial_*)p->pMaterial1, p->xSize[0], p->xSize[1], (struct GLD_tdstViewportAttributes_*)g_AGO2_p_stViewport, p->AnimTime))

        p->ulType |= 1;
}

unsigned char AGO2_CreateOrdinaryParticle(void)
{
    return 1;
}

void AGO2_ProcessSimpleParticleWithSpeedAndGravity(struct AGO2_Part_ *p)
{
    p->Direction.xZ -= g_fTimeDifference * 9.81f;
    p->Position.xX += MTH_M_xMul(p->Direction.xX, g_fTimeDifference);
    p->Position.xY += MTH_M_xMul(p->Direction.xY, g_fTimeDifference);
    p->Position.xZ += MTH_M_xMul(p->Direction.xZ, g_fTimeDifference);
}

void AGO2_FadeNormal(struct AGO2_Part_* p)
{
    p->xTransparency -= g_fTimeDifference * p->xTransparencySpeed;
    if (p->xTransparency < 0.0f)
    {
        p->xTransparency = 0.0f;
        p->ulType |= 1;
    }
    else if (p->xTransparency >= 255.0f)

        p->xTransparency = 255.0f;
}

void AGO2_ShrinkNormal(struct AGO2_Part_* p)
{
    p->xSize[0] -= g_fTimeDifference * p->xShrinkingSpeed;
    p->xSize[1] -= g_fTimeDifference * p->xShrinkingSpeed;
    if (p->xSize[0] <= 0.0f || p->xSize[1] <= 0.0f)

        p->ulType |= 1;
}

unsigned char AGO2_CreateFlow(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber)
{
    struct AGO2_FlowParticle_* pParticleArrayOrg;
    unsigned int i;
    struct AGO2_FlowParticle_* pParticleArray;

    p->GroupNumber = ParticleNumber;
    p->hGroup = AGO2_MEM_Alloc(ParticleNumber * sizeof(struct AGO2_FlowParticle_));
    if (p->hGroup == 0)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return 0;
    }
    pParticleArrayOrg = (struct AGO2_FlowParticle_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (pParticleArrayOrg == NULL)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return 0;
    }
    p->xTransparencySpeed = 100.0f;
    p->xSize[0] = 0.1f;
    p->xSize[1] = 0.1f;
    p->xShrinkingSpeed = 0.1f;
    pParticleArray = pParticleArrayOrg;
    for (i = 0; i < ParticleNumber; i++)
    {
        rand();
        rand();
        rand();
        pParticleArray->Position.xX = Position->xX;
        pParticleArray->Position.xY = Position->xY;
        pParticleArray->Position.xZ = Position->xZ;
        pParticleArray->xTransparency = 255.0f;
        pParticleArray->Direction.xX = Direction->xX + (FLOAT_RANGED_RANDOM(-5.0f, 5.0f));
        pParticleArray->Direction.xY = Direction->xY + (FLOAT_RANGED_RANDOM(-5.0f, 5.0f));
        pParticleArray->Direction.xZ = Direction->xZ + (FLOAT_RANGED_RANDOM(-6.5f, 25.5f));
        pParticleArray->Flags = 0;
        pParticleArray++;
    }
    return 1;
}

void AGO2_ProcessFlow(struct AGO2_Part_ *p)
{
    struct AGO2_FlowParticle_ *pParticleArray;
    unsigned int i;
    float LocalG;
    float TimeDiff;
    float fX;
    float fY;
    float fZ;

    if (!p->hGroup)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return;
    }
    pParticleArray = (struct AGO2_FlowParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!pParticleArray)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return;
    }
    TimeDiff = g_fTimeDifference;
    LocalG = TimeDiff * 19.62f;
    for (i = 0; i < p->GroupNumber; i++)
    {
        if (!(pParticleArray->Flags & 1))
        {
            pParticleArray->Direction.xZ -= LocalG;
            fX = MTH_M_xMul(pParticleArray->Direction.xX, TimeDiff);
            pParticleArray->PreviousPosition.xX = pParticleArray->Position.xX - fX;
            fY = MTH_M_xMul(pParticleArray->Direction.xY, TimeDiff);
            pParticleArray->PreviousPosition.xY = pParticleArray->Position.xY - fY;
            fZ = MTH_M_xMul(pParticleArray->Direction.xZ, TimeDiff);
            pParticleArray->PreviousPosition.xZ = pParticleArray->Position.xZ - fZ;
            pParticleArray->Position.xX += fX;
            pParticleArray->Position.xY += fY;
            pParticleArray->Position.xZ += fZ;
        }
        pParticleArray++;
    }
}

void AGO2_DisplayFlow(struct AGO2_Part_* p)
{
    struct AGO2_FlowParticle_* pParticleArray;

    if (p->hGroup)
    {
        pParticleArray = (struct AGO2_FlowParticle_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
        if (!pParticleArray)
        {
            printf("AGO2MEM DECONNE UN MAX !!!\n");
            return;
        }
        GLI_vDisplaySerialFlow((struct GLD_tdstViewportAttributes_*)g_AGO2_p_stViewport, pParticleArray, p->GroupNumber, (void*)p->pMaterial1, p->xSize[0], p->xSize[1]);
    }
}

void AGO2_DisplayFlowMotionBlur(struct AGO2_Part_* p)
{
    struct AGO2_FlowParticle_* pParticleArray;

    if (p->hGroup)
    {
        pParticleArray = (struct AGO2_FlowParticle_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
        if (!pParticleArray)
        {
            printf("AGO2MEM DECONNE UN MAX !!!\n");
            return;
        }
    }
}

void AGO2_FadeFlow(struct AGO2_Part_* p)
{
    struct AGO2_FlowParticle_* param0;
    unsigned int i;
    unsigned int OneIsAlive;
    float TimeDiffTrsp;

    if (!p->hGroup)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return;
    }
    param0 = (struct AGO2_FlowParticle_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!param0)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return;
    }
    OneIsAlive = 0;
    TimeDiffTrsp = g_fTimeDifference * p->xTransparencySpeed;
    for (i = 0; i < p->GroupNumber; i++)
    {
        if (!(param0->Flags & 1))
        {
            param0->xTransparency -= TimeDiffTrsp;
            if (param0->xTransparency < 0.0f)
            {
                param0->xTransparency = 0.0f;
                param0->Flags |= 1;
            }
            else
            {
                OneIsAlive = 1;
            }
        }
        param0++;
    }
    if (!OneIsAlive)
    {
        p->ulType |= 1;
    }
}

void AGO2_FadeFire(struct AGO2_Part_* p)
{
    struct AGO2_FlowParticle_* param0;
    unsigned int i;
    unsigned int OneIsAlive;
    float TimeDiffTrsp;

    if (!p->hGroup)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return;
    }
    param0 = (struct AGO2_FlowParticle_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!param0)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return;
    }
    OneIsAlive = 0;
    TimeDiffTrsp = g_fTimeDifference * p->xTransparencySpeed;
    for (i = 0; i < p->GroupNumber; i++)
    {
        if (!(param0->Flags & 1))
        {
            param0->xTransparency -= TimeDiffTrsp;
            if (param0->xTransparency < 0.0f)
            {
                param0->xTransparency = 0.0f;
                param0->Flags |= 1;
            }
            else
            {
                OneIsAlive = 1;
            }
        }
        param0++;
    }
    if (!OneIsAlive)
    {
        p->ulType |= 1;
    }
}

unsigned char AGO2_CreateLightning(unsigned int _unused, struct AGO2_Part_* p)
{
    p->xTransparencySpeed = 0.0f;
    p->xSize[0] = 2.5f;
    p->xSize[1] = 2.0f;
    p->xShrinkingSpeed = 0.0f;
    p->xTransparency = 255.0f;
    return 1;
}

void AGO2_ProcessLightning(void)
{
}

void AGO2_DisplayLightning(struct AGO2_Part_* p)
{
    struct AGO2_Part_* pPart;

    pPart = p;
    GLI_v_DisplayLightning((struct GLD_tdstViewportAttributes_*)g_AGO2_p_stViewport,
                            (struct MTH3D_tdstVector_*)&pPart->Position,
                            (struct MTH3D_tdstVector_*)&pPart->Direction,
                            pPart->pMaterial1, pPart->xSize[0]);
    pPart->ulType |= 1;
}

unsigned char AGO2_CreateSerialCameraParticleRain(unsigned int ulParticleType, struct AGO2_Part_ *p, struct AGO_V4D_ *Position, struct AGO_V4D_ *Direction, struct AGO_V4D_ *Vector1, struct AGO_V4D_ *Vector2, struct AGO_V4D_ *Vector3, struct AGO_V4D_ *Vector4, void *pMaterial1, void *pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_ *pLaunchingCharacter, unsigned int ParticleNumber)
{
    unsigned int i;
    float RandomValue;
    float RandomValueX;
    float RandomValueY;
    struct AGO2_RainParticle_ *pParticleArray;
    float *p1;
    float *p2;

    p1 = (float *)&AGO_g_CameraCoordinatesForRain; p2 = (float *)Position;
    *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
    p1 = (float *)&AGO_g_CameraDirectionForRain; p2 = (float *)Direction;
    *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
    if (AGO2_bIsTypeAlreadyExists(ulParticleType))
        return 0;
    p->GroupNumber = ParticleNumber;
    p->hGroup = AGO2_MEM_Alloc(ParticleNumber * sizeof(struct AGO2_RainParticle_));
    if (p->hGroup == 0)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return 0;
    }
    pParticleArray = (struct AGO2_RainParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (pParticleArray == NULL)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return 0;
    }
    p->xLimit = AGO_g_CameraCoordinatesForRain.xZ - 6.0f;
    p->xTransparencySpeed = 0.0f;
    p->xSize[0] = 0.15f;
    p->xSize[1] = 1.0f;
    p->xShrinkingSpeed = 0.0f;
    for (i = 0; i < ParticleNumber; i++)
    {
        RandomValue = AGO2_M_xRand(10.0f, 50.0f);
        RandomValueX = AGO2_M_xRand(-RandomValue, RandomValue);
        RandomValueY = AGO2_M_xRand(-RandomValue, RandomValue);
        pParticleArray[i].Position.xX = RandomValue * Direction->xX + Position->xX + RandomValueX;
        pParticleArray[i].Position.xY = RandomValue * Direction->xY + RandomValueY + Position->xY;
        pParticleArray[i].Position.xZ = RandomValue * Direction->xZ + Position->xZ + 15.0f;
        pParticleArray[i].xTransparency = 85.0f;
        pParticleArray[i].Direction.xX = AGO2_M_xRand(10.5f, 20.5f);
        pParticleArray[i].Direction.xY = AGO2_M_xRand(10.5f, 20.5f);
        pParticleArray[i].Direction.xZ = AGO2_M_xRand(-60.0f, -30.0f);
        pParticleArray[i].Flags = 0;
    }
    return 1;
}

void AGO2_ProcessRainParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit(struct AGO2_Part_ *p)
{
    struct AGO2_RainParticle_ *pParticleArray;
    unsigned int i;
    float LocalG;
    float TimeDiff;
    struct AGO_V4D_ v1;
    float xNorm;
    float RandomValue;
    float RandomValueX;
    float RandomValueY;
    float RandomValueZ;

    if (!p->hGroup)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return;
    }
    pParticleArray = (struct AGO2_RainParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!pParticleArray)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return;
    }
    TimeDiff = (g_fTimeDifference > 0.033333335f) ? 0.033333335f : g_fTimeDifference;
    LocalG = TimeDiff * 9.81f;
    for (i = 0; i < p->GroupNumber; pParticleArray++, i++)
    {
        if (pParticleArray->Flags & 1)
            continue;
        pParticleArray->Direction.xZ -= LocalG;
        pParticleArray->Position.xX += MTH_M_xMul(pParticleArray->Direction.xX, TimeDiff);
        pParticleArray->Position.xY += MTH_M_xMul(pParticleArray->Direction.xY, TimeDiff);
        pParticleArray->Position.xZ += MTH_M_xMul(pParticleArray->Direction.xZ, TimeDiff);
        v1.xX = pParticleArray->Position.xX - AGO_g_CameraCoordinatesForRain.xX;
        v1.xY = pParticleArray->Position.xY - AGO_g_CameraCoordinatesForRain.xY;
        v1.xZ = pParticleArray->Position.xZ - AGO_g_CameraCoordinatesForRain.xZ;
        xNorm = MTH3D_M_xInvNormVector((struct MTH3D_tdstVector_ *)&v1);
        v1.xX = xNorm * v1.xX;
        v1.xY = xNorm * v1.xY;
        v1.xZ = xNorm * v1.xZ;
        if (pParticleArray->Position.xZ < p->xLimit || MTH3D_M_xDotProductVector((struct MTH3D_tdstVector_ *)&v1, (struct MTH3D_tdstVector_ *)&AGO_g_CameraDirectionForRain) < 0.85f)
        {
            RandomValue = AGO2_M_xRand(10.0f, 100.0f);
            RandomValueX = AGO2_M_xRand(-RandomValue, RandomValue);
            RandomValueY = AGO2_M_xRand(-RandomValue, RandomValue);
            RandomValueZ = AGO2_M_xRand(-RandomValue, RandomValue);
            pParticleArray->Position.xX = RandomValue * AGO_g_CameraDirectionForRain.xX + AGO_g_CameraCoordinatesForRain.xX + RandomValueX;
            pParticleArray->Position.xY = RandomValue * AGO_g_CameraDirectionForRain.xY + AGO_g_CameraCoordinatesForRain.xY + RandomValueY;
            pParticleArray->Position.xZ = RandomValue * AGO_g_CameraDirectionForRain.xZ + AGO_g_CameraCoordinatesForRain.xZ + RandomValueZ;
            pParticleArray->xTransparency = 85.0f;
            pParticleArray->Direction.xX = AGO2_M_xRand(0.5f, 30.5f);
            pParticleArray->Direction.xY = AGO2_M_xRand(0.5f, 30.5f);
            pParticleArray->Direction.xZ = AGO2_M_xRand(-60.0f, -30.0f);
        }
    }
}

void AGO2_ProcessRainNearCameraParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit(struct AGO2_Part_ *p)
{
    struct AGO2_RainParticle_ *pParticleArray;
    unsigned int i;
    float LocalG;
    float TimeDiff;
    struct AGO_V4D_ v1;
    float xNorm;
    float RandomValue;
    float RandomValueX;
    float RandomValueY;
    float RandomValueZ;

    if (!p->hGroup)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return;
    }
    pParticleArray = (struct AGO2_RainParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!pParticleArray)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return;
    }
    TimeDiff = (g_fTimeDifference > 0.033333335f) ? 0.033333335f : g_fTimeDifference;
    LocalG = TimeDiff * 9.81f;
    for (i = 0; i < p->GroupNumber; pParticleArray++, i++)
    {
        if (pParticleArray->Flags & 1)
            continue;
        pParticleArray->Direction.xZ -= LocalG;
        pParticleArray->Position.xX += MTH_M_xMul(pParticleArray->Direction.xX, TimeDiff);
        pParticleArray->Position.xY += MTH_M_xMul(pParticleArray->Direction.xY, TimeDiff);
        pParticleArray->Position.xZ += MTH_M_xMul(pParticleArray->Direction.xZ, TimeDiff);
        v1.xX = pParticleArray->Position.xX - AGO_g_CameraCoordinatesForRain.xX;
        v1.xY = pParticleArray->Position.xY - AGO_g_CameraCoordinatesForRain.xY;
        v1.xZ = pParticleArray->Position.xZ - AGO_g_CameraCoordinatesForRain.xZ;
        xNorm = MTH3D_M_xInvNormVector((struct MTH3D_tdstVector_ *)&v1);
        v1.xX = xNorm * v1.xX;
        v1.xY = xNorm * v1.xY;
        v1.xZ = xNorm * v1.xZ;
        if (pParticleArray->Position.xZ < p->xLimit || MTH3D_M_xDotProductVector((struct MTH3D_tdstVector_ *)&v1, (struct MTH3D_tdstVector_ *)&AGO_g_CameraDirectionForRain) < 0.85f)
        {
            RandomValue = AGO2_M_xRand(3.0f, 50.0f);
            RandomValueX = AGO2_M_xRand(-RandomValue, RandomValue);
            RandomValueY = AGO2_M_xRand(-RandomValue, RandomValue);
            RandomValueZ = AGO2_M_xRand(-RandomValue, RandomValue);
            pParticleArray->Position.xX = RandomValue * AGO_g_CameraDirectionForRain.xX + AGO_g_CameraCoordinatesForRain.xX + RandomValueX;
            pParticleArray->Position.xY = RandomValue * AGO_g_CameraDirectionForRain.xY + AGO_g_CameraCoordinatesForRain.xY + RandomValueY;
            pParticleArray->Position.xZ = RandomValue * AGO_g_CameraDirectionForRain.xZ + AGO_g_CameraCoordinatesForRain.xZ + RandomValueZ;
            pParticleArray->xTransparency = 85.0f;
            pParticleArray->Direction.xX = AGO2_M_xRand(-1.5f, 1.5f);
            pParticleArray->Direction.xY = AGO2_M_xRand(-1.5f, 1.5f);
            pParticleArray->Direction.xZ = AGO2_M_xRand(-45.0f, -20.0f);
        }
    }
}

void AGO2_DisplayRainParticleSpriteGroup(struct AGO2_Part_* p)
{
    struct AGO2_RainParticle_* pParticleArray;

    if (p->hGroup)
    {
        pParticleArray = (struct AGO2_RainParticle_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
        if (!pParticleArray)
        {
            printf("AGO2MEM DECONNE UN MAX !!!\n");
            return;
        }
        if (p->GroupNumber)
            GLI_vDisplaySerialParticleRain((struct GLD_tdstViewportAttributes_*)g_AGO2_p_stViewport, pParticleArray, p->GroupNumber, (void*)p->pMaterial1, p->xSize[0], p->xSize[1]);
    }
}

unsigned char AGO2_CreateSerialCameraParticleSnow(unsigned int ulParticleType, struct AGO2_Part_ *p, struct AGO_V4D_ *Position, struct AGO_V4D_ *Direction, struct AGO_V4D_ *Vector1, struct AGO_V4D_ *Vector2, struct AGO_V4D_ *Vector3, struct AGO_V4D_ *Vector4, void *pMaterial1, void *pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_ *pLaunchingCharacter, unsigned int ParticleNumber)
{
    unsigned int i;
    float RandomValue;
    float RandomValueX;
    float RandomValueY;
    struct AGO2_RainParticle_ *pParticleArray;
    float *p1;
    float *p2;

    if (ParticleNumber > 200)
        ParticleNumber = 200;

    p1 = (float *)&AGO_g_CameraCoordinatesForRain; p2 = (float *)Position;
    *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
    p1 = (float *)&AGO_g_CameraDirectionForRain; p2 = (float *)Direction;
    *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
    if (AGO2_bIsTypeAlreadyExists(ulParticleType))
        return 0;
    p->GroupNumber = ParticleNumber;
    p->hGroup = AGO2_MEM_Alloc(ParticleNumber * sizeof(struct AGO2_RainParticle_));
    if (p->hGroup == 0)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return 0;
    }
    pParticleArray = (struct AGO2_RainParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (pParticleArray == NULL)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return 0;
    }
    p->xLimit = AGO_g_CameraCoordinatesForRain.xZ - 20.0f;
    p->xTransparencySpeed = 0.0f;
    p->xSize[0] = 0.15f;
    p->xSize[1] = 0.15f;
    p->xShrinkingSpeed = 0.0f;
    for (i = 0; i < ParticleNumber; i++)
    {
        RandomValue = AGO2_M_xRand(10.0f, 100.0f);
        RandomValueX = AGO2_M_xRand(-RandomValue, RandomValue);
        RandomValueY = AGO2_M_xRand(-RandomValue, RandomValue);
        pParticleArray[i].Pads[0] = (long)AGO2_M_xRand(0.2f, 1.2f);
        pParticleArray[i].Pads[1] = (long)AGO2_M_xRand(-10.0f, 10.0f);
        pParticleArray[i].Position.xX = RandomValue * Direction->xX + Position->xX + RandomValueX;
        pParticleArray[i].Position.xY = RandomValue * Direction->xY + Position->xY + RandomValueY;
        pParticleArray[i].Position.xZ = RandomValue * Direction->xZ + Position->xZ + 15.0f;
        pParticleArray[i].xTransparency = 150.0f;
        pParticleArray[i].Direction.xX = AGO2_M_xRand(-6.0f, 6.0f);
        pParticleArray[i].Direction.xY = AGO2_M_xRand(-6.0f, 6.0f);
        pParticleArray[i].Direction.xZ = AGO2_M_xRand(-15.0f, -2.0f);
        pParticleArray[i].Flags = 0;
    }
    return 1;
}

void AGO2_ProcessSnowParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit(struct AGO2_Part_ *p)
{
    struct AGO2_RainParticle_ *pParticleArray;
    unsigned int i;
    float LocalG;
    float TimeDiff;
    struct AGO_V4D_ v1;
    float xNorm;
    float RandomValue;
    float RandomValueX;
    float RandomValueY;
    float RandomValueZ;

    if (!p->hGroup)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return;
    }
    pParticleArray = (struct AGO2_RainParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!pParticleArray)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return;
    }
    TimeDiff = (g_fTimeDifference > 0.033333335f) ? 0.033333335f : g_fTimeDifference;
    LocalG = TimeDiff * 3.5f;
    p->xLimit = AGO_g_CameraCoordinatesForRain.xZ - 20.0f;
    for (i = p->GroupNumber; i != 0; pParticleArray++, i--)
    {
        if (pParticleArray->Flags & 1)
            continue;
        pParticleArray->Direction.xZ -= (float)pParticleArray->Pads[0] * LocalG;
        pParticleArray->Position.xX += MTH_M_xMul(pParticleArray->Direction.xX, TimeDiff);
        pParticleArray->Position.xY += MTH_M_xMul(pParticleArray->Direction.xY, TimeDiff);
        pParticleArray->Position.xZ += MTH_M_xMul(pParticleArray->Direction.xZ, TimeDiff);
        v1.xX = pParticleArray->Position.xX - AGO_g_CameraCoordinatesForRain.xX;
        v1.xY = pParticleArray->Position.xY - AGO_g_CameraCoordinatesForRain.xY;
        v1.xZ = pParticleArray->Position.xZ - AGO_g_CameraCoordinatesForRain.xZ;
        xNorm = MTH3D_M_xInvNormVector((struct MTH3D_tdstVector_ *)&v1);
        v1.xX = xNorm * v1.xX;
        v1.xY = xNorm * v1.xY;
        v1.xZ = xNorm * v1.xZ;
        if (pParticleArray->Position.xZ < p->xLimit || MTH3D_M_xDotProductVector((struct MTH3D_tdstVector_ *)&v1, (struct MTH3D_tdstVector_ *)&AGO_g_CameraDirectionForRain) < 0.8f)
        {
            RandomValue = AGO2_M_xRand(10.0f, 100.0f);
            RandomValueX = AGO2_M_xRand(-RandomValue, RandomValue);
            RandomValueY = AGO2_M_xRand(-RandomValue, RandomValue);
            RandomValueZ = AGO2_M_xRand(-RandomValue, RandomValue);
            pParticleArray->Pads[0] = (long)AGO2_M_xRand(0.2f, 1.2f);
            pParticleArray->Pads[1] = (long)AGO2_M_xRand(-10.0f, 10.0f);
            pParticleArray->Position.xX = RandomValue * AGO_g_CameraDirectionForRain.xX + AGO_g_CameraCoordinatesForRain.xX + RandomValueX;
            pParticleArray->Position.xY = RandomValue * AGO_g_CameraDirectionForRain.xY + AGO_g_CameraCoordinatesForRain.xY + RandomValueY;
            pParticleArray->Position.xZ = RandomValue * AGO_g_CameraDirectionForRain.xZ + AGO_g_CameraCoordinatesForRain.xZ + RandomValueZ;
            pParticleArray->xTransparency = 150.0f;
            pParticleArray->Direction.xX = AGO2_M_xRand(-6.0f, 6.0f);
            pParticleArray->Direction.xY = AGO2_M_xRand(-6.0f, 6.0f);
            pParticleArray->Direction.xZ = AGO2_M_xRand(-15.0f, -2.0f);
        }
    }
}

unsigned char AGO2_CreateSerialCameraParticleLeaves(unsigned int ulParticleType, struct AGO2_Part_ *p, struct AGO_V4D_ *Position, struct AGO_V4D_ *Direction, struct AGO_V4D_ *Vector1, struct AGO_V4D_ *Vector2, struct AGO_V4D_ *Vector3, struct AGO_V4D_ *Vector4, void *pMaterial1, void *pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_ *pLaunchingCharacter, unsigned int ParticleNumber)
{
    unsigned int i;
    float RandomValue;
    float RandomValueX;
    float RandomValueY;
    struct AGO2_LeavesParticle_ *pParticleArray;
    struct MTH3D_tdstVector_ V2;
    float *p1;
    float *p2;

    p1 = (float *)&AGO_g_CameraCoordinatesForRain; p2 = (float *)Position;
    *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
    p1 = (float *)&AGO_g_CameraDirectionForRain; p2 = (float *)Direction;
    *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
    if (AGO2_bIsTypeAlreadyExists(ulParticleType))
        return 0;
    p->GroupNumber = ParticleNumber;
    p->hGroup = AGO2_MEM_Alloc(ParticleNumber * sizeof(struct AGO2_LeavesParticle_));
    if (p->hGroup == 0)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return 0;
    }
    pParticleArray = (struct AGO2_LeavesParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (pParticleArray == NULL)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return 0;
    }
    p->xLimit = AGO_g_CameraCoordinatesForRain.xZ - 20.0f;
    p->xTransparencySpeed = 0.0f;
    p->xSize[0] = 0.5f;
    p->xSize[1] = 0.5f;
    p->xShrinkingSpeed = 0.0f;
    for (i = 0; i < ParticleNumber; i++)
    {
        RandomValue = AGO2_M_xRand(10.0f, 100.0f);
        RandomValueX = AGO2_M_xRand(-RandomValue, RandomValue);
        RandomValueY = AGO2_M_xRand(-RandomValue, RandomValue);
        pParticleArray[i].Pads[0] = AGO2_M_xRand(0.2f, 1.2f);
        pParticleArray[i].Pads[1] = AGO2_M_xRand(-10.0f, 10.0f);
        pParticleArray[i].Position.xX = RandomValue * Direction->xX + Position->xX + RandomValueX;
        pParticleArray[i].Position.xY = RandomValue * Direction->xY + Position->xY + RandomValueY;
        pParticleArray[i].Position.xZ = RandomValue * Direction->xZ + Position->xZ + 15.0f;
        pParticleArray[i].xTransparency = 150.0f;
        pParticleArray[i].Direction.xX = AGO2_M_xRand(-6.0f, 6.0f);
        pParticleArray[i].Direction.xY = AGO2_M_xRand(-6.0f, 6.0f);
        pParticleArray[i].Direction.xZ = AGO2_M_xRand(-30.0f, -15.0f);
        pParticleArray[i].Parameters.xX = AGO2_M_xRand(-2.0f, 2.0f);
        pParticleArray[i].Parameters.xY = AGO2_M_xRand(-2.0f, 2.0f);
        pParticleArray[i].Parameters.xZ = AGO2_M_xRand(-1.0f, 0.5f);
        pParticleArray[i].Parameters.xW = AGO2_M_xRand(0.01f, 1.0f);
        do
        {
            pParticleArray[i].V1.xX = AGO2_M_xRand(-1.0f, 1.0f);
            pParticleArray[i].V1.xY = AGO2_M_xRand(-1.0f, 1.0f);
            pParticleArray[i].V1.xZ = AGO2_M_xRand(-1.0f, 1.0f);
        } while (MTH3D_M_xSqrVector((struct MTH3D_tdstVector_ *)&pParticleArray[i].V1) <= 0.0001f);
        do
        {
            V2.xX = AGO2_M_xRand(-1.0f, 1.0f);
            V2.xY = AGO2_M_xRand(-1.0f, 1.0f);
            V2.xZ = AGO2_M_xRand(-1.0f, 1.0f);
        } while (MTH3D_M_xSqrVector(&V2) <= 0.01f);
        MTH3D_M_vNormalizeVector((struct MTH3D_tdstVector_ *)&pParticleArray[i].V1, (struct MTH3D_tdstVector_ *)&pParticleArray[i].V1);
        MTH3D_M_vNormalizeVector(&V2, &V2);
        MTH3D_M_vCrossProductVector((struct MTH3D_tdstVector_ *)&pParticleArray[i].V2, (struct MTH3D_tdstVector_ *)&pParticleArray[i].V1, &V2);
        MTH3D_M_vNormalizeVector((struct MTH3D_tdstVector_ *)&pParticleArray[i].V2, (struct MTH3D_tdstVector_ *)&pParticleArray[i].V2);
        pParticleArray[i].UsedV1 = pParticleArray[i].V1;
        pParticleArray[i].UsedV2 = pParticleArray[i].V2;
        pParticleArray[i].StillPosition.xX = pParticleArray[i].Position.xX;
        pParticleArray[i].StillPosition.xY = pParticleArray[i].Position.xY;
        pParticleArray[i].StillPosition.xZ = pParticleArray[i].Position.xZ;
        pParticleArray[i].Flags = 0;
    }
    return 1;
}

void AGO2_ProcessLeavesParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit(struct AGO2_Part_ *p)
{
    struct AGO2_LeavesParticle_ *pParticleArray;
    int i;
    float TimeDiff;
    struct AGO_V4D_ v1;
    float Dot1;
    float Dot2;
    struct MTH3D_tdstVector_ Norm;
    struct MTH3D_tdstVector_ Down;
    float cos1;
    float sin1;
    float xNorm;

    if (!p->hGroup)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return;
    }
    pParticleArray = (struct AGO2_LeavesParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!pParticleArray)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return;
    }
    TimeDiff = (g_fTimeDifference > 0.033333335f) ? 0.033333335f : g_fTimeDifference;
    for (i = p->GroupNumber; i != 0; pParticleArray++, i--)
    {
        if (pParticleArray->Flags & 1)
            continue;
        pParticleArray->Direction.xZ -= pParticleArray->Parameters.xW * TimeDiff * 3.5f;
        Down.xX = 0.0f;
        Down.xY = 0.0f;
        Down.xZ = -1.0f;
        MTH3D_M_vCrossProductVector(&Norm, (struct MTH3D_tdstVector_ *)&pParticleArray->UsedV1, (struct MTH3D_tdstVector_ *)&pParticleArray->UsedV2);
        MTH3D_M_vNormalizeVector(&Norm, &Norm);
        Dot1 = MTH3D_M_xDotProductVector(&Norm, &Down);
        Dot1 = Dot1 * Dot1;
        Dot2 = 1.0f - Dot1;
        Dot2 = Dot2 * Dot2;
        pParticleArray->StillPosition.xX += MTH_M_xMul3(pParticleArray->Direction.xX, Dot1, TimeDiff);
        pParticleArray->StillPosition.xY += MTH_M_xMul3(pParticleArray->Direction.xY, Dot1, TimeDiff);
        pParticleArray->StillPosition.xZ += MTH_M_xMul3(pParticleArray->Direction.xZ, Dot2, TimeDiff);
        pParticleArray->Pads[0] += 2.0f * TimeDiff;
        cos1 = (float)cos(pParticleArray->Pads[0]);
        sin1 = (float)sin(pParticleArray->Pads[0]);
        MTH3D_M_vSetVectorElements((struct MTH3D_tdstVector_ *)&pParticleArray->Position, sin1 * pParticleArray->Parameters.xX + pParticleArray->StillPosition.xX, cos1 * pParticleArray->Parameters.xX + pParticleArray->StillPosition.xY, pParticleArray->StillPosition.xZ);
        pParticleArray->UsedV1.xX = MTH_M_xMul(pParticleArray->V1.xX, sin1);
        pParticleArray->UsedV1.xY = MTH_M_xMul(pParticleArray->V1.xY, cos1);
        pParticleArray->UsedV1.xZ = MTH_M_xMul3(pParticleArray->V1.xZ, sin1, cos1);
        pParticleArray->UsedV2.xX = MTH_M_xMul(pParticleArray->V2.xX, sin1);
        pParticleArray->UsedV2.xY = MTH_M_xMul(pParticleArray->V2.xY, cos1);
        pParticleArray->UsedV2.xZ = MTH_M_xMul3(pParticleArray->V2.xZ, sin1, cos1);
        MTH3D_M_vNormalizeVector((struct MTH3D_tdstVector_ *)&pParticleArray->UsedV1, (struct MTH3D_tdstVector_ *)&pParticleArray->UsedV1);
        MTH3D_M_vNormalizeVector((struct MTH3D_tdstVector_ *)&pParticleArray->UsedV2, (struct MTH3D_tdstVector_ *)&pParticleArray->UsedV2);
        v1.xX = pParticleArray->Position.xX - AGO_g_CameraCoordinatesForRain.xX;
        v1.xY = pParticleArray->Position.xY - AGO_g_CameraCoordinatesForRain.xY;
        v1.xZ = pParticleArray->Position.xZ - AGO_g_CameraCoordinatesForRain.xZ;
        xNorm = MTH3D_M_xInvNormVector((struct MTH3D_tdstVector_ *)&v1);
        v1.xX = xNorm * v1.xX;
        v1.xY = xNorm * v1.xY;
        v1.xZ = xNorm * v1.xZ;
        if (pParticleArray->Position.xZ < p->xLimit || MTH3D_M_xDotProductVector((struct MTH3D_tdstVector_ *)&v1, (struct MTH3D_tdstVector_ *)&AGO_g_CameraDirectionForRain) < 0.8f)
        {
            float RandomValue;
            float RandomValueX;
            float RandomValueY;
            float RandomValueZ;
            struct MTH3D_tdstVector_ V2;

            RandomValue = AGO2_M_xRand(10.0f, 100.0f);
            RandomValueX = AGO2_M_xRand(-RandomValue, RandomValue);
            RandomValueY = AGO2_M_xRand(-RandomValue, RandomValue);
            RandomValueZ = AGO2_M_xRand(-RandomValue, RandomValue);
            pParticleArray->Pads[0] = AGO2_M_xRand(0.2f, 1.2f);
            pParticleArray->Pads[1] = AGO2_M_xRand(-10.0f, 10.0f);
            pParticleArray->Position.xX = RandomValue * AGO_g_CameraDirectionForRain.xX + AGO_g_CameraCoordinatesForRain.xX + RandomValueX;
            pParticleArray->Position.xY = RandomValue * AGO_g_CameraDirectionForRain.xY + AGO_g_CameraCoordinatesForRain.xY + RandomValueY;
            pParticleArray->Position.xZ = RandomValue * AGO_g_CameraDirectionForRain.xZ + AGO_g_CameraCoordinatesForRain.xZ + RandomValueZ;
            pParticleArray->xTransparency = 150.0f;
            pParticleArray->Direction.xX = AGO2_M_xRand(-6.0f, 6.0f);
            pParticleArray->Direction.xY = AGO2_M_xRand(-6.0f, 6.0f);
            pParticleArray->Direction.xZ = AGO2_M_xRand(-30.0f, -15.0f);
            pParticleArray->Parameters.xX = AGO2_M_xRand(-2.0f, 2.0f);
            pParticleArray->Parameters.xY = AGO2_M_xRand(-2.0f, 2.0f);
            pParticleArray->Parameters.xZ = AGO2_M_xRand(-1.0f, 0.5f);
            pParticleArray->Parameters.xW = AGO2_M_xRand(0.01f, 1.0f);
            do
            {
                pParticleArray->V1.xX = AGO2_M_xRand(-1.0f, 1.0f);
                pParticleArray->V1.xY = AGO2_M_xRand(-1.0f, 1.0f);
                pParticleArray->V1.xZ = AGO2_M_xRand(-1.0f, 1.0f);
            } while (MTH3D_M_xSqrVector((struct MTH3D_tdstVector_ *)&pParticleArray->V1) <= 0.0001f);
            do
            {
                V2.xX = AGO2_M_xRand(-1.0f, 1.0f);
                V2.xY = AGO2_M_xRand(-1.0f, 1.0f);
                V2.xZ = AGO2_M_xRand(-1.0f, 1.0f);
            } while (MTH3D_M_xSqrVector(&V2) <= 0.01f);
            MTH3D_M_vNormalizeVector((struct MTH3D_tdstVector_ *)&pParticleArray->V1, (struct MTH3D_tdstVector_ *)&pParticleArray->V1);
            MTH3D_M_vNormalizeVector(&V2, &V2);
            MTH3D_M_vCrossProductVector((struct MTH3D_tdstVector_ *)&pParticleArray->V2, (struct MTH3D_tdstVector_ *)&pParticleArray->V1, &V2);
            MTH3D_M_vNormalizeVector((struct MTH3D_tdstVector_ *)&pParticleArray->V2, (struct MTH3D_tdstVector_ *)&pParticleArray->V2);
            pParticleArray->UsedV1 = pParticleArray->V1;
            pParticleArray->UsedV2 = pParticleArray->V2;
            pParticleArray->StillPosition.xX = pParticleArray->Position.xX;
            pParticleArray->StillPosition.xY = pParticleArray->Position.xY;
            pParticleArray->StillPosition.xZ = pParticleArray->Position.xZ;
        }
    }
}

void AGO2_DisplayLeaves(struct AGO2_Part_* p)
{
    struct AGO2_LeavesParticle_* pParticleArray;

    if (p->hGroup)
    {
        pParticleArray = (struct AGO2_LeavesParticle_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
        if (!pParticleArray)
        {
            printf("AGO2MEM DECONNE UN MAX !!!\n");
            return;
        }
        GLI_vDisplaySerialLeaves((struct GLD_tdstViewportAttributes_*)g_AGO2_p_stViewport, pParticleArray, p->GroupNumber, (void*)p->pMaterial1, p->xSize[0], p->xSize[1]);
    }
}

unsigned char AGO2_CreateBees(unsigned int ulParticleType, struct AGO2_Part_ *p, struct AGO_V4D_ *Position, struct AGO_V4D_ *Direction, struct AGO_V4D_ *Vector1, struct AGO_V4D_ *Vector2, struct AGO_V4D_ *Vector3, struct AGO_V4D_ *Vector4, void *pMaterial1, void *pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_ *pLaunchingCharacter, unsigned int ParticleNumber)
{
    unsigned int i;
    float RandomValue;
    float RandomValueX;
    float RandomValueY;
    float RandomValueZ;
    struct AGO2_BeeParticle_ *pParticleArray;
    float *p1;
    float *p2;

    Position->xZ += 1.0f;
    p1 = (float *)&AGO_g_BeeTargetPosition; p2 = (float *)Position;
    *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
    if (AGO2_bIsTypeAlreadyExists(ulParticleType))
        return 0;
    p->GroupNumber = ParticleNumber;
    p->hGroup = AGO2_MEM_Alloc(ParticleNumber * sizeof(struct AGO2_BeeParticle_));
    if (p->hGroup == 0)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return 0;
    }
    pParticleArray = (struct AGO2_BeeParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (pParticleArray == NULL)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return 0;
    }
    p->xTransparencySpeed = 100.0f;
    p->xSize[0] = 0.03f;
    p->xSize[1] = 0.03f;
    p->xShrinkingSpeed = 0.1f;
    for (i = 0; i < ParticleNumber; i++)
    {
        RandomValue = AGO2_M_xRand(60.0f, 150.0f);
        RandomValueX = AGO2_M_xRand(-RandomValue, RandomValue);
        RandomValueY = AGO2_M_xRand(-RandomValue, RandomValue);
        RandomValueZ = AGO2_M_xRand(-RandomValue, RandomValue);
        pParticleArray[i].Pads[0] = (long)AGO2_M_xRand(-5.0f, 5.0f);
        pParticleArray[i].Pads[1] = (long)AGO2_M_xRand(-5.0f, 5.0f);
        pParticleArray[i].xTransparency = AGO2_M_xRand(-5.0f, 5.0f);
        pParticleArray[i].Position.xX = Position->xX + RandomValueX;
        pParticleArray[i].Position.xY = Position->xY + RandomValueY;
        pParticleArray[i].Position.xZ = Position->xZ + RandomValueZ;
        pParticleArray[i].Direction.xX = AGO2_M_xRand(-5.0f, 5.0f);
        pParticleArray[i].Direction.xY = AGO2_M_xRand(-5.0f, 5.0f);
        pParticleArray[i].Direction.xZ = AGO2_M_xRand(-6.5f, 25.5f);
        pParticleArray[i].Parameters.xX = AGO2_M_xRand(0.5f, 2.0f);
        pParticleArray[i].Flags = 0;
    }
    return 1;
}

void AGO2_ProcessBees(struct AGO2_Part_ *p)
{
    struct AGO2_BeeParticle_ *pParticleArray;
    unsigned int i;
    float TimeDiff;
    float Val;
    struct MTH3D_tdstVector_ v1;
    struct MTH3D_tdstVector_ v2;

    if (!p->hGroup)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return;
    }
    pParticleArray = (struct AGO2_BeeParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!pParticleArray)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return;
    }
    TimeDiff = g_fTimeDifference;
    for (i = 0; i < p->GroupNumber; i++)
    {
        if (!(pParticleArray->Flags & 1))
        {
            MTH3D_M_vSubVector(&v1, (struct MTH3D_tdstVector_ *)&AGO_g_BeeTargetPosition, (struct MTH3D_tdstVector_ *)&pParticleArray->Position);
            Val = MTH3D_M_xSqrVector(&v1) * 0.0066666668f;
            if (Val > 3.0f)
                Val = 3.0f;
            Val += 0.1f;
            v2 = *(struct MTH3D_tdstVector_ *)&AGO_g_BeeTargetPosition;
            v2.xX += AGO2_M_xRand(-2.0f, 2.0f) * (Val + 0.3f) + (float)pParticleArray->Pads[0] * Val;
            v2.xY += AGO2_M_xRand(-2.0f, 2.0f) * (Val + 0.3f) + (float)pParticleArray->Pads[1] * Val;
            v2.xZ += AGO2_M_xRand(-2.0f, 2.0f) * (Val + 0.3f) + pParticleArray->xTransparency * Val;
            MTH3D_M_vSubVector(&v1, &v2, (struct MTH3D_tdstVector_ *)&pParticleArray->Position);
            MTH3D_M_vAddVector((struct MTH3D_tdstVector_ *)&pParticleArray->Direction, &v1, (struct MTH3D_tdstVector_ *)&pParticleArray->Direction);
            MTH3D_M_vSubVector((struct MTH3D_tdstVector_ *)&pParticleArray->PreviousPosition, (struct MTH3D_tdstVector_ *)&AGO_g_BeeTargetPosition, (struct MTH3D_tdstVector_ *)&pParticleArray->Position);
            pParticleArray->Position.xX += (pParticleArray->Direction.xX * pParticleArray->Parameters.xX) * TimeDiff;
            pParticleArray->Position.xY += (pParticleArray->Direction.xY * pParticleArray->Parameters.xX) * TimeDiff;
            pParticleArray->Position.xZ += (pParticleArray->Direction.xZ * pParticleArray->Parameters.xX) * TimeDiff;
            MTH3D_M_vNormalizeVector((struct MTH3D_tdstVector_ *)&pParticleArray->Direction, (struct MTH3D_tdstVector_ *)&pParticleArray->Direction);
            MTH3D_M_vNormalizeVector((struct MTH3D_tdstVector_ *)&pParticleArray->PreviousPosition, (struct MTH3D_tdstVector_ *)&pParticleArray->PreviousPosition);
        }
        pParticleArray++;
    }
}

void AGO2_DisplayBees(struct AGO2_Part_* p)
{
    struct AGO2_FlowParticle_* pParticleArray;

    if (p->hGroup)
    {
        pParticleArray = (struct AGO2_FlowParticle_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
        if (!pParticleArray)
        {
            printf("AGO2MEM DECONNE UN MAX !!!\n");
            return;
        }
        GLI_vDisplaySerialBees((struct GLD_tdstViewportAttributes_*)g_AGO2_p_stViewport, (struct AGO2_BeeParticle_*)pParticleArray, p->GroupNumber, (void*)p->pMaterial1, (void*)p->pMaterial2, p->xSize[0], p->xSize[1]);
    }
}

unsigned char AGO2_CreateFire(unsigned int ulParticleType, struct AGO2_Part_ *p, struct AGO_V4D_ *Position, struct AGO_V4D_ *Direction, struct AGO_V4D_ *Vector1, struct AGO_V4D_ *Vector2, struct AGO_V4D_ *Vector3, struct AGO_V4D_ *Vector4, void *pMaterial1, void *pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_ *pLaunchingCharacter, unsigned int ParticleNumber)
{
    struct AGO2_FlowParticle_ *pParticleArray;
    unsigned int i;

    ParticleNumber = ParticleNumber * 2;
    p->GroupNumber = ParticleNumber;
    p->hGroup = AGO2_MEM_Alloc(ParticleNumber * sizeof(struct AGO2_FlowParticle_));
    if (p->hGroup == 0)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return 0;
    }
    pParticleArray = (struct AGO2_FlowParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (pParticleArray == NULL)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return 0;
    }
    p->xTransparencySpeed = 400.0f;
    p->xSize[0] = 0.3f;
    p->xSize[1] = 0.3f;
    p->xShrinkingSpeed = 0.1f;
    for (i = 0; i < ParticleNumber; i++)
    {
        pParticleArray[i].Position.xX = Position->xX + AGO2_M_xRand(-1.3f, 1.3f);
        pParticleArray[i].Position.xY = Position->xY + AGO2_M_xRand(-1.3f, 1.3f);
        pParticleArray[i].Position.xZ = Position->xZ + AGO2_M_xRand(-1.3f, 1.3f);
        pParticleArray[i].xTransparency = 255.0f;
        pParticleArray[i].Direction.xX = AGO2_M_xRand(-0.5f, 0.5f);
        pParticleArray[i].Direction.xY = AGO2_M_xRand(-0.5f, 0.5f);
        pParticleArray[i].Direction.xZ = AGO2_M_xRand(1.5f, 1.6f);
        pParticleArray[i].Flags = 0;
    }
    return 1;
}

void AGO2_ProcessFire(struct AGO2_Part_ *p)
{
    struct AGO2_FlowParticle_ *pParticleArray;
    unsigned int i;
    float TimeDiff;
    float LocalG;

    if (!p->hGroup)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return;
    }
    pParticleArray = (struct AGO2_FlowParticle_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!pParticleArray)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return;
    }
    TimeDiff = (g_fTimeDifference > 0.033333335f) ? 0.033333335f : g_fTimeDifference;
    LocalG = 9.81f * TimeDiff;
    for (i = 0; i < p->GroupNumber; i++)
    {
        if (!(pParticleArray->Flags & 1))
        {
            pParticleArray->Direction.xZ += LocalG;
            pParticleArray->Position.xX += MTH_M_xMul(pParticleArray->Direction.xX, TimeDiff);
            pParticleArray->Position.xY += MTH_M_xMul(pParticleArray->Direction.xY, TimeDiff);
            pParticleArray->Position.xZ += MTH_M_xMul(pParticleArray->Direction.xZ, TimeDiff);
        }
        pParticleArray++;
    }
}

void AGO2_ShrinkFire(struct AGO2_Part_* p)
{
    float Value;

    Value = 1.0f - g_fTimeDifference * p->xShrinkingSpeed;

    p->xSize[0] *= Value;
    p->xSize[1] *= Value;

    if (p->xSize[0] < 0.01f)

        p->ulType |= 1;
}

void AGO2_ProcessEmpty(void)
{
}

unsigned char AGO2_CreateFireWall(int unused, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber)
{
    float *p2;
    float *p1;
    struct AGO2_Part_ *pp;
    unsigned int Found;
    unsigned int i;

    Found = 0;
    i = 0;
    while (i < g_ulNumberOfAgos2 && !Found)
    {
        pp = &g_pAGO2Parts[i];
        if (pp->ulBaseID == p->ulBaseID && (int)pp->Vector4.xX == (int)xParam1)
            Found = 1;
        else
            i++;
    }
    if (Found)
    {
        pp = &g_pAGO2Parts[i];
        p1 = (float *)&pp->Position; p2 = (float *)&p->Position;
        *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
        p1 = (float *)&pp->Direction; p2 = (float *)&p->Direction;
        *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++; *p1++ = *p2++;
        pp->ulType = 0;
        p = pp;
    }
    p->Vector4.xX = xParam1;
    p->xSize[0] = 1.0f;
    p->xSize[1] = 1.0f;
    p->xTransparency = 255.0f;
    if (Found)
        return 0;
    return 1;
}

void AGO2_DisplayFireWall(struct AGO2_Part_ *p)
{
    struct MTH3D_tdstVector_ pdir;
    struct MTH3D_tdstVector_ v1;
    struct MTH3D_tdstVector_ Vertical;
    struct MTH3D_tdstVector_ stStart;
    struct MTH3D_tdstVector_ stEnd;
    int i;
    int CurrentAnim;
    int y;
    float U1;
    float V1;
    float TimeDif;
    float U2;
    float V2;

    MTH3D_M_vSubVector(&pdir, (struct MTH3D_tdstVector_ *)&p->Direction, (struct MTH3D_tdstVector_ *)&p->Position);
    MTH3D_M_vNormalizeVector(&pdir, &pdir);
    MTH3D_M_vSetVectorElements(&Vertical, 0.0f, 0.0f, 1.0f);
    MTH3D_M_vCrossProductVector(&v1, &Vertical, &pdir);
    MTH3D_M_vMulScalarVector(&pdir, 10.0f, &pdir);
    MTH3D_M_vSubVector(&stStart, (struct MTH3D_tdstVector_ *)&p->Position, &pdir);
    MTH3D_M_vAddVector(&stEnd, (struct MTH3D_tdstVector_ *)&p->Position, &pdir);
    {
        struct MTH3D_tdstVector_ stStep;
        struct MTH3D_tdstVector_ Pos;

        MTH3D_M_vSubVector(&stStep, &stEnd, &stStart);
        MTH3D_M_vMulScalarVector(&stStep, 0.1f, &stStep);
        TimeDif = 0.0f;
        Pos.xX = stStep.xX * TimeDif + stStart.xX;
        Pos.xY = stStep.xY * TimeDif + stStart.xY;
        Pos.xZ = stStep.xZ * TimeDif + stStart.xZ + 1.0f;
        TimeDif = g_ffFrameTime - (float)p->AnimTime;
        TimeDif = TimeDif * 0.83333331f;
        TimeDif = TimeDif - (float)(long)TimeDif;
        CurrentAnim = (long)(TimeDif * 16.0f);
        for (i = 0; i < 10; i++)
        {
            y = CurrentAnim >> 2;
            U1 = (float)(CurrentAnim - (y << 2)) / 4.0f;
            V1 = (float)y / 4.0f;
            GLI_vSetGlobalAlpha(AGO2_M_xRand(127.0f, 255.0f));
            U2 = U1 + 0.25f;
            V2 = V1 + 0.25f;
            GLI_vDrawWorldSpriteWithUVsOpt(&Pos, (struct GLI_tdstMaterial_ *)p->pMaterial1, 1.0f, 2.0f, U1, V1, U2, V2, (struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, p->AnimTime);
            CurrentAnim += i + 10;
            while (CurrentAnim >= 16)
                CurrentAnim -= 16;
            MTH3D_M_vAddVector(&Pos, &Pos, &stStep);
        }
    }
    p->ulType |= 1;
}

void AGO2_DisplayFireWall2(struct AGO2_Part_ *p)
{
    struct MTH3D_tdstVector_ pdir;
    struct MTH3D_tdstVector_ v1;
    struct MTH3D_tdstVector_ Vertical;
    struct MTH3D_tdstVector_ stStart;
    struct MTH3D_tdstVector_ stEnd;
    int i;
    int CurrentAnim;
    int y;
    float U1;
    float V1;
    float TimeDif;
    float U2;
    float V2;

    MTH3D_M_vSubVector(&pdir, (struct MTH3D_tdstVector_ *)&p->Direction, (struct MTH3D_tdstVector_ *)&p->Position);
    MTH3D_M_vNormalizeVector(&pdir, &pdir);
    MTH3D_M_vSetVectorElements(&Vertical, 0.0f, 0.0f, 1.0f);
    MTH3D_M_vCrossProductVector(&v1, &Vertical, &pdir);
    MTH3D_M_vMulScalarVector(&pdir, 10.0f, &pdir);
    MTH3D_M_vSubVector(&stStart, (struct MTH3D_tdstVector_ *)&p->Position, &pdir);
    MTH3D_M_vAddVector(&stEnd, (struct MTH3D_tdstVector_ *)&p->Position, &pdir);
    {
        struct MTH3D_tdstVector_ stStep;
        struct MTH3D_tdstVector_ Pos;

        MTH3D_M_vSubVector(&stStep, &stEnd, &stStart);
        MTH3D_M_vMulScalarVector(&stStep, 0.033333335f, &stStep);
        TimeDif = 0.0f;
        Pos.xX = stStep.xX * TimeDif + stStart.xX;
        Pos.xY = stStep.xY * TimeDif + stStart.xY;
        Pos.xZ = stStep.xZ * TimeDif + stStart.xZ + 2.0f;
        TimeDif = g_ffFrameTime - (float)p->AnimTime;
        TimeDif = TimeDif * 1.3333334f;
        TimeDif = TimeDif - (float)(long)TimeDif;
        CurrentAnim = (long)(TimeDif * 16.0f);
        for (i = 0; i < 30; i++)
        {
            y = CurrentAnim >> 2;
            U1 = (float)(CurrentAnim - (y << 2)) / 4.0f;
            V1 = (float)y / 4.0f;
            GLI_vSetGlobalAlpha(255.0f);
            U2 = U1 + 0.25f;
            V2 = V1 + 0.25f;
            GLI_vDrawWorldSpriteWithUVsOpt(&Pos, (struct GLI_tdstMaterial_ *)p->pMaterial1, 3.0f, 3.0f, U1, V1, U2, V2, (struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, p->AnimTime);
            CurrentAnim += i + 10;
            while (CurrentAnim >= 16)
                CurrentAnim -= 16;
            MTH3D_M_vAddVector(&Pos, &Pos, &stStep);
        }
    }
    p->ulType |= 1;
}

unsigned char AGO2_CreateFFRing(int unused, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber)
{
    (void)unused;
    p->xSize[0] = xParam1;
    p->xSize[1] = 1.0f;
    p->xTransparency = 255.0f;
    return 1;
}

void AGO2_DisplayFFRing(struct AGO2_Part_ *p)
{
    int i;
    int j;
    float p1b[3];
    float p1h[3];
    float p2b[3];
    float p2h[3];
    float cos1;
    float sin1;
    float CurrentHeight;
    float AlphaVal;
    float CurrentAngle;

    CurrentAngle = g_ffFrameTime * 5.0f;
    p->Direction.xX *= 0.5f;
    cos1 = (float)(cos(CurrentAngle) * 0.25);
    sin1 = (float)(sin(CurrentAngle) * 0.25);
    for (i = 0; (float)i < 12.0f; i++)
    {
        p1b[0] = p->Position.xX + (p->Direction.xY * cos1);
        p1b[1] = p->Position.xY + (p->Direction.xY * sin1);
        p1b[2] = p->Position.xZ;
        p1h[0] = p->Position.xX + (cos1 * p->Direction.xZ * 1.1f);
        p1h[1] = p->Position.xY + (sin1 * p->Direction.xZ * 1.1f);
        p1h[2] = p->Position.xZ + (2.0f * p->Direction.xX);
        CurrentAngle += 0.52359879f;
        cos1 = (float)(cos(CurrentAngle) * 0.25);
        sin1 = (float)(sin(CurrentAngle) * 0.25);
        p2b[0] = p->Position.xX + (p->Direction.xY * cos1);
        p2b[1] = p->Position.xY + (p->Direction.xY * sin1);
        p2b[2] = p->Position.xZ;
        p2h[0] = p->Position.xX + (cos1 * p->Direction.xZ * 1.1f);
        p2h[1] = p->Position.xY + (sin1 * p->Direction.xZ * 1.1f);
        p2h[2] = p->Position.xZ + (2.0f * p->Direction.xX);
        GLI_vDrawWorldQuadOpt((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, p2b, p1b, p1h, p2h, (struct GLI_tdstMaterial_ *)p->pMaterial1);
    }
    CurrentAngle = g_ffFrameTime * -5.6549869f;
    cos1 = (float)cos(CurrentAngle);
    sin1 = (float)sin(CurrentAngle);
    for (i = 0; (float)i < 12.0f; i++)
    {
        p1b[0] = p->Position.xX + (cos1 * p->Direction.xY * 0.25f);
        p1b[1] = p->Position.xY + (sin1 * p->Direction.xY * 0.25f);
        p1b[2] = p->Position.xZ;
        p1h[0] = p->Position.xX + (cos1 * p->Direction.xZ * 0.33000001f);
        p1h[1] = p->Position.xY + (sin1 * p->Direction.xZ * 0.33000001f);
        p1h[2] = p->Position.xZ + p->Direction.xX;
        CurrentAngle += 0.52359879f;
        cos1 = (float)cos(CurrentAngle);
        sin1 = (float)sin(CurrentAngle);
        p2b[0] = p->Position.xX + (cos1 * p->Direction.xY * 0.25f);
        p2b[1] = p->Position.xY + (sin1 * p->Direction.xY * 0.25f);
        p2b[2] = p->Position.xZ;
        p2h[0] = p->Position.xX + (cos1 * p->Direction.xZ * 0.33000001f);
        p2h[1] = p->Position.xY + (sin1 * p->Direction.xZ * 0.33000001f);
        p2h[2] = p->Position.xZ + p->Direction.xX;
        GLI_vDrawWorldQuadOpt((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, p2b, p1b, p1h, p2h, (struct GLI_tdstMaterial_ *)p->pMaterial1);
    }
    CurrentHeight = -1.0f;
    AlphaVal = 255.0f;
    CurrentAngle = g_ffFrameTime * -30.75f;
    for (j = 0; (float)j < 5.0f; j++)
    {
        cos1 = (float)(cos(CurrentAngle) * 0.25);
        sin1 = (float)(sin(CurrentAngle) * 0.25);
        for (i = 0; (float)i < 12.0f; i++)
        {
            p1b[0] = p->Position.xX + (p->Direction.xY * cos1);
            p1b[1] = p->Position.xY + (p->Direction.xY * sin1);
            p1b[2] = CurrentHeight + p->Position.xZ + 2.3f;
            p1h[0] = p->Position.xX + (p->Direction.xY * cos1);
            p1h[1] = p->Position.xY + (p->Direction.xY * sin1);
            p1h[2] = CurrentHeight + p->Position.xZ;
            CurrentAngle += 0.52359879f;
            cos1 = (float)(cos(CurrentAngle) * 0.25);
            sin1 = (float)(sin(CurrentAngle) * 0.25);
            CurrentHeight += 0.2f;
            p2b[0] = p->Position.xX + (p->Direction.xY * cos1);
            p2b[1] = p->Position.xY + (p->Direction.xY * sin1);
            p2b[2] = CurrentHeight + p->Position.xZ + 2.3f;
            p2h[0] = p->Position.xX + (p->Direction.xY * cos1);
            p2h[1] = p->Position.xY + (p->Direction.xY * sin1);
            p2h[2] = CurrentHeight + p->Position.xZ;
            GLI_vSetGlobalAlpha(AlphaVal);
            AlphaVal -= 5.0f;
            if (AlphaVal <= 0.0f)
                AlphaVal = 0.0f;
            GLI_vDrawWorldQuadOpt((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, p2b, p1b, p1h, p2h, (struct GLI_tdstMaterial_ *)p->pMaterial1);
        }
    }
    p->ulType |= 1;
}

void AGO2_DisplayFFWhirl(struct AGO2_Part_ *p)
{
    int i;
    int j;
    float p1b[3];
    float p1h[3];
    float p2b[3];
    float p2h[3];
    float cos1;
    float sin1;
    float CurrentHeight;
    float DiameterMul;
    float AlphaVal;
    float CurrentAngle;

    p->Direction.xX *= 0.5f;
    CurrentHeight = 0.0f;
    AlphaVal = 255.0f;
    CurrentAngle = g_ffFrameTime * -30.75f;
    for (j = 0; (float)j < 5.0f; j++)
    {
        cos1 = (float)(cos(CurrentAngle) * 0.25);
        sin1 = (float)(sin(CurrentAngle) * 0.25);
        for (i = 0; (float)i < 12.0f; i++)
        {
            p1b[0] = cos1 * p->Direction.xY + p->Position.xX;
            p1b[1] = sin1 * p->Direction.xY + p->Position.xY;
            p1b[2] = CurrentHeight + p->Position.xZ + 3.3f;
            p1h[0] = cos1 * p->Direction.xY + p->Position.xX;
            p1h[1] = sin1 * p->Direction.xY + p->Position.xY;
            p1h[2] = CurrentHeight + p->Position.xZ;
            CurrentAngle += 0.52359879f;
            cos1 = (float)(cos(CurrentAngle) * 0.25);
            sin1 = (float)(sin(CurrentAngle) * 0.25);
            CurrentHeight += 0.2f;
            p2b[0] = cos1 * p->Direction.xY + p->Position.xX;
            p2b[1] = sin1 * p->Direction.xY + p->Position.xY;
            p2b[2] = CurrentHeight + p->Position.xZ + 3.3f;
            p2h[0] = cos1 * p->Direction.xY + p->Position.xX;
            p2h[1] = sin1 * p->Direction.xY + p->Position.xY;
            p2h[2] = CurrentHeight + p->Position.xZ;
            GLI_vSetGlobalAlpha(AlphaVal);
            AlphaVal -= 5.0f;
            if (AlphaVal <= 0.0f)
                AlphaVal = 0.0f;
            GLI_vDrawWorldQuadOpt((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, p2b, p1b, p1h, p2h, (struct GLI_tdstMaterial_ *)p->pMaterial1);
        }
    }
    CurrentHeight = 0.0f;
    AlphaVal = 255.0f;
    CurrentAngle = g_ffFrameTime * 12.55f;
    DiameterMul = 1.0f;
    for (j = 0; (float)j < 5.0f; j++)
    {
        cos1 = (float)(cos(CurrentAngle) * DiameterMul * 0.25);
        sin1 = (float)(sin(CurrentAngle) * DiameterMul * 0.25);
        for (i = 0; (float)i < 12.0f; i++)
        {
            p1b[0] = sin1 * p->Direction.xY + p->Position.xX;
            p1b[1] = cos1 * p->Direction.xY + p->Position.xY;
            p1b[2] = CurrentHeight + p->Position.xZ + 3.2f;
            p1h[0] = sin1 * p->Direction.xY + p->Position.xX;
            p1h[1] = cos1 * p->Direction.xY + p->Position.xY;
            p1h[2] = CurrentHeight + p->Position.xZ;
            CurrentAngle += 0.52359879f;
            cos1 = (float)(cos(CurrentAngle) * DiameterMul * 0.25);
            sin1 = (float)(sin(CurrentAngle) * DiameterMul * 0.25);
            CurrentHeight += 0.15f;
            DiameterMul += 0.013f;
            p2b[0] = sin1 * p->Direction.xY + p->Position.xX;
            p2b[1] = cos1 * p->Direction.xY + p->Position.xY;
            p2b[2] = CurrentHeight + p->Position.xZ + 3.2f;
            p2h[0] = sin1 * p->Direction.xY + p->Position.xX;
            p2h[1] = cos1 * p->Direction.xY + p->Position.xY;
            p2h[2] = CurrentHeight + p->Position.xZ;
            GLI_vSetGlobalAlpha(AlphaVal);
            AlphaVal -= 4.5f;
            if (AlphaVal <= 0.0f)
                AlphaVal = 0.0f;
            GLI_vDrawWorldQuadOpt((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, p2b, p1b, p1h, p2h, (struct GLI_tdstMaterial_ *)p->pMaterial1);
        }
    }
    CurrentHeight = 0.0f;
    AlphaVal = 255.0f;
    CurrentAngle = g_ffFrameTime * 20.55f;
    DiameterMul = 1.0f;
    for (j = 0; (float)j < 5.0f; j++)
    {
        cos1 = (float)(cos(CurrentAngle) * DiameterMul * 0.25);
        sin1 = (float)(sin(CurrentAngle) * DiameterMul * 0.25);
        for (i = 0; (float)i < 12.0f; i++)
        {
            p1b[0] = sin1 * p->Direction.xY + p->Position.xX;
            p1b[1] = cos1 * p->Direction.xY + p->Position.xY;
            p1b[2] = CurrentHeight + p->Position.xZ + 3.2f;
            p1h[0] = sin1 * p->Direction.xY + p->Position.xX;
            p1h[1] = cos1 * p->Direction.xY + p->Position.xY;
            p1h[2] = CurrentHeight + p->Position.xZ;
            CurrentAngle += 0.52359879f;
            cos1 = (float)(cos(CurrentAngle) * DiameterMul * 0.25);
            sin1 = (float)(sin(CurrentAngle) * DiameterMul * 0.25);
            CurrentHeight += 0.175f;
            DiameterMul += 0.01f;
            p2b[0] = sin1 * p->Direction.xY + p->Position.xX;
            p2b[1] = cos1 * p->Direction.xY + p->Position.xY;
            p2b[2] = CurrentHeight + p->Position.xZ + 3.2f;
            p2h[0] = sin1 * p->Direction.xY + p->Position.xX;
            p2h[1] = cos1 * p->Direction.xY + p->Position.xY;
            p2h[2] = CurrentHeight + p->Position.xZ;
            GLI_vSetGlobalAlpha(AlphaVal);
            AlphaVal -= 4.0f;
            if (AlphaVal <= 0.0f)
                AlphaVal = 0.0f;
            GLI_vDrawWorldQuadOpt((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, p2b, p1b, p1h, p2h, (struct GLI_tdstMaterial_ *)p->pMaterial1);
        }
    }
    p->ulType |= 1;
}

unsigned char AGO2_CreateBalloon(unsigned int ulParticleType, struct AGO2_Part_ * p, struct AGO_V4D_ * Position, struct AGO_V4D_ * Direction, struct AGO_V4D_ * Vector1, struct AGO_V4D_ * Vector2, struct AGO_V4D_ * Vector3, struct AGO_V4D_ * Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_ * pLaunchingCharacter, unsigned int ParticleNumber)
{
    unsigned int i;
    unsigned int NumberOfParticlesCreated;
    struct AGO2_BalloonPart_* pParticleArray;
    struct AGO2_BalloonPart_* pParticleArrayOrg;
    float AngleNumSteps;
    float ZStep;
    float AngleStep;
    float delta;
    float cos1;
    float sin1;
    float cos2;
    float sin2;
    float z;
    float z2;
    float SqrtOneMinusSquaredZ;
    float SqrtOneMinusSquaredZ2;
    int j;
    float xNorm;

    p->GroupNumber = ParticleNumber;
    p->hGroup = AGO2_MEM_Alloc(ParticleNumber * sizeof(struct AGO2_BalloonPart_));
    if (p->hGroup == 0)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return 0;
    }
    pParticleArrayOrg = (struct AGO2_BalloonPart_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (pParticleArrayOrg == NULL)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return 0;
    }
    pParticleArray = pParticleArrayOrg;
    NumberOfParticlesCreated = 0;
    AngleNumSteps = Direction->xZ;
    ZStep = 0.02f * (25.0f - AngleNumSteps);
    if (ZStep < 0.1f)
        ZStep = 0.1f;
    AngleStep = 6.2831855f / AngleNumSteps;
    for (z = -0.9f; z < 0.8f; z += ZStep)
    {
        z2 = z + ZStep;
        delta = 0.0f;
        SqrtOneMinusSquaredZ = (float)sqrt(1.0f - z * z);
        SqrtOneMinusSquaredZ2 = (float)sqrt(1.0f - z2 * z2);
        for (i = 0; (float)i < AngleNumSteps; delta += AngleStep, i++)
        {
            if (AGO2_M_xRand(0.0f, 10.0f) < 3.0f && NumberOfParticlesCreated < p->GroupNumber)
            {
                cos1 = (float)cos(delta);
                sin1 = (float)sin(delta);
                cos2 = (float)cos(delta + AngleStep);
                sin2 = (float)sin(delta + AngleStep);
                pParticleArray->Points[0].xX = p->Position.xX + xParam1 * (cos1 * SqrtOneMinusSquaredZ);
                pParticleArray->Points[0].xY = p->Position.xY + xParam1 * (sin1 * SqrtOneMinusSquaredZ);
                pParticleArray->Points[0].xZ = p->Position.xZ + z * xParam1;
                pParticleArray->Points[1].xX = p->Position.xX + xParam1 * (cos2 * SqrtOneMinusSquaredZ);
                pParticleArray->Points[1].xY = p->Position.xY + xParam1 * (sin2 * SqrtOneMinusSquaredZ);
                pParticleArray->Points[1].xZ = p->Position.xZ + z * xParam1;
                pParticleArray->Points[2].xX = p->Position.xX + xParam1 * (cos2 * SqrtOneMinusSquaredZ2);
                pParticleArray->Points[2].xY = p->Position.xY + xParam1 * (sin2 * SqrtOneMinusSquaredZ2);
                pParticleArray->Points[2].xZ = p->Position.xZ + z2 * xParam1;
                pParticleArray->Points[3].xX = p->Position.xX + xParam1 * (cos1 * SqrtOneMinusSquaredZ2);
                pParticleArray->Points[3].xY = p->Position.xY + xParam1 * (sin1 * SqrtOneMinusSquaredZ2);
                pParticleArray->Points[3].xZ = p->Position.xZ + z2 * xParam1;
                pParticleArray->CenterPosition.xX = 0.5f * (pParticleArray->Points[0].xX + pParticleArray->Points[1].xX);
                pParticleArray->CenterPosition.xY = 0.5f * (pParticleArray->Points[0].xY + pParticleArray->Points[1].xY);
                pParticleArray->CenterPosition.xZ = 0.5f * (pParticleArray->Points[0].xZ + pParticleArray->Points[2].xZ);
                for (j = 0; j < 4; j++)
                {
                    pParticleArray->Points[j].xX = pParticleArray->CenterPosition.xX + Direction->xY * (pParticleArray->Points[j].xX - pParticleArray->CenterPosition.xX);
                    pParticleArray->Points[j].xY = pParticleArray->CenterPosition.xY + Direction->xY * (pParticleArray->Points[j].xY - pParticleArray->CenterPosition.xY);
                    pParticleArray->Points[j].xZ = pParticleArray->CenterPosition.xZ + Direction->xY * (pParticleArray->Points[j].xZ - pParticleArray->CenterPosition.xZ);
                }
                if (xParam2 == 0.0f)
                {
                    pParticleArray->VertexUVs[0][0] = AGO2_M_xRand(0.0f, 0.9f);
                    pParticleArray->VertexUVs[0][1] = AGO2_M_xRand(0.0f, 0.9f);
                    pParticleArray->VertexUVs[1][0] = 0.1f + pParticleArray->VertexUVs[0][0];
                    pParticleArray->VertexUVs[1][1] = 0.1f + pParticleArray->VertexUVs[0][1];
                }
                else if (xParam2 == 1.0f)
                {
                    pParticleArray->VertexUVs[0][0] = 0.0f;
                    pParticleArray->VertexUVs[0][1] = 0.0f;
                    pParticleArray->VertexUVs[1][0] = 1.0f;
                    pParticleArray->VertexUVs[1][1] = 1.0f;
                }
                else if (xParam2 == 2.0f)
                {
                    int x;
                    int y;

                    x = (int)(AGO2_M_xRand(0.0f, 2.0f));
                    y = (int)(AGO2_M_xRand(0.0f, 2.0f));
                    pParticleArray->VertexUVs[0][0] = 0.5f * (float)x;
                    pParticleArray->VertexUVs[0][1] = 0.5f * (float)y;
                    pParticleArray->VertexUVs[1][0] = 0.5f + 0.5f * (float)x;
                    pParticleArray->VertexUVs[1][1] = 0.5f + 0.5f * (float)y;
                }
                else if (xParam2 == 3.0f)
                {
                    int x;
                    int y;

                    x = (int)(AGO2_M_xRand(0.0f, 4.0f));
                    y = (int)(AGO2_M_xRand(0.0f, 4.0f));
                    pParticleArray->VertexUVs[0][0] = 0.25f * (float)x;
                    pParticleArray->VertexUVs[0][1] = 0.25f * (float)y;
                    pParticleArray->VertexUVs[1][0] = 0.25f + 0.25f * (float)x;
                    pParticleArray->VertexUVs[1][1] = 0.25f + 0.25f * (float)y;
                }
                pParticleArray->RotationAngles.xX = AGO2_M_xRand(-5.0f, 5.0f);
                pParticleArray->RotationAngles.xY = AGO2_M_xRand(-5.0f, 5.0f);
                pParticleArray->RotationAngles.xZ = AGO2_M_xRand(-5.0f, 5.0f);
                xNorm = AGO2_M_xRand(0.5f, 3.0f);
                xNorm = MTH_M_xMul(xParam3, xNorm);
                pParticleArray->Direction.xX = pParticleArray->CenterPosition.xX - p->Position.xX;
                pParticleArray->Direction.xY = pParticleArray->CenterPosition.xY - p->Position.xY;
                pParticleArray->Direction.xZ = pParticleArray->CenterPosition.xZ - p->Position.xZ;
                MTH3D_M_vNormalizeVector(&pParticleArray->Direction, &pParticleArray->Direction);
                MTH3D_M_vMulScalarVector(&pParticleArray->Direction, xNorm, &pParticleArray->Direction);
                pParticleArray->fTransparency = 512.0f;
                pParticleArray->fTransparencySpeed = AGO2_M_xRand(255.0f, 512.0f);
                pParticleArray->HasBeenDisplayed = 0;
                pParticleArray->f_GSpeed = AGO2_M_xRand(1.0f, 3.0f);
                pParticleArray++;
                NumberOfParticlesCreated++;
            }
        }
    }
    p->GroupNumber = NumberOfParticlesCreated;
    return 1;
}

void AGO2_ProcessBalloon(struct AGO2_Part_* p)
{
    struct AGO2_BalloonPart_* pParticleArray;
    unsigned int i;
    unsigned int j;
    struct AGO2_BalloonPart_* pParticleArrayOrg;
    int FoundOneValidParticle;
    struct MTH3D_tdstVector_ CenteredPoints[4];
    float x;
    float yy;
    float y;
    float z;
    float cos1;
    float sin1;
    float zz;
    float delta;
    float xx;

    pParticleArrayOrg = (struct AGO2_BalloonPart_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!pParticleArrayOrg)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        p->ulType |= 1;
        return;
    }
    FoundOneValidParticle = 0;
    pParticleArray = pParticleArrayOrg;
    for (i = 0; i < p->GroupNumber; pParticleArray++, i++)
    {
        pParticleArray->fTransparency -= pParticleArray->fTransparencySpeed * g_fTimeDifference;
        if (pParticleArray->fTransparency > 0.0f)
        {
            FoundOneValidParticle = 1;
            for (j = 0; j < 4; j++)
            {
                CenteredPoints[j].xX = pParticleArray->Points[j].xX - pParticleArray->CenterPosition.xX;
                CenteredPoints[j].xY = pParticleArray->Points[j].xY - pParticleArray->CenterPosition.xY;
                CenteredPoints[j].xZ = pParticleArray->Points[j].xZ - pParticleArray->CenterPosition.xZ;
            }
            pParticleArray->Direction.xZ -= pParticleArray->f_GSpeed * g_fTimeDifference * 9.81f;
            pParticleArray->CenterPosition.xX += pParticleArray->Direction.xX * g_fTimeDifference;
            pParticleArray->CenterPosition.xY += pParticleArray->Direction.xY * g_fTimeDifference;
            pParticleArray->CenterPosition.xZ += pParticleArray->Direction.xZ * g_fTimeDifference;
            for (j = 0; j < 4; j++)
            {
                x = CenteredPoints[j].xX;
                y = CenteredPoints[j].xY;
                z = CenteredPoints[j].xZ;
                delta = pParticleArray->RotationAngles.xX * g_fTimeDifference;
                cos1 = (float)cos(delta);
                sin1 = (float)sin(delta);
                xx = x;
                yy = cos1 * y + sin1 * z;
                zz = cos1 * z - sin1 * y;
                delta = pParticleArray->RotationAngles.xY * g_fTimeDifference;
                cos1 = (float)cos(delta);
                sin1 = (float)sin(delta);
                x = cos1 * xx + sin1 * zz;
                z = cos1 * zz - sin1 * xx;
                delta = pParticleArray->RotationAngles.xZ * g_fTimeDifference;
                cos1 = (float)cos(delta);
                sin1 = (float)sin(delta);
                CenteredPoints[j].xX = sin1 * yy + cos1 * x;
                CenteredPoints[j].xY = cos1 * yy - sin1 * x;
                CenteredPoints[j].xZ = z;
            }
            for (j = 0; j < 4; j++)
            {
                pParticleArray->Points[j].xX = CenteredPoints[j].xX + pParticleArray->CenterPosition.xX;
                pParticleArray->Points[j].xY = CenteredPoints[j].xY + pParticleArray->CenterPosition.xY;
                pParticleArray->Points[j].xZ = CenteredPoints[j].xZ + pParticleArray->CenterPosition.xZ;
            }
        }
    }
    if (!FoundOneValidParticle)
        p->ulType |= 1;
}

void AGO2_DisplayForceField(struct AGO2_Part_* p)
{
    struct AGO2_BalloonPart_* pParticleArrayOrg;
    unsigned int i;
    struct AGO2_BalloonPart_* pParticleArray;

    pParticleArrayOrg = (struct AGO2_BalloonPart_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!pParticleArrayOrg)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        p->ulType |= 1;
    }
    else
    {
        i = 0;
        pParticleArray = pParticleArrayOrg;
        while (i < p->GroupNumber)
        {
            if (pParticleArray->fTransparency > 0.0f)
            {
                GLI_vSetGlobalAlpha(255.0f * pParticleArray->fTransparency);
                GLI_vDrawWorldQuadWithUVsOpt((struct GLD_tdstViewportAttributes_*)g_AGO2_p_stViewport,
                                             &pParticleArray->Points[0].xX,
                                             &pParticleArray->Points[1].xX,
                                             &pParticleArray->Points[2].xX,
                                             &pParticleArray->Points[3].xX,
                                             pParticleArray->VertexUVs[0][0],
                                             pParticleArray->VertexUVs[0][1],
                                             pParticleArray->VertexUVs[1][0],
                                             pParticleArray->VertexUVs[1][1],
                                             (struct GLI_tdstMaterial_*)p->pMaterial1);
                pParticleArray->HasBeenDisplayed = 1;
            }
            pParticleArray++;
            i++; }
    }
}

void AGO2_DisplayBalloon(struct AGO2_Part_* p)
{
    struct AGO2_BalloonPart_* pParticleArrayOrg;
    unsigned int i;
    struct AGO2_BalloonPart_* pParticleArray;

    pParticleArrayOrg = (struct AGO2_BalloonPart_*)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (!pParticleArrayOrg)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        p->ulType |= 1;
    }
    else
    {
        i = 0;
        pParticleArray = pParticleArrayOrg;
        while (i < p->GroupNumber)
        {
            if (pParticleArray->fTransparency > 0.0f)
            {
                GLI_vSetGlobalAlpha(pParticleArray->fTransparency);
                GLI_vDrawWorldQuadWithUVsOpt((struct GLD_tdstViewportAttributes_*)g_AGO2_p_stViewport,
                                             &pParticleArray->Points[0].xX,
                                             &pParticleArray->Points[1].xX,
                                             &pParticleArray->Points[2].xX,
                                             &pParticleArray->Points[3].xX,
                                             pParticleArray->VertexUVs[0][0],
                                             pParticleArray->VertexUVs[0][1],
                                             pParticleArray->VertexUVs[1][0],
                                             pParticleArray->VertexUVs[1][1],
                                             (struct GLI_tdstMaterial_*)p->pMaterial1);
                pParticleArray->HasBeenDisplayed = 1;
            }
            pParticleArray++;
            i++; }
    }
}

unsigned char AGO2_CreateIce(int unused, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber)
{
    p->Vector1.xX = xParam1;
    return 1;
}

void AGO2_ProcessIce(struct AGO2_Part_* p)
{
    p->ulType |= 1;
}

void FUN_004b7710(struct MTH3D_tdstVector_ *p_stDest, struct MTH3D_tdstVector_ *p_stSource)
{
    float x;
    struct MTH3D_tdstVector_ stTemp;

    x = p_stSource->xX;
    stTemp.xY = p_stSource->xY * 0.53186071f + p_stSource->xZ * 0.84683186f;
    stTemp.xZ = p_stSource->xZ * 0.53186071f - p_stSource->xY * 0.84683186f;
    p_stDest->xX = x * -0.4441306f - stTemp.xZ * 0.89596206f;
    p_stDest->xY = stTemp.xY;
    p_stDest->xZ = x * 0.89596206f - stTemp.xZ * -0.4441306f;
}

void DisplayIcePic(struct AGO2_Part_ *p, float radius, float smallRadius, struct MTH3D_tdstVector_ *Temp1, struct MTH3D_tdstVector_ *Temp2, struct MTH3D_tdstVector_ *Temp3)
{
    struct MTH3D_tdstVector_ DestVtx;
    struct MTH3D_tdstVector_ SourceVtx1;
    struct MTH3D_tdstVector_ SourceVtx2;
    struct MTH3D_tdstVector_ SourceVtx3;
    struct MTH3D_tdstVector_ R1;
    struct MTH3D_tdstVector_ R2;
    struct MTH3D_tdstVector_ R3;

    FUN_004b7710(&R1, Temp1);
    FUN_004b7710(&R2, Temp2);
    FUN_004b7710(&R3, Temp3);
    SourceVtx1.xX = p->Position.xX - R2.xX * smallRadius - R3.xX * smallRadius;
    SourceVtx1.xY = p->Position.xY - R2.xY * smallRadius - R3.xY * smallRadius;
    SourceVtx1.xZ = p->Position.xZ - R2.xZ * smallRadius - R3.xZ * smallRadius;
    SourceVtx2.xX = p->Position.xX - R2.xX * smallRadius + R3.xX * smallRadius;
    SourceVtx2.xY = p->Position.xY - R2.xY * smallRadius + R3.xY * smallRadius;
    SourceVtx2.xZ = p->Position.xZ - R2.xZ * smallRadius + R3.xZ * smallRadius;
    SourceVtx3.xX = p->Position.xX + R2.xX * smallRadius;
    SourceVtx3.xY = p->Position.xY + R2.xY * smallRadius;
    SourceVtx3.xZ = p->Position.xZ + R2.xZ * smallRadius;
    DestVtx.xX = p->Position.xX + R1.xX * radius;
    DestVtx.xY = p->Position.xY + R1.xY * radius;
    DestVtx.xZ = p->Position.xZ + R1.xZ * radius;
    GLI_vDrawWorldQuadWithUVsOpt((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, (float *)&SourceVtx1, (float *)&SourceVtx2, (float *)&SourceVtx3, (float *)&DestVtx, 0.0f, 0.0f, 1.0f, 1.0f, (struct GLI_tdstMaterial_ *)p->pMaterial1);
    GLI_vDrawWorldQuadWithUVsOpt((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, (float *)&SourceVtx2, (float *)&SourceVtx1, (float *)&DestVtx, (float *)&SourceVtx3, 0.0f, 0.0f, 1.0f, 1.0f, (struct GLI_tdstMaterial_ *)p->pMaterial1);
}

void AGO2_DisplayIce(struct AGO2_Part_* p)
{
    float radius;
    float smallRadius;
    struct MTH3D_tdstVector_ Temp1;
    struct MTH3D_tdstVector_ Temp2;
    struct MTH3D_tdstVector_ Temp3;

    radius = 1.5f * p->Vector1.xX;
    smallRadius = 0.25f * radius;

    MTH3D_M_vSetVectorElements(&Temp1, 0.0f, 0.0f, 1.0f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, 1.0f, 0.0f, 0.0f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, -1.0f, 0.0f, 0.0f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, 0.0f, 1.0f, 0.0f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, 0.0f, -1.0f, 0.0f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    radius = 0.9f * p->Vector1.xX;

    MTH3D_M_vSetVectorElements(&Temp1, 0.707f, 0.707f, 0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, -0.707f, 0.707f, 0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, 0.707f, -0.707f, 0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, -0.707f, -0.707f, 0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    radius = 1.2f * p->Vector1.xX;

    MTH3D_M_vSetVectorElements(&Temp1, 0.707f, 0.707f, -0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, -0.707f, -0.707f, -0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);
}

unsigned char AGO2_CreateForceField(unsigned int ulParticleType, struct AGO2_Part_ *p, struct AGO_V4D_ *Position, struct AGO_V4D_ *Direction, struct AGO_V4D_ *Vector1, struct AGO_V4D_ *Vector2, struct AGO_V4D_ *Vector3, struct AGO_V4D_ *Vector4, void *pMaterial1, void *pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_ *pLaunchingCharacter, unsigned int ParticleNumber)
{
    unsigned int i;
    unsigned int NumberOfParticlesCreated;
    struct AGO2_BalloonPart_ *pParticleArray;
    struct AGO2_BalloonPart_ *pParticleArrayOrg;
    float AngleNumSteps;
    float ZStep;
    float AngleStep;
    float delta;
    float cos1;
    float sin1;
    float cos2;
    float sin2;
    float z;
    float z2;
    float SqrtOneMinusSquaredZ;
    float SqrtOneMinusSquaredZ2;

    p->GroupNumber = ParticleNumber;
    p->hGroup = AGO2_MEM_Alloc(ParticleNumber * sizeof(struct AGO2_BalloonPart_));
    if (p->hGroup == 0)
    {
        p->GroupNumber = 0;
        p->ulType |= 1;
        return 0;
    }
    pParticleArrayOrg = (struct AGO2_BalloonPart_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    if (pParticleArrayOrg == NULL)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        return 0;
    }
    NumberOfParticlesCreated = 0;
    pParticleArray = pParticleArrayOrg;
    AngleNumSteps = Direction->xZ;
    ZStep = (25.0f - AngleNumSteps) * 0.02f;
    if (ZStep < 0.1f)
        ZStep = 0.1f;
    AngleStep = 6.2831855f / AngleNumSteps;
    for (z = -0.9f; z < 0.8f; z += ZStep)
    {
        z2 = z + ZStep;
        delta = 0.0f;
        SqrtOneMinusSquaredZ = (float)sqrt(1.0f - z * z);
        SqrtOneMinusSquaredZ2 = (float)sqrt(1.0f - z2 * z2);
        for (i = 0; (float)i < AngleNumSteps; delta += AngleStep, i++)
        {
            if (NumberOfParticlesCreated < p->GroupNumber)
            {
                cos1 = (float)cos(delta);
                sin1 = (float)sin(delta);
                cos2 = (float)cos(delta + AngleStep);
                sin2 = (float)sin(delta + AngleStep);
                pParticleArray->Points[0].xX = p->Position.xX + xParam1 * (cos1 * SqrtOneMinusSquaredZ);
                pParticleArray->Points[0].xY = p->Position.xY + xParam1 * (sin1 * SqrtOneMinusSquaredZ);
                pParticleArray->Points[0].xZ = p->Position.xZ + z * xParam1;
                pParticleArray->Points[1].xX = p->Position.xX + xParam1 * (cos2 * SqrtOneMinusSquaredZ);
                pParticleArray->Points[1].xY = p->Position.xY + xParam1 * (sin2 * SqrtOneMinusSquaredZ);
                pParticleArray->Points[1].xZ = p->Position.xZ + z * xParam1;
                pParticleArray->Points[2].xX = p->Position.xX + xParam1 * (cos2 * SqrtOneMinusSquaredZ2);
                pParticleArray->Points[2].xY = p->Position.xY + xParam1 * (sin2 * SqrtOneMinusSquaredZ2);
                pParticleArray->Points[2].xZ = p->Position.xZ + z2 * xParam1;
                pParticleArray->Points[3].xX = p->Position.xX + xParam1 * (cos1 * SqrtOneMinusSquaredZ2);
                pParticleArray->Points[3].xY = p->Position.xY + xParam1 * (sin1 * SqrtOneMinusSquaredZ2);
                pParticleArray->Points[3].xZ = p->Position.xZ + z2 * xParam1;
                pParticleArray->CenterPosition.xX = (pParticleArray->Points[0].xX + pParticleArray->Points[1].xX) * 0.5f;
                pParticleArray->CenterPosition.xY = (pParticleArray->Points[0].xY + pParticleArray->Points[1].xY) * 0.5f;
                pParticleArray->CenterPosition.xZ = (pParticleArray->Points[0].xZ + pParticleArray->Points[2].xZ) * 0.5f;
                pParticleArray->VertexUVs[0][0] = (cos1 + 1.0f) * 0.5f;
                pParticleArray->VertexUVs[0][1] = (z + 1.0f) * 0.5f;
                pParticleArray->VertexUVs[1][0] = (cos2 + 1.0f) * 0.5f;
                pParticleArray->VertexUVs[1][1] = (z2 + 1.0f) * 0.5f;
                pParticleArray->RotationAngles.xX = AGO2_M_xRand(-30.0f, 30.0f);
                pParticleArray->RotationAngles.xY = AGO2_M_xRand(-30.0f, 30.0f);
                pParticleArray->RotationAngles.xZ = AGO2_M_xRand(-30.0f, 30.0f);
                pParticleArray->fTransparency = xParam2;
                pParticleArray->fTransparencySpeed = xParam3;
                pParticleArray->HasBeenDisplayed = 0;
                pParticleArray->f_GSpeed = xParam4;
                pParticleArray++;
                NumberOfParticlesCreated++;
            }
        }
    }
    p->GroupNumber = NumberOfParticlesCreated;
    return 1;
}

void AGO2_ProcessForceField(struct AGO2_Part_ *p)
{
    struct AGO2_BalloonPart_ *pParticleArray;
    unsigned int i;
    unsigned int j;
    int FoundOneValidParticle;
    struct MTH3D_tdstVector_ CenteredPoints[4];
    float cos1;
    float sin1;
    float x;
    float y;

    pParticleArray = (struct AGO2_BalloonPart_ *)AGO2_MEM_GetPointerFromHandle(p->hGroup);
    FoundOneValidParticle = 0;
    if (pParticleArray == NULL)
    {
        printf("AGO2MEM DECONNE UN MAX !!!\n");
        p->ulType |= 1;
        return;
    }
    for (i = 0; i < p->GroupNumber; pParticleArray++, i++)
    {
        pParticleArray->fTransparency -= pParticleArray->fTransparencySpeed * g_fTimeDifference;
        cos1 = (float)cos(pParticleArray->f_GSpeed * g_fTimeDifference);
        sin1 = (float)sin(pParticleArray->f_GSpeed * g_fTimeDifference);
        if (pParticleArray->fTransparency > 0.0f)
        {
            FoundOneValidParticle = 1;
            for (j = 0; j < 4; j++)
            {
                CenteredPoints[j].xX = pParticleArray->Points[j].xX - p->Position.xX;
                CenteredPoints[j].xY = pParticleArray->Points[j].xY - p->Position.xY;
                CenteredPoints[j].xZ = pParticleArray->Points[j].xZ - p->Position.xZ;
                x = CenteredPoints[j].xX * cos1 + CenteredPoints[j].xY * sin1;
                y = CenteredPoints[j].xY * cos1 - CenteredPoints[j].xX * sin1;
                CenteredPoints[j].xX = x;
                CenteredPoints[j].xY = y;
            }
            for (j = 0; j < 4; j++)
            {
                pParticleArray->Points[j].xX = CenteredPoints[j].xX + p->Position.xX;
                pParticleArray->Points[j].xY = CenteredPoints[j].xY + p->Position.xY;
                pParticleArray->Points[j].xZ = CenteredPoints[j].xZ + p->Position.xZ;
            }
        }
    }
    if (!FoundOneValidParticle)
        p->ulType |= 1;
}

unsigned char AGO2_CreateCylinder(int unused, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber)
{
    p->Vector1.xX = xParam1;
    p->Vector1.xY = xParam2;
    return 1;
}

void AGO2_ProcessDieAtOnce(struct AGO2_Part_* p)
{
    p->ulType |= 1;
}

void AGO2_DisplayCylinder(struct AGO2_Part_ *p)
{
    float radius;
    float angle;
    float c1;
    float s1;
    struct AGO_V4D_ DirVect;
    struct AGO_V4D_ V1;
    struct AGO_V4D_ V2;
    struct AGO_V4D_ P1;
    struct AGO_V4D_ P2;
    struct AGO_V4D_ P3;
    struct AGO_V4D_ P4;
    struct AGO_V4D_ FirstP1;
    struct AGO_V4D_ FirstP2;
    float CurrentV;
    float OldV;

    radius = p->Vector1.xX;
    DirVect.xX = p->Direction.xX - p->Position.xX;
    DirVect.xY = p->Direction.xY - p->Position.xY;
    DirVect.xZ = p->Direction.xZ - p->Position.xZ;
    MTH3D_M_vNormalizeVector((struct MTH3D_tdstVector_ *)&DirVect, (struct MTH3D_tdstVector_ *)&DirVect);
    AGO_Define_OrthogonalVectors((struct MTH3D_tdstVector_ *)&DirVect, (struct MTH3D_tdstVector_ *)&V1, (struct MTH3D_tdstVector_ *)&V2);
    c1 = MTH_M_xMul(radius, (float)cos(0.0));
    s1 = MTH_M_xMul(radius, (float)sin(0.0));
    FirstP1.xX = P1.xX = p->Position.xX + (c1 * V1.xX + s1 * V2.xX);
    FirstP1.xY = P1.xY = p->Position.xY + (c1 * V1.xY + s1 * V2.xY);
    FirstP1.xZ = P1.xZ = p->Position.xZ + (c1 * V1.xZ + s1 * V2.xZ);
    FirstP2.xX = P2.xX = p->Direction.xX + (c1 * V1.xX + s1 * V2.xX);
    FirstP2.xY = P2.xY = p->Direction.xY + (c1 * V1.xY + s1 * V2.xY);
    FirstP2.xZ = P2.xZ = p->Direction.xZ + (c1 * V1.xZ + s1 * V2.xZ);
    OldV = 0.0f;
    CurrentV = 0.0f;
    angle = 0.628f;
    while (angle < 6.0f)
    {
        CurrentV += 0.1f;
        c1 = radius * cos(angle);
        s1 = radius * sin(angle);
        P3.xX = p->Position.xX + (c1 * V1.xX + s1 * V2.xX);
        P3.xY = p->Position.xY + (c1 * V1.xY + s1 * V2.xY);
        P3.xZ = p->Position.xZ + (c1 * V1.xZ + s1 * V2.xZ);
        P4.xX = p->Direction.xX + (c1 * V1.xX + s1 * V2.xX);
        P4.xY = p->Direction.xY + (c1 * V1.xY + s1 * V2.xY);
        P4.xZ = p->Direction.xZ + (c1 * V1.xZ + s1 * V2.xZ);
        GLI_vDrawWorldQuadWithUVsOpt((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, (struct MTH3D_tdstVector_ *)&P3, (struct MTH3D_tdstVector_ *)&P1, (struct MTH3D_tdstVector_ *)&P2, (struct MTH3D_tdstVector_ *)&P4, CurrentV, 0.0f, OldV, 1.0f, (struct GLI_tdstMaterial_ *)p->pMaterial1);
        P1.xX = P3.xX;
        P1.xY = P3.xY;
        P1.xZ = P3.xZ;
        P2.xX = P4.xX;
        P2.xY = P4.xY;
        P2.xZ = P4.xZ;
        OldV = CurrentV;
        angle += 0.628f;
    }
    GLI_vDrawWorldQuadWithUVsOpt((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, (struct MTH3D_tdstVector_ *)&FirstP1, (struct MTH3D_tdstVector_ *)&P1, (struct MTH3D_tdstVector_ *)&P2, (struct MTH3D_tdstVector_ *)&FirstP2, CurrentV + 0.1f, 0.0f, CurrentV, 1.0f, (struct GLI_tdstMaterial_ *)p->pMaterial1);
}

void AGO2_DisplayAuraStorm(struct AGO2_Part_ *p)
{
    struct MTH3D_tdstVector_ P3;
    struct MTH3D_tdstVector_ P4;
    struct MTH3D_tdstVector_ PMID;
    struct MTH3D_tdstVector_ PMIDHIGH;
    struct MTH3D_tdstVector_ P1;
    struct MTH3D_tdstVector_ P2;
    struct MTH3D_tdstVector_ P5;
    struct MTH3D_tdstVector_ P6;
    unsigned int i;
    float radius;
    float anglex;
    float anglez;
    float anglex2;
    float anglez2;
    float c1, s1, c2, s2, c3, s3, c4, s4;
    float time;
    struct MTH3D_tdstVector_ base;
    float fi;
    int HalfSphere;

    time = 0.1f * g_ffFrameTime;
    fi = 0.0f;
    radius = 0.57735026f * p->Vector1.xX;
    if (p->Vector1.xY != 0.0f)
        HalfSphere = 1;
    else
        HalfSphere = 0;

    base.xX = p->Position.xX;
    base.xY = p->Position.xY;
    base.xZ = p->Position.xZ;

    for (i = 0; i < 50; i++)
    {
        anglex = 0.9f * time + 0.1354f * fi;
        anglez = 0.81112f * time + 0.2321f * fi;

        anglex2 = anglex + 0.02f * COS(time + fi);
        anglez2 = anglez + 0.02f * SIN(time + fi);

        anglex -= FRAC(anglex);
        anglez -= FRAC(anglez);
        anglex2 -= FRAC(anglex2);
        anglez2 -= FRAC(anglez2);
        anglex *= 6.283f;
        anglez *= 6.283f;
        anglex2 *= 6.283f;
        anglez2 *= 6.283f;

        c1 = COS(anglex);
        s1 = SIN(anglex);
        c2 = COS(anglez);
        s2 = SIN(anglez);
        c3 = COS(anglex2);
        s3 = SIN(anglex2);
        c4 = COS(anglez2);
        s4 = SIN(anglez2);

        P1.xX = (radius * ((c1 * (c2 + s2)) + s1));
        P1.xY = (radius * ((c1 - (s1 * c2)) - (s1 * s2)));
        P1.xZ = (radius * (c2 - s2));
        P2.xX = (radius * ((c3 * (c4 + s4)) + s3));
        P2.xY = (radius * ((c3 - (s3 * c4)) - (s3 * s4)));
        P2.xZ = (radius * (c4 - s4));
        if (HalfSphere)
        {
            P1.xZ = (float)fabs(P1.xZ);
            P2.xZ = (float)fabs(P2.xZ);
        }

        P5.xX = P1.xX + base.xX;
        P5.xY = P1.xY + base.xY;
        P5.xZ = P1.xZ + base.xZ;
        P6.xX = P2.xX + base.xX;
        P6.xY = P2.xY + base.xY;
        P6.xZ = P2.xZ + base.xZ;

        P3.xX = P1.xX * 10.0f + base.xX;
        P3.xY = P1.xY * 10.0f + base.xY;
        P3.xZ = P1.xZ * 10.0f + base.xZ;
        P4.xX = P2.xX * 10.0f + base.xX;
        P4.xY = P2.xY * 10.0f + base.xY;
        P4.xZ = P2.xZ * 10.0f + base.xZ;

        PMID.xX = (P6.xX + P5.xX) * 0.5f;
        PMID.xY = (P6.xY + P5.xY) * 0.5f;
        PMID.xZ = (P6.xZ + P5.xZ) * 0.5f;
        PMIDHIGH.xX = (P4.xX + P3.xX) * 0.5f;
        PMIDHIGH.xY = (P4.xY + P3.xY) * 0.5f;
        PMIDHIGH.xZ = (P4.xZ + P3.xZ) * 0.5f;

        anglex = (COS(0.1354f * fi));
        anglex += (0.81100f * time);
        GLI_vSetGlobalAlpha(((anglex - FRAC(anglex)) * 128.0f));

        GLI_vDrawWorldTwoTrianglesWithUVs((struct GLD_tdstViewportAttributes_ *)g_AGO2_p_stViewport, (float *)&P3, (float *)&PMIDHIGH, (float *)&PMID, 0.0f, 1.0f, 0.5f, 0.0f, (float *)&PMIDHIGH, (float *)&P4, (float *)&PMID, 0.5f, 1.0f, 1.0f, 0.0f, (struct GLI_tdstMaterial_ *)p->pMaterial1);

        fi += 1.0f;
    }
}

unsigned int AGO2_MEM_Alloc(unsigned int Size)
{
    unsigned int i;
    unsigned int TempSize;
    unsigned int* Pointer;
    unsigned int MinZone;
    unsigned int MinDifference;
    unsigned int j;
    unsigned int Difference;

    if (g_AGO2_MEM_NbOfAllocatedBlocs >= 5000)
    {
        printf("AGO2 : Too many allocations done !!\n");
        return 0;
    }

    TempSize = (Size + 0x1F) & 0xFFFFFFF0;

    for (i = 0; i < g_AGO2_MEM_NumberOfFreeZones && g_AGO2_MEM_FreeZones[i].Size < TempSize; i++);

    if (i == g_AGO2_MEM_NumberOfFreeZones)
    {
        if (g_AGO2_MEM_NumberOfFreeZones <= 1)
            return 0;
        AGO2_MEM_Shrink();
        return AGO2_MEM_Alloc(Size);
    }

    MinDifference = g_AGO2_MEM_FreeZones[i].Size - TempSize;
    MinZone = i;
    for (j = i + 1; j < g_AGO2_MEM_NumberOfFreeZones; j++)
    {
        if (g_AGO2_MEM_FreeZones[j].Size < TempSize)
        {
            Difference = g_AGO2_MEM_FreeZones[j].Size - TempSize;
            if (Difference < MinDifference)
            {
                MinDifference = Difference;
                MinZone = j;
            }
        }
    }

    g_AGO2_MEM_HandleDescriptors[g_AGO2_MEM_NbOfAllocatedBlocs].Pointer = g_AGO2_MEM_FreeZones[MinZone].pStart;
    memset((void*)g_AGO2_MEM_HandleDescriptors[g_AGO2_MEM_NbOfAllocatedBlocs].Pointer, 0, TempSize);
    g_AGO2_MEM_HandleDescriptors[g_AGO2_MEM_NbOfAllocatedBlocs].Handle = g_AGO2_MEM_CurrentHandle;
    g_AGO2_MEM_HandleDescriptors[g_AGO2_MEM_NbOfAllocatedBlocs].Size = TempSize;
    Pointer = (unsigned int*)g_AGO2_MEM_HandleDescriptors[g_AGO2_MEM_NbOfAllocatedBlocs].Pointer;
    *Pointer = g_AGO2_MEM_CurrentHandle;
    *(Pointer + 1) = TempSize;
    g_AGO2_MEM_FreeZones[MinZone].pStart += TempSize;
    g_AGO2_MEM_FreeZones[MinZone].Size -= TempSize;
    g_AGO2_MEM_NbOfAllocatedBlocs++;
    g_AGO2_MEM_CurrentHandle++;
    return g_AGO2_MEM_CurrentHandle - 1;
}
