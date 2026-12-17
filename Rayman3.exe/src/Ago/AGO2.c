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

#define AGO2_M_vCrossProductVector(p_stDst, p_stA, p_stB) { (p_stDst)->xX = AGO2_xMulSubMul((p_stA)->xY, (p_stB)->xZ, (p_stA)->xZ, (p_stB)->xY); (p_stDst)->xY = AGO2_xMulSubMul((p_stA)->xZ, (p_stB)->xX, (p_stA)->xX, (p_stB)->xZ); (p_stDst)->xZ = AGO2_xMulSubMul((p_stA)->xX, (p_stB)->xY, (p_stA)->xY, (p_stB)->xX); }

#define AGO2_M_xRand(xMin, xMax) (FLOAT_RANGED_RANDOM((xMin), (xMax)))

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
