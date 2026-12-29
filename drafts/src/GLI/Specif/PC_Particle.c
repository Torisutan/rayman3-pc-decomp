#include "GLI.h"
#include "MAT.h"
#include "GLD.h"
#include "MTH.h"
#include "ago.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DrawMat.h"

extern struct MAT_tdstTransformation_ GLI_g_stInvertedCameraMatrix;

void FUN_00590b20(struct _Toby_Part_ *p_stSegment);

float DAT_007e3a60[4];
float DAT_007e3a70[4];

void GLI_vPrepareDisplayingAGOs(struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    MAT_fn_vInvert(&GLI_g_stInvertedCameraMatrix, &(*(struct GLI_tdstCamera_ **)_p_stViewport->p_vSpecificToXD)->stMatrix);
    DAT_007e3a70[0] = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xX;
    DAT_007e3a70[1] = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xY;
    DAT_007e3a70[2] = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xZ;
    DAT_007e3a60[0] = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xX;
    DAT_007e3a60[1] = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xY;
    DAT_007e3a60[2] = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xZ;
    DAT_007e3a60[3] = 0.0f;
    DAT_007e3a70[3] = 0.0f;
}

void GLI_v_DisplayTobies(struct GLD_tdstViewportAttributes_ *p_stViewport)
{
    unsigned int i, j;

    if (AGO_g_TobyMaterial)
    {
        GLI_vPrepareDisplayingAGOs(p_stViewport);
        GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
        GLI_vEndWorldSprites();
        GLI_BIG_GLOBALS->hCurrentMaterial = AGO_g_TobyMaterial;
        GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
        GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBFF;
        GLI_BIG_GLOBALS->lCurrentDrawMask = 0xFFFFFBFF;
        FUN_00494e50();
        FUN_0047cdc0();
        GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
        if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
        {
            FUN_0047e9b0();
            FUN_0047ea10();
        }
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &DAT_005c0338)))
            return;
        for (i = 0; i < 5; i++)
        {
            if (Toby_g_Container->pTobies[i].pSegments && MTH_M_bDifferent(Toby_g_Container->pTobies[i].fTransparency, 0.0f))
                GLI_BIG_GLOBALS->xGlobalAlpha = Toby_g_Container->pTobies[i].fTransparency;
            for (j = 0; j < Toby_g_Container->pTobies[i].NbActualSegments; j++)
                FUN_00590b20(&Toby_g_Container->pTobies[i].pSegments[j]);
        }
    }
}

void FUN_005909e0(float *p_fDest, float *p_fA, float *p_fB)
{
    p_fDest[0] = p_fA[0] - p_fB[0];
    p_fDest[1] = p_fA[1] - p_fB[1];
    p_fDest[2] = p_fA[2] - p_fB[2];
}

void FUN_00590a10(float *p_fDest, float *p_fA, float *p_fB)
{
    p_fDest[0] = p_fA[0] + p_fB[0];
    p_fDest[1] = p_fA[1] + p_fB[1];
    p_fDest[2] = p_fA[2] + p_fB[2];
}

float FUN_00590a40(float *p_fA, float *p_fB)
{
    return p_fA[0] * p_fB[0] + p_fA[1] * p_fB[1] + p_fA[2] * p_fB[2];
}

void FUN_00590a60(float *p_fDest, float *p_fA)
{
    float fNorm = FUN_00590a40(p_fA, p_fA);

    if (fNorm > 0.0f)
        fNorm = 1.0f / fNorm;
    else
        fNorm = 1.0f;
    p_fDest[0] = fNorm * p_fA[0];
    p_fDest[1] = fNorm * p_fA[1];
    p_fDest[2] = fNorm * p_fA[2];
}

void FUN_00590ab0(float *p_fDest, float *p_fA, float *p_fB)
{
    float fX, fY, fZ;

    fX = p_fA[1] * p_fB[2] - p_fA[2] * p_fB[1];
    fY = p_fA[2] * p_fB[0] - p_fA[0] * p_fB[2];
    fZ = p_fA[0] * p_fB[1] - p_fA[1] * p_fB[0];
    p_fDest[0] = fX;
    p_fDest[1] = fY;
    p_fDest[2] = fZ;
}

void FUN_00590af0(float *p_fDest, float *p_fA, float fScale)
{
    p_fDest[0] = p_fA[0] * fScale;
    p_fDest[1] = p_fA[1] * fScale;
    p_fDest[2] = p_fA[2] * fScale;
}
#include <math.h>
#include "GLI/Specif/PC_DeviceState.h"
#define C_SpriteVertices 4000

