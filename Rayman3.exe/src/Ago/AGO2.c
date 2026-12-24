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

#define MTH3D_M_xInvNormVector( VectA )                                         \
                        MTH_M_xInvSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )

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

#define AGO2_M_vCrossProductVector(p_stDst, p_stA, p_stB) { (p_stDst)->xX = AGO2_xMulSubMul((p_stA)->xY, (p_stB)->xZ, (p_stA)->xZ, (p_stB)->xY); (p_stDst)->xY = AGO2_xMulSubMul((p_stA)->xZ, (p_stB)->xX, (p_stA)->xX, (p_stB)->xZ); (p_stDst)->xZ = AGO2_xMulSubMul((p_stA)->xX, (p_stB)->xY, (p_stA)->xY, (p_stB)->xX); }

#define AGO2_M_xRand(xMin, xMax) (FLOAT_RANGED_RANDOM((xMin), (xMax)))

unsigned int AGO2_MEM_Alloc(unsigned int Size);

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

unsigned char AGO2_CreateFFRing(int unused, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber)
{
    (void)unused;
    p->xSize[0] = xParam1;
    p->xSize[1] = 1.0f;
    p->xTransparency = 255.0f;
    return 1;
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