extern long              GLI_g_lCurrentVertexBuffer;
extern IDirect3DVertexBuffer8 *GLI_g_p_stDynamicVertexBuffer;
extern GLI_tdstSpriteVertex *DAT_007eb1ec;
extern unsigned long     DAT_007eb1f0;
extern unsigned long     DAT_005f5dec;
extern BOOL              DAT_005f5e30;
extern D3DMATRIX         DAT_005c0338;

void GLI_vEndWorldSprites(void);
void FUN_0047cdc0(void);
void FUN_0047e9b0(void);
void FUN_0047ea10(void);
void FUN_00494e50(void);

#define GLI_M_vLockSpriteVertices(_lNb) \
    if (((DAT_007eb1f0 + (_lNb)) & ~3) <= C_SpriteVertices) \
    { \
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&DAT_007eb1ec, D3DLOCK_NOOVERWRITE))) \
        { \
            DAT_007eb1ec = NULL; \
            return; \
        } \
    } \
    else \
    { \
        GLI_g_lCurrentVertexBuffer = 1 - GLI_g_lCurrentVertexBuffer; \
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&DAT_007eb1ec, D3DLOCK_DISCARD))) \
        { \
            DAT_007eb1ec = NULL; \
            return; \
        } \
        DAT_007eb1f0 = 0; \
        DAT_005f5dec = 0; \
    }

#define GLI_M_vResetTextureTransform() \
    if (DAT_005f5e30) \
    { \
        if (DAT_007eb020[0].xTextureTransformFlags != 0.0f) \
        { \
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE); \
            DAT_007eb020[0].xTextureTransformFlags = 0.0f; \
        } \
        DAT_005f5e30 = FALSE; \
    }

#define TOBY_M_vAddVertex(_xX, _xY, _xZ, _xU, _xV, _ulColor) \
    p_stVertex->ulColor = _ulColor; \
    p_stVertex->xU = _xU; \
    p_stVertex->xV = _xV; \
    p_stVertex->stPosition.xX = _xX; \
    p_stVertex->stPosition.xY = _xY; \
    p_stVertex->stPosition.xZ = _xZ; \
    p_stVertex++

void FUN_00590b20(struct _Toby_Part_ *p_stSegment)
{
    float vPos[4], vMinus[4], vPlus[4], vV1[4], vV2[4], vV3[4], vSide1[4], vSide2[4], vV4[4];
    float fLength, fTime, fU0, fU1;
    unsigned long ulNbTriangles;
    GLI_tdstSpriteVertex *p_stVertex;

    FUN_005909e0(vV1, p_stSegment->pStart, p_stSegment->pEnd);
    fLength = FUN_00590a40(vV1, vV1);
    if (fLength > 0.0f)
        fLength = MTH_M_xSqrt(fLength) * 0.05f;
    fLength = (float)(unsigned long)(fLength + 1.0f);

    fTime = (float)fabs(g_ffFrameTime);
    fU0 = fTime - (float)(unsigned long)fTime;
    fU1 = fU0 + fLength;
    GLI_M_vLockSpriteVertices(4000);
    p_stVertex = &DAT_007eb1ec[DAT_007eb1f0];
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1], p_stSegment->pStart[2] - 1.0f, fU0, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1], p_stSegment->pStart[2] + 1.0f, fU0, 1.0f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1], p_stSegment->pEnd[2] + 1.0f, fU1, 1.0f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1], p_stSegment->pStart[2] - 1.0f, fU0, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1], p_stSegment->pEnd[2] + 1.0f, fU1, 1.0f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1], p_stSegment->pEnd[2] - 1.0f, fU1, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1] - 1.0f, p_stSegment->pStart[2], fU0, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1] + 1.0f, p_stSegment->pStart[2], fU0, 1.0f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1] + 1.0f, p_stSegment->pEnd[2], fU1, 1.0f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1] - 1.0f, p_stSegment->pStart[2], fU0, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1] + 1.0f, p_stSegment->pEnd[2], fU1, 1.0f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1] - 1.0f, p_stSegment->pEnd[2], fU1, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0] - 1.0f, p_stSegment->pStart[1], p_stSegment->pStart[2], fU0, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0] + 1.0f, p_stSegment->pStart[1], p_stSegment->pStart[2], fU0, 1.0f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0] + 1.0f, p_stSegment->pEnd[1], p_stSegment->pEnd[2], fU1, 1.0f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0] - 1.0f, p_stSegment->pStart[1], p_stSegment->pStart[2], fU0, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0] + 1.0f, p_stSegment->pEnd[1], p_stSegment->pEnd[2], fU1, 1.0f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0] - 1.0f, p_stSegment->pEnd[1], p_stSegment->pEnd[2], fU1, 0.75f, 0x30101010);

    fTime = fabs(g_ffFrameTime) * 0.8f;
    fU0 = fTime - (unsigned long)fTime;
    fU1 = fLength + fU0;
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1], p_stSegment->pStart[2] - 0.7f, fU0, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1], p_stSegment->pStart[2] + 0.7f, fU0, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1], p_stSegment->pEnd[2] + 0.7f, fU1, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1], p_stSegment->pStart[2] - 0.7f, fU0, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1], p_stSegment->pEnd[2] + 0.7f, fU1, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1], p_stSegment->pEnd[2] - 0.7f, fU1, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1] - 0.7f, p_stSegment->pStart[2], fU0, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1] + 0.7f, p_stSegment->pStart[2], fU0, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1] + 0.7f, p_stSegment->pEnd[2], fU1, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1] - 0.7f, p_stSegment->pStart[2], fU0, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1] + 0.7f, p_stSegment->pEnd[2], fU1, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1] - 0.7f, p_stSegment->pEnd[2], fU1, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0] - 0.7f, p_stSegment->pStart[1], p_stSegment->pStart[2], fU0, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0] + 0.7f, p_stSegment->pStart[1], p_stSegment->pStart[2], fU0, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0] + 0.7f, p_stSegment->pEnd[1], p_stSegment->pEnd[2], fU1, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0] - 0.7f, p_stSegment->pStart[1], p_stSegment->pStart[2], fU0, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0] + 0.7f, p_stSegment->pEnd[1], p_stSegment->pEnd[2], fU1, 0.75f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0] - 0.7f, p_stSegment->pEnd[1], p_stSegment->pEnd[2], fU1, 0.5f, 0x30101010);

    fTime = fabs(g_ffFrameTime) * 1.5f;
    fU0 = fTime - (unsigned long)fTime;
    fU1 = fLength + fU0;
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1], p_stSegment->pStart[2] - 0.8f, fU0, 0.25f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1], p_stSegment->pStart[2] + 0.8f, fU0, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1], p_stSegment->pEnd[2] + 0.8f, fU1, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1], p_stSegment->pStart[2] - 0.8f, fU0, 0.25f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1], p_stSegment->pEnd[2] + 0.8f, fU1, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1], p_stSegment->pEnd[2] - 0.8f, fU1, 0.25f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1] - 0.8f, p_stSegment->pStart[2], fU0, 0.25f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1] + 0.8f, p_stSegment->pStart[2], fU0, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1] + 0.8f, p_stSegment->pEnd[2], fU1, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0], p_stSegment->pStart[1] - 0.8f, p_stSegment->pStart[2], fU0, 0.25f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1] + 0.8f, p_stSegment->pEnd[2], fU1, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0], p_stSegment->pEnd[1] - 0.8f, p_stSegment->pEnd[2], fU1, 0.25f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0] - 0.8f, p_stSegment->pStart[1], p_stSegment->pStart[2], fU0, 0.25f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0] + 0.8f, p_stSegment->pStart[1], p_stSegment->pStart[2], fU0, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0] + 0.8f, p_stSegment->pEnd[1], p_stSegment->pEnd[2], fU1, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pStart[0] - 0.8f, p_stSegment->pStart[1], p_stSegment->pStart[2], fU0, 0.25f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0] + 0.8f, p_stSegment->pEnd[1], p_stSegment->pEnd[2], fU1, 0.5f, 0x30101010);
    TOBY_M_vAddVertex(p_stSegment->pEnd[0] - 0.8f, p_stSegment->pEnd[1], p_stSegment->pEnd[2], fU1, 0.25f, 0x30101010);
    ulNbTriangles = 18;

    {
        float fTime, fU0, fU1, fNb, f;

        fTime = fabs(g_ffFrameTime) * 1.5f;
        fTime = fTime - (unsigned long)fTime;
        fU0 = fTime - (float)(unsigned long)(fTime / 0.2f) * 0.2f;
        fU1 = fU0 + fLength;
        fNb = (fLength / 0.2f);
        FUN_005909e0(vSide2, p_stSegment->pEnd, p_stSegment->pStart);
        FUN_00590a60(vSide2, vSide2);
        vSide1[0] = vSide1[1] = vSide1[3] = 0.0f;
        vSide1[2] = 1.0f;
        FUN_00590ab0(vV1, vSide2, vSide1);
        FUN_00590ab0(vV2, vSide2, vV1);
        FUN_00590af0(vSide1, vV1, 0.6f);
        FUN_00590af0(vSide2, vV2, 0.6f);
        for (f = 0.0f; f <= fNb; f += 0.2f)
        {
            if (f >= fU0 && f <= fU1)
            {
                FUN_005909e0(vPos, p_stSegment->pEnd, p_stSegment->pStart);
                FUN_00590af0(vPos, vPos, (f - fU0) / (fU1 - fU0));
                FUN_00590a10(vPos, vPos, p_stSegment->pStart);
                FUN_00590a10(vPlus, vSide1, vSide2);
                FUN_005909e0(vMinus, vSide1, vSide2);
                TOBY_M_vAddVertex(vPos[0] - vPlus[0], vPos[1] - vPlus[1], vPos[2] - vPlus[2], 0.0f, 0.0f, 0x20808080);
                TOBY_M_vAddVertex(vPos[0] + vMinus[0], vPos[1] + vMinus[1], vPos[2] + vMinus[2], 0.0f, 0.25f, 0x20808080);
                TOBY_M_vAddVertex(vPos[0] + vPlus[0], vPos[1] + vPlus[1], vPos[2] + vPlus[2], 0.25f, 0.25f, 0x20808080);
                TOBY_M_vAddVertex(vPos[0] - vPlus[0], vPos[1] - vPlus[1], vPos[2] - vPlus[2], 0.0f, 0.0f, 0x20808080);
                TOBY_M_vAddVertex(vPos[0] + vPlus[0], vPos[1] + vPlus[1], vPos[2] + vPlus[2], 0.25f, 0.25f, 0x20808080);
                TOBY_M_vAddVertex(vPos[0] - vMinus[0], vPos[1] - vMinus[1], vPos[2] - vMinus[2], 0.25f, 0.0f, 0x20808080);
                ulNbTriangles += 2;
            }
        }
    }

    {
        float fTime, fU0, fU1, fNb, f, fAngle;

        fTime = fabs(g_ffFrameTime) * 0.5f;
        fTime = fTime - (unsigned long)fTime + 0.213333f;
        fU0 = (fTime - (float)(unsigned long)(fTime / 0.3f) * 0.3f);
        fU1 = fU0 + fLength;
        fNb = (fLength / 0.3f);
        FUN_005909e0(vV2, p_stSegment->pEnd, p_stSegment->pStart);
        FUN_00590a60(vV2, vV2);
        vV3[0] = vV3[1] = vV3[3] = 0.0f;
        vV3[2] = 1.0f;
        FUN_00590ab0(vV1, vV2, vV3);
        FUN_00590ab0(vV3, vV2, vV1);
        FUN_00590af0(vV1, vV1, 1.2f);
        FUN_00590af0(vV3, vV3, 1.2f);
        FUN_00590af0(vSide1, DAT_007e3a70, 0.07f);
        FUN_00590af0(vSide2, DAT_007e3a60, 0.07f);
        for (f = 0.0f; f <= fNb; f += 0.3f)
        {
            if (f >= fU0 && f <= fU1)
            {
                FUN_005909e0(vPos, p_stSegment->pEnd, p_stSegment->pStart);
                FUN_00590af0(vPos, vPos, (f - fU0) / (fU1 - fU0));
                FUN_00590a10(vPos, vPos, p_stSegment->pStart);
                fAngle = vPos[0] + vPos[1] + vPos[2];
                FUN_00590af0(vV2, vV1, MTH_M_xCos(fAngle));
                FUN_00590af0(vV4, vV3, MTH_M_xSin(fAngle));
                FUN_00590a10(vPos, vPos, vV2);
                FUN_00590a10(vPos, vPos, vV4);
                FUN_00590a10(vPlus, vSide1, vSide2);
                FUN_005909e0(vMinus, vSide1, vSide2);
                TOBY_M_vAddVertex(vPos[0] - vPlus[0], vPos[1] - vPlus[1], vPos[2] - vPlus[2], 0.5f, 0.0f, 0x80404040);
                TOBY_M_vAddVertex(vPos[0] + vMinus[0], vPos[1] + vMinus[1], vPos[2] + vMinus[2], 0.5f, 0.25f, 0x80404040);
                TOBY_M_vAddVertex(vPos[0] + vPlus[0], vPos[1] + vPlus[1], vPos[2] + vPlus[2], 0.75f, 0.25f, 0x80404040);
                TOBY_M_vAddVertex(vPos[0] - vPlus[0], vPos[1] - vPlus[1], vPos[2] - vPlus[2], 0.5f, 0.0f, 0x80404040);
                TOBY_M_vAddVertex(vPos[0] + vPlus[0], vPos[1] + vPlus[1], vPos[2] + vPlus[2], 0.75f, 0.25f, 0x80404040);
                TOBY_M_vAddVertex(vPos[0] - vMinus[0], vPos[1] - vMinus[1], vPos[2] - vMinus[2], 0.75f, 0.0f, 0x80404040);
                ulNbTriangles += 2;
            }
        }
    }

    {
        float fTime, fU0, fU1, fNb, f, fAngle;

        fTime = fabs(g_ffFrameTime) * 0.3f;
        fTime = fTime - (unsigned long)fTime + 0.13333f;
        fU0 = (fTime - (float)(unsigned long)(fTime / 0.25f) * 0.25f);
        fU1 = fU0 + fLength;
        fNb = (fLength / 0.25f);
        FUN_005909e0(vV2, p_stSegment->pEnd, p_stSegment->pStart);
        FUN_00590a60(vV2, vV2);
        vV1[0] = vV1[1] = vV1[3] = 0.0f;
        vV1[2] = 1.0f;
        FUN_00590ab0(vV3, vV2, vV1);
        FUN_00590ab0(vV1, vV2, vV3);
        FUN_00590af0(vV3, vV3, 1.2f);
        FUN_00590af0(vV1, vV1, 1.2f);
        FUN_00590af0(vSide1, DAT_007e3a70, 0.05f);
        FUN_00590af0(vSide2, DAT_007e3a60, 0.05f);
        for (f = 0.0f; f <= fNb; f += 0.25f)
        {
            if (f >= fU0 && f <= fU1)
            {
                FUN_005909e0(vPos, p_stSegment->pEnd, p_stSegment->pStart);
                FUN_00590af0(vPos, vPos, (f - fU0) / (fU1 - fU0));
                FUN_00590a10(vPos, vPos, p_stSegment->pStart);
                fAngle = (vPos[0] + vPos[1] + vPos[2]) * 1.54f;
                FUN_00590af0(vV4, vV3, MTH_M_xSin(fAngle));
                FUN_00590af0(vV2, vV1, MTH_M_xCos(fAngle));
                FUN_00590a10(vPos, vPos, vV4);
                FUN_00590a10(vPos, vPos, vV2);
                FUN_00590a10(vPlus, vSide1, vSide2);
                FUN_005909e0(vMinus, vSide1, vSide2);
                TOBY_M_vAddVertex(vPos[0] - vPlus[0], vPos[1] - vPlus[1], vPos[2] - vPlus[2], 0.25f, 0.0f, 0x80404040);
                TOBY_M_vAddVertex(vPos[0] + vMinus[0], vPos[1] + vMinus[1], vPos[2] + vMinus[2], 0.25f, 0.25f, 0x80404040);
                TOBY_M_vAddVertex(vPos[0] + vPlus[0], vPos[1] + vPlus[1], vPos[2] + vPlus[2], 0.5f, 0.25f, 0x80404040);
                TOBY_M_vAddVertex(vPos[0] - vPlus[0], vPos[1] - vPlus[1], vPos[2] - vPlus[2], 0.25f, 0.0f, 0x80404040);
                TOBY_M_vAddVertex(vPos[0] + vPlus[0], vPos[1] + vPlus[1], vPos[2] + vPlus[2], 0.5f, 0.25f, 0x80404040);
                TOBY_M_vAddVertex(vPos[0] - vMinus[0], vPos[1] - vMinus[1], vPos[2] - vMinus[2], 0.5f, 0.0f, 0x80404040);
                ulNbTriangles += 2;
            }
        }
    }

    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(GLI_tdstSpriteVertex));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, DAT_007eb1f0, ulNbTriangles);
    DAT_007eb1f0 += 3 * ulNbTriangles;
    DAT_005f5dec += 3 * ulNbTriangles;
}
