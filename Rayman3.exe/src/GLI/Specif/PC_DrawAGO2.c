#include "GLI.h"
#include "AI.h"
#include "HMU.h"
#include "SPO.h"
#include "GLI/Specif/cache.h"
#include "GLI/Specif/mater_st.h"
#include "GEO.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GAM.h"
#include "MTH.h"
#include "MAT.h"
#include "AGO.h"

struct AGO2_RainParticle_
{
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    float xTransparency;
    unsigned int Flags;
    unsigned int Pads[2];
};

struct AGO2_LeavesParticle_
{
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

struct AGO2_BeeParticle_
{
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    float xTransparency;
    unsigned int Flags;
    int Pads[2];
    struct AGO_V4D_ PreviousPosition;
    struct AGO_V4D_ Parameters;
};

#define C_Quads 2000

extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern unsigned long     DAT_00637dbc;
extern IDirect3DVertexBuffer8  *DAT_00637dc0;
extern IDirect3DIndexBuffer8   *DAT_00637dc4;
extern struct GLI_tdstMaterial_ *DAT_00637dc8;
extern GLI_tdstSpriteVertex    *DAT_007e6410;
extern GLI_tdstSpriteVertex    *DAT_007e6414;
extern struct MTH3D_tdstVector_ GLI_g_stXVect;
extern struct MTH3D_tdstVector_ GLI_g_stYVect;

IDirect3DVertexBuffer8 *FUN_0048efc0(long lNbVertices);
IDirect3DIndexBuffer8 *FUN_0048f020(long lNbVertices);
void GLI_v_CalculateInverseCamMat(struct MAT_tdstTransformation_ *p_stInverse, struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_0047fe10(void);
void FUN_00485e60(struct GLI_tdstMaterial_ *hMaterial);

__inline float GLI_xRandom(float xMin, float xMax)
{
    return xMin + (xMax - xMin) * (float)rand() / RAND_MAX;
}

void GLI_v_StartDrawingRain(struct GLD_tdstViewportAttributes_ *pViewport)
{
    D3DMATRIX stMatrix;

    stMatrix.m[0][1] = stMatrix.m[0][2] = stMatrix.m[0][3] = stMatrix.m[1][0] = stMatrix.m[1][2] = stMatrix.m[1][3] = 0.0f;
    stMatrix.m[2][0] = stMatrix.m[2][1] = stMatrix.m[2][3] = stMatrix.m[3][0] = stMatrix.m[3][1] = stMatrix.m[3][2] = 0.0f;
    stMatrix.m[0][0] = stMatrix.m[1][1] = stMatrix.m[2][2] = stMatrix.m[3][3] = 1.0f;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &stMatrix)))
        return;
    if (DAT_00637dc0 == NULL)
        DAT_00637dc0 = FUN_0048efc0(C_Quads);
    if (DAT_00637dc4 == NULL)
        DAT_00637dc4 = FUN_0048f020(C_Quads);
    if (DAT_00637dc8 == NULL)
        GLI_xCreateMaterial(&DAT_00637dc8);
    if (DAT_00637dc0 != NULL && SUCCEEDED(DAT_00637dc0->lpVtbl->Lock(DAT_00637dc0, 0, 0, (BYTE **)&DAT_007e6414, D3DLOCK_DISCARD)))
        DAT_007e6410 = DAT_007e6414;
    else
        DAT_007e6414 = NULL;
}

void GLI_v_StopDrawingRain(struct GLD_tdstViewportAttributes_ *pViewport)
{
    if (DAT_00637dbc > 0)
    {
        DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
        DAT_00637dbc = 0;
    }
    else
        DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
}

long GLI_xRefreshAnimatedTextureIfNeeded(struct GLI_tdstMaterial_ *hMaterial)
{
    if (hMaterial != NULL && hMaterial->uwNumberOfDisplayNode > 1)
    {
        GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
        FUN_00485e60(hMaterial);
    }
    return 0;
}

void GLI_v_CalculateVectorsFor3DRain(struct MAT_tdstTransformation_ *p_stInvertedCam, struct MTH3D_tdstVector_ *pDirection, float sx, float sy)
{
    struct MTH3D_tdstVector_ stCross, stFront, stDirection;

    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stInvertedCam, &stFront);
    GLI_g_stYVect.xX = pDirection->xX;
    GLI_g_stYVect.xY = pDirection->xY;
    GLI_g_stYVect.xZ = pDirection->xZ;
    MTH3D_M_vNormalizeVector(&GLI_g_stYVect, &GLI_g_stYVect);
    MTH3D_M_vCrossProductVector(&stCross, &GLI_g_stYVect, &stDirection);
    MTH3D_M_vNormalizeVector(&GLI_g_stXVect, &stCross);
    GLI_g_stXVect.xX = GLI_g_stXVect.xX * sx;
    GLI_g_stXVect.xY = GLI_g_stXVect.xY * sx;
    GLI_g_stXVect.xZ = GLI_g_stXVect.xZ * sx;
    GLI_g_stYVect.xX = GLI_g_stYVect.xX * sy;
    GLI_g_stYVect.xY = GLI_g_stYVect.xY * sy;
    GLI_g_stYVect.xZ = GLI_g_stYVect.xZ * sy;
}

void GLI_vDisplaySerialParticleRain(struct GLD_tdstViewportAttributes_ *pViewport, struct AGO2_RainParticle_ *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    struct MAT_tdstTransformation_ InvertedCam;
    float xAxisXX, xAxisXY, xAxisXZ;
    float xAxisZX, xAxisZY, xAxisZZ;
    float xX, xY, xZ;
    unsigned long ulColor;
    long i;

    GLI_BIG_GLOBALS->hCurrentMaterial = pMaterial;
    FUN_0047fe10();
    if (DAT_00637dc0 == NULL)
        DAT_00637dc0 = FUN_0048efc0(C_Quads);
    if (DAT_00637dc4 == NULL)
        DAT_00637dc4 = FUN_0048f020(C_Quads);
    if (DAT_00637dc8 == NULL)
        GLI_xCreateMaterial(&DAT_00637dc8);
    GLI_v_CalculateInverseCamMat(&InvertedCam, pViewport);
    GLI_v_CalculateVectorsFor3DRain(&InvertedCam, (struct MTH3D_tdstVector_ *)&pParticleArray->Direction, sx, sy);
    xAxisXX = GLI_g_stXVect.xX;
    xAxisXY = GLI_g_stXVect.xY;
    xAxisXZ = GLI_g_stXVect.xZ;
    xAxisZX = GLI_g_stYVect.xX;
    xAxisZY = GLI_g_stYVect.xY;
    xAxisZZ = GLI_g_stYVect.xZ;
    if (DAT_007e6414 == NULL)
        return;
    for (i = NumberOfParticles; i; i--, pParticleArray++)
    {
        if (!pParticleArray->Flags)
        {
            ulColor = ((unsigned char)pParticleArray->xTransparency << 24) | 0xffffff;
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            DAT_007e6410[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            DAT_007e6410[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            DAT_007e6410[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            DAT_007e6414[0].ulColor = ulColor;
            DAT_007e6410[0].xU = 1.0f;
            DAT_007e6410[0].xV = 1.0f;
            DAT_007e6410[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            DAT_007e6410[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            DAT_007e6410[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            DAT_007e6414[1].ulColor = ulColor;
            DAT_007e6410[1].xU = 0.0f;
            DAT_007e6410[1].xV = 1.0f;
            DAT_007e6410[2].stPosition.xX = xX + xAxisZX + xAxisXX;
            DAT_007e6410[2].stPosition.xY = xY + xAxisZY + xAxisXY;
            DAT_007e6410[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
            DAT_007e6414[2].ulColor = ulColor;
            DAT_007e6410[2].xU = 0.0f;
            DAT_007e6410[2].xV = 0.0f;
            DAT_007e6410[3].stPosition.xX = xX - xAxisXX + xAxisZX;
            DAT_007e6410[3].stPosition.xY = xY - xAxisXY + xAxisZY;
            DAT_007e6410[3].stPosition.xZ = xZ - xAxisXZ + xAxisZZ;
            DAT_007e6414[3].ulColor = ulColor;
            DAT_007e6410[3].xU = 1.0f;
            DAT_007e6410[3].xV = 0.0f;
            DAT_007e6410 += 4;
            DAT_007e6414 += 4;
            DAT_00637dbc += 4;
        }
        if (DAT_00637dbc >= C_Quads - 4)
        {
            DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
            if (FAILED(DAT_00637dc0->lpVtbl->Lock(DAT_00637dc0, 0, 0, (BYTE **)&DAT_007e6414, D3DLOCK_DISCARD)))
                DAT_007e6414 = NULL;
            DAT_007e6410 = DAT_007e6414;
            DAT_00637dbc = 0;
        }
    }
}

void GLI_vDisplaySerialFlow(struct GLD_tdstViewportAttributes_ *pViewport, struct AGO2_RainParticle_ *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    struct MAT_tdstTransformation_ InvertedCam;
    float xAxisXX, xAxisXY, xAxisXZ;
    float xAxisZX, xAxisZY, xAxisZZ;
    float xX, xY, xZ;
    unsigned long ulColor;
    long i;

    GLI_BIG_GLOBALS->hCurrentMaterial = pMaterial;
    FUN_0047fe10();
    GLI_v_CalculateInverseCamMat(&InvertedCam, pViewport);
    xAxisXX = InvertedCam.stTransformMatrix.stCol_0.xX * sx;
    xAxisXY = InvertedCam.stTransformMatrix.stCol_0.xY * sx;
    xAxisXZ = InvertedCam.stTransformMatrix.stCol_0.xZ * sx;
    xAxisZX = InvertedCam.stTransformMatrix.stCol_1.xX * sy;
    xAxisZY = InvertedCam.stTransformMatrix.stCol_1.xY * sy;
    xAxisZZ = InvertedCam.stTransformMatrix.stCol_1.xZ * sy;
    if (DAT_007e6414 != NULL)
    {
        for (i = NumberOfParticles; i; i--, pParticleArray++)
        {
            if (!pParticleArray->Flags)
            {
                ulColor = ((unsigned char)pParticleArray->xTransparency << 24) | 0xffffff;
                xX = pParticleArray->Position.xX;
                xY = pParticleArray->Position.xY;
                xZ = pParticleArray->Position.xZ;
                DAT_007e6410[0].stPosition.xX = xX - xAxisXX - xAxisZX;
                DAT_007e6410[0].stPosition.xY = xY - xAxisXY - xAxisZY;
                DAT_007e6410[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
                DAT_007e6414[0].ulColor = ulColor;
                DAT_007e6410[0].xU = 1.0f;
                DAT_007e6410[0].xV = 1.0f;
                DAT_007e6410[1].stPosition.xX = xX + xAxisXX - xAxisZX;
                DAT_007e6410[1].stPosition.xY = xY + xAxisXY - xAxisZY;
                DAT_007e6410[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
                DAT_007e6414[1].ulColor = ulColor;
                DAT_007e6410[1].xU = 0.0f;
                DAT_007e6410[1].xV = 1.0f;
                DAT_007e6410[2].stPosition.xX = xX + xAxisZX + xAxisXX;
                DAT_007e6410[2].stPosition.xY = xY + xAxisZY + xAxisXY;
                DAT_007e6410[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
                DAT_007e6414[2].ulColor = ulColor;
                DAT_007e6410[2].xU = 0.0f;
                DAT_007e6410[2].xV = 0.0f;
                DAT_007e6410[3].stPosition.xX = xX - xAxisXX + xAxisZX;
                DAT_007e6410[3].stPosition.xY = xY - xAxisXY + xAxisZY;
                DAT_007e6410[3].stPosition.xZ = xZ - xAxisXZ + xAxisZZ;
                DAT_007e6414[3].ulColor = ulColor;
                DAT_007e6410[3].xU = 1.0f;
                DAT_007e6410[3].xV = 0.0f;
                DAT_007e6410 += 4;
                DAT_007e6414 += 4;
                DAT_00637dbc += 4;
            }
            if (DAT_00637dbc >= C_Quads - 4)
            {
                DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
                GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
                GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
                GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
                GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
                if (FAILED(DAT_00637dc0->lpVtbl->Lock(DAT_00637dc0, 0, 0, (BYTE **)&DAT_007e6414, D3DLOCK_DISCARD)))
                    DAT_007e6414 = NULL;
                DAT_007e6410 = DAT_007e6414;
                DAT_00637dbc = 0;
            }
        }
        if (DAT_00637dbc > 0)
        {
            DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
            DAT_00637dbc = 0;
        }
        else
            DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
    }
}

void GLI_v_DisplayLightning(struct GLD_tdstViewportAttributes_ *pViewport, struct MTH3D_tdstVector_ *pDestination, struct MTH3D_tdstVector_ *pSource, struct GLI_tdstMaterial_ *hMaterial, float xSize)
{
    D3DMATRIX stMatrix;
    struct MAT_tdstTransformation_ InvertedCam;
    struct MTH3D_tdstVector_ Pos2, Direction, Direction2, Pos1, DirectionStep, PosCurrent, Pos3;
    unsigned long ulColor, ulBranchColor;
    float xAlpha, xLength, Length;
    long i;

    stMatrix.m[0][1] = stMatrix.m[0][2] = stMatrix.m[0][3] = stMatrix.m[1][0] = stMatrix.m[1][2] = stMatrix.m[1][3] = 0.0f;
    stMatrix.m[2][0] = stMatrix.m[2][1] = stMatrix.m[2][3] = stMatrix.m[3][0] = stMatrix.m[3][1] = stMatrix.m[3][2] = 0.0f;
    stMatrix.m[0][0] = stMatrix.m[1][1] = stMatrix.m[2][2] = stMatrix.m[3][3] = 1.0f;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &stMatrix)))
        return;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    FUN_0047fe10();
    if (DAT_00637dc0 == NULL)
        DAT_00637dc0 = FUN_0048efc0(C_Quads);
    if (DAT_00637dc4 == NULL)
        DAT_00637dc4 = FUN_0048f020(C_Quads);
    if (DAT_00637dc8 == NULL)
        GLI_xCreateMaterial(&DAT_00637dc8);
    if (DAT_00637dc0 != NULL && SUCCEEDED(DAT_00637dc0->lpVtbl->Lock(DAT_00637dc0, 0, 0, (BYTE **)&DAT_007e6414, D3DLOCK_DISCARD)))
        DAT_007e6410 = DAT_007e6414;
    else
    {
        DAT_007e6414 = NULL;
        return;
    }
    MTH3D_M_vSubVector(&Direction, pDestination, pSource);
    MTH3D_M_vCopyVector(&DirectionStep, &Direction);
    DirectionStep.xX /= 7.0f;
    DirectionStep.xY /= 7.0f;
    DirectionStep.xZ /= 7.0f;
    xLength = MTH_M_xSqrt(MTH3D_M_xSqrVector(&Direction));
    Length = xLength * (1.0f / 14.0f);
    MTH3D_M_vDivScalarVector(&Direction, &Direction, xLength);
    GLI_v_CalculateInverseCamMat(&InvertedCam, pViewport);
    MTH3D_M_vCopyVector(&Pos1, pSource);
    MTH3D_M_vCopyVector(&PosCurrent, pSource);
    xAlpha = FLOAT_RANGED_RANDOM(0.0f, 255.0f);
    GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha / 255.0f;
    ulColor = ((unsigned char)xAlpha << 24) | 0xffffff;
    ulBranchColor = ((unsigned char)(xAlpha * 0.1f) << 24) | 0xffffff;
    for (i = 0; i < 7; i++)
    {
        MTH3D_M_vAddVector(&Pos2, &PosCurrent, &DirectionStep);
        MTH3D_M_vCopyVector(&PosCurrent, &Pos2);
        if (i != 6)
        {
            Pos2.xX += FLOAT_RANGED_RANDOM(-Length, Length);
            Pos2.xY += FLOAT_RANGED_RANDOM(-Length, Length);
        }
        MTH3D_M_vSubVector(&Direction2, &Pos2, &Pos1);
        MTH3D_M_vNormalizeVector(&Direction2, &Direction2);
        GLI_v_CalculateVectorsFor3DRain(&InvertedCam, &Direction2, xSize, 1.0f);
        DAT_007e6410[0].stPosition.xX = Pos1.xX - GLI_g_stXVect.xX;
        DAT_007e6410[0].stPosition.xY = Pos1.xY - GLI_g_stXVect.xY;
        DAT_007e6410[0].stPosition.xZ = Pos1.xZ - GLI_g_stXVect.xZ;
        DAT_007e6414[0].ulColor = ulColor;
        DAT_007e6410[0].xU = 0.0f;
        DAT_007e6410[0].xV = 0.0f;
        DAT_007e6410[1].stPosition.xX = Pos1.xX + GLI_g_stXVect.xX;
        DAT_007e6410[1].stPosition.xY = Pos1.xY + GLI_g_stXVect.xY;
        DAT_007e6410[1].stPosition.xZ = Pos1.xZ + GLI_g_stXVect.xZ;
        DAT_007e6414[1].ulColor = ulColor;
        DAT_007e6410[1].xU = 1.0f;
        DAT_007e6410[1].xV = 0.0f;
        DAT_007e6410[2].stPosition.xX = Pos2.xX + GLI_g_stXVect.xX;
        DAT_007e6410[2].stPosition.xY = Pos2.xY + GLI_g_stXVect.xY;
        DAT_007e6410[2].stPosition.xZ = Pos2.xZ + GLI_g_stXVect.xZ;
        DAT_007e6414[2].ulColor = ulColor;
        DAT_007e6410[2].xU = 1.0f;
        DAT_007e6410[2].xV = 1.0f;
        DAT_007e6410[3].stPosition.xX = Pos2.xX - GLI_g_stXVect.xX;
        DAT_007e6410[3].stPosition.xY = Pos2.xY - GLI_g_stXVect.xY;
        DAT_007e6410[3].stPosition.xZ = Pos2.xZ - GLI_g_stXVect.xZ;
        DAT_007e6414[3].ulColor = ulColor;
        DAT_007e6410[3].xU = 0.0f;
        DAT_007e6410[3].xV = 1.0f;
        DAT_007e6410 += 4;
        DAT_007e6414 += 4;
        DAT_00637dbc += 4;
        if (i != 6)
        {
            MTH3D_M_vCopyVector(&Pos3, &Pos2);
            Pos3.xX += FLOAT_RANGED_RANDOM(-2.0f * Length, 2.0f * Length);
            Pos3.xY += FLOAT_RANGED_RANDOM(-2.0f * Length, 2.0f * Length);
            Pos3.xZ += FLOAT_RANGED_RANDOM(-2.0f * Length, -Length);
            DAT_007e6410[0].stPosition.xX = Pos2.xX - GLI_g_stXVect.xX;
            DAT_007e6410[0].stPosition.xY = Pos2.xY - GLI_g_stXVect.xY;
            DAT_007e6410[0].stPosition.xZ = Pos2.xZ - GLI_g_stXVect.xZ;
            DAT_007e6414[0].ulColor = ulColor;
            DAT_007e6410[0].xU = 0.0f;
            DAT_007e6410[0].xV = 0.0f;
            DAT_007e6410[1].stPosition.xX = Pos2.xX + GLI_g_stXVect.xX;
            DAT_007e6410[1].stPosition.xY = Pos2.xY + GLI_g_stXVect.xY;
            DAT_007e6410[1].stPosition.xZ = Pos2.xZ + GLI_g_stXVect.xZ;
            DAT_007e6414[1].ulColor = ulColor;
            DAT_007e6410[1].xU = 1.0f;
            DAT_007e6410[1].xV = 0.0f;
            DAT_007e6410[2].stPosition.xX = Pos3.xX + GLI_g_stXVect.xX;
            DAT_007e6410[2].stPosition.xY = Pos3.xY + GLI_g_stXVect.xY;
            DAT_007e6410[2].stPosition.xZ = Pos3.xZ + GLI_g_stXVect.xZ;
            DAT_007e6414[2].ulColor = ulBranchColor;
            DAT_007e6410[2].xU = 1.0f;
            DAT_007e6410[2].xV = 1.0f;
            DAT_007e6410[3].stPosition.xX = Pos3.xX - GLI_g_stXVect.xX;
            DAT_007e6410[3].stPosition.xY = Pos3.xY - GLI_g_stXVect.xY;
            DAT_007e6410[3].stPosition.xZ = Pos3.xZ - GLI_g_stXVect.xZ;
            DAT_007e6414[3].ulColor = ulBranchColor;
            DAT_007e6410[3].xU = 0.0f;
            DAT_007e6410[3].xV = 1.0f;
            DAT_007e6410 += 4;
            DAT_007e6414 += 4;
            DAT_00637dbc += 4;
        }
        MTH3D_M_vCopyVector(&Pos1, &Pos2);
        if (DAT_00637dbc >= C_Quads - 8)
        {
            DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
            if (FAILED(DAT_00637dc0->lpVtbl->Lock(DAT_00637dc0, 0, 0, (BYTE **)&DAT_007e6414, D3DLOCK_DISCARD)))
                DAT_007e6414 = NULL;
            DAT_007e6410 = DAT_007e6414;
            DAT_00637dbc = 0;
        }
    }
    if (DAT_00637dbc > 0)
    {
        DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
        DAT_00637dbc = 0;
    }
    else
        DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
}

void GLI_vDisplaySerialLeaves(struct GLD_tdstViewportAttributes_ *pViewport, struct AGO2_LeavesParticle_ *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    float xV1X, xV1Y, xV1Z;
    float xV2X, xV2Y, xV2Z;
    float xX, xY, xZ;
    unsigned long ulColor;
    long i;

    GLI_BIG_GLOBALS->hCurrentMaterial = pMaterial;
    FUN_0047fe10();
    for (i = NumberOfParticles; i; i--, pParticleArray++)
    {
        if (!pParticleArray->Flags)
        {
            ulColor = ((unsigned char)pParticleArray->xTransparency << 24) | 0xffffff;
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            xV1X = pParticleArray->UsedV1.xX;
            xV1Y = pParticleArray->UsedV1.xY;
            xV1Z = pParticleArray->UsedV1.xZ;
            xV2X = pParticleArray->UsedV2.xX;
            xV2Y = pParticleArray->UsedV2.xY;
            xV2Z = pParticleArray->UsedV2.xZ;
            DAT_007e6410[0].stPosition.xX = xX - xV1X - xV2X;
            DAT_007e6410[0].stPosition.xY = xY - xV1Y - xV2Y;
            DAT_007e6410[0].stPosition.xZ = xZ - xV1Z - xV2Z;
            DAT_007e6414[0].ulColor = ulColor;
            DAT_007e6410[0].xU = 1.0f;
            DAT_007e6410[0].xV = 1.0f;
            DAT_007e6410[1].stPosition.xX = xX + xV1X - xV2X;
            DAT_007e6410[1].stPosition.xY = xY + xV1Y - xV2Y;
            DAT_007e6410[1].stPosition.xZ = xZ + xV1Z - xV2Z;
            DAT_007e6414[1].ulColor = ulColor;
            DAT_007e6410[1].xU = 0.0f;
            DAT_007e6410[1].xV = 1.0f;
            DAT_007e6410[2].stPosition.xX = xX + xV2X + xV1X;
            DAT_007e6410[2].stPosition.xY = xY + xV2Y + xV1Y;
            DAT_007e6410[2].stPosition.xZ = xZ + xV2Z + xV1Z;
            DAT_007e6414[2].ulColor = ulColor;
            DAT_007e6410[2].xU = 0.0f;
            DAT_007e6410[2].xV = 0.0f;
            DAT_007e6410[3].stPosition.xX = xX - xV1X + xV2X;
            DAT_007e6410[3].stPosition.xY = xY - xV1Y + xV2Y;
            DAT_007e6410[3].stPosition.xZ = xZ - xV1Z + xV2Z;
            DAT_007e6414[3].ulColor = ulColor;
            DAT_007e6410[3].xU = 1.0f;
            DAT_007e6410[3].xV = 0.0f;
            DAT_007e6410 += 4;
            DAT_007e6414 += 4;
            DAT_00637dbc += 4;
        }
        if (DAT_00637dbc >= C_Quads - 4)
        {
            DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
            if (FAILED(DAT_00637dc0->lpVtbl->Lock(DAT_00637dc0, 0, 0, (BYTE **)&DAT_007e6414, D3DLOCK_DISCARD)))
                DAT_007e6414 = NULL;
            DAT_007e6410 = DAT_007e6414;
            DAT_00637dbc = 0;
        }
    }
    if (DAT_00637dbc > 0)
    {
        DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
        DAT_00637dbc = 0;
    }
    else
        DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
}

void GLI_vDisplaySerialBees(struct GLD_tdstViewportAttributes_ *pViewport, struct AGO2_BeeParticle_ *_pParticleArray_, int NumberOfParticles, void *pMaterial, void *pMaterial2, float sx, float sy)
{
    struct MAT_tdstTransformation_ InvertedCam;
    struct MTH3D_tdstVector_ stUp, stCross;
    struct AGO2_BeeParticle_ *pParticleArray;
    float PosX, PosY, PosZ;
    float XVX, XVY, XVZ;
    float YVX, YVY, YVZ;
    float xRnd;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = pMaterial2;
    FUN_0047fe10();
    GLI_v_StartDrawingRain(pViewport);
    GLI_v_CalculateInverseCamMat(&InvertedCam, pViewport);
    XVX = InvertedCam.stTransformMatrix.stCol_0.xX * sx;
    XVY = InvertedCam.stTransformMatrix.stCol_0.xY * sx;
    XVZ = InvertedCam.stTransformMatrix.stCol_0.xZ * sx;
    YVX = InvertedCam.stTransformMatrix.stCol_1.xX * sy;
    YVY = InvertedCam.stTransformMatrix.stCol_1.xY * sy;
    YVZ = InvertedCam.stTransformMatrix.stCol_1.xZ * sy;
    pParticleArray = _pParticleArray_;
    for (i = NumberOfParticles; i; i--, pParticleArray++)
    {
        if (pParticleArray->Flags == 0)
        {
            PosX = pParticleArray->Position.xX;
            PosY = pParticleArray->Position.xY;
            PosZ = pParticleArray->Position.xZ;
            DAT_007e6410[0].stPosition.xX = PosX - XVX - YVX;
            DAT_007e6410[0].stPosition.xY = PosY - XVY - YVY;
            DAT_007e6410[0].stPosition.xZ = PosZ - XVZ - YVZ;
            DAT_007e6414[0].ulColor = 0xffffffff;
            DAT_007e6410[0].xU = 1.0f;
            DAT_007e6410[0].xV = 1.0f;
            DAT_007e6410[1].stPosition.xX = PosX + XVX - YVX;
            DAT_007e6410[1].stPosition.xY = PosY + XVY - YVY;
            DAT_007e6410[1].stPosition.xZ = PosZ + XVZ - YVZ;
            DAT_007e6414[1].ulColor = 0xffffffff;
            DAT_007e6410[1].xU = 0.0f;
            DAT_007e6410[1].xV = 1.0f;
            DAT_007e6410[2].stPosition.xX = PosX + YVX + XVX;
            DAT_007e6410[2].stPosition.xY = PosY + YVY + XVY;
            DAT_007e6410[2].stPosition.xZ = PosZ + YVZ + XVZ;
            DAT_007e6414[2].ulColor = 0xffffffff;
            DAT_007e6410[2].xU = 0.0f;
            DAT_007e6410[2].xV = 0.0f;
            DAT_007e6410[3].stPosition.xX = PosX - XVX + YVX;
            DAT_007e6410[3].stPosition.xY = PosY - XVY + YVY;
            DAT_007e6410[3].stPosition.xZ = PosZ - XVZ + YVZ;
            DAT_007e6414[3].ulColor = 0xffffffff;
            DAT_007e6410[3].xU = 1.0f;
            DAT_007e6410[3].xV = 0.0f;
            DAT_007e6410 += 4;
            DAT_007e6414 += 4;
            DAT_00637dbc += 4;
        }
        if (DAT_00637dbc >= C_Quads - 4)
        {
            DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
            if (FAILED(DAT_00637dc0->lpVtbl->Lock(DAT_00637dc0, 0, 0, (BYTE **)&DAT_007e6414, D3DLOCK_DISCARD)))
                DAT_007e6414 = NULL;
            DAT_007e6410 = DAT_007e6414;
            DAT_00637dbc = 0;
        }
    }
    if (DAT_00637dbc > 0)
    {
        DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
        DAT_00637dbc = 0;
    }
    else
        DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
    GLI_v_StopDrawingRain(pViewport);

    GLI_BIG_GLOBALS->hCurrentMaterial = pMaterial;
    FUN_0047fe10();
    GLI_v_StartDrawingRain(pViewport);
    stUp.xX = 0.0f;
    stUp.xY = 0.0f;
    stUp.xZ = -1.0f;
    pParticleArray = _pParticleArray_;
    for (i = NumberOfParticles; i; i--, pParticleArray++)
    {
        if (pParticleArray->Flags == 0)
        {
            PosX = pParticleArray->Position.xX;
            PosY = pParticleArray->Position.xY;
            PosZ = pParticleArray->Position.xZ;
            MTH3D_M_vCrossProductVector(&stCross, (struct MTH3D_tdstVector_ *)&pParticleArray->PreviousPosition, &stUp);
            xRnd = GLI_xRandom(-1.0f * sx, sx);
            XVX = pParticleArray->Direction.xX * sx;
            XVY = pParticleArray->Direction.xY * sx;
            XVZ = pParticleArray->Direction.xZ * sx;
            stCross.xX = stCross.xX * sx * 3.0f;
            stCross.xY = stCross.xY * sx * 3.0f;
            stCross.xZ = stCross.xZ * sx * 3.0f;
            DAT_007e6410[0].stPosition.xX = PosX - XVX;
            DAT_007e6410[0].stPosition.xY = PosY - XVY;
            DAT_007e6410[0].stPosition.xZ = PosZ - XVZ;
            DAT_007e6414[0].ulColor = 0xffffffff;
            DAT_007e6410[0].xU = 1.0f;
            DAT_007e6410[0].xV = 1.0f;
            DAT_007e6410[1].stPosition.xX = PosX + XVX;
            DAT_007e6410[1].stPosition.xY = PosY + XVY;
            DAT_007e6410[1].stPosition.xZ = PosZ + XVZ;
            DAT_007e6414[1].ulColor = 0xffffffff;
            DAT_007e6410[1].xU = 0.0f;
            DAT_007e6410[1].xV = 1.0f;
            DAT_007e6410[2].stPosition.xX = stCross.xX + PosX + XVX;
            DAT_007e6410[2].stPosition.xY = stCross.xY + PosY + XVY;
            DAT_007e6410[2].stPosition.xZ = stCross.xZ + xRnd + PosZ + XVZ;
            DAT_007e6414[2].ulColor = 0xffffffff;
            DAT_007e6410[2].xU = 0.0f;
            DAT_007e6410[2].xV = 0.0f;
            DAT_007e6410[3].stPosition.xX = PosX - XVX + stCross.xX;
            DAT_007e6410[3].stPosition.xY = PosY - XVY + stCross.xY;
            DAT_007e6410[3].stPosition.xZ = PosZ - XVZ + stCross.xZ + xRnd;
            DAT_007e6414[3].ulColor = 0xffffffff;
            DAT_007e6410[3].xU = 1.0f;
            DAT_007e6410[3].xV = 0.0f;
            DAT_007e6410 += 4;
            DAT_007e6414 += 4;
            DAT_00637dbc += 4;
            DAT_007e6410[0].stPosition.xX = PosX - XVX;
            DAT_007e6410[0].stPosition.xY = PosY - XVY;
            DAT_007e6410[0].stPosition.xZ = PosZ - XVZ;
            DAT_007e6414[0].ulColor = 0xffffffff;
            DAT_007e6410[0].xU = 1.0f;
            DAT_007e6410[0].xV = 1.0f;
            DAT_007e6410[1].stPosition.xX = PosX + XVX;
            DAT_007e6410[1].stPosition.xY = PosY + XVY;
            DAT_007e6410[1].stPosition.xZ = PosZ + XVZ;
            DAT_007e6414[1].ulColor = 0xffffffff;
            DAT_007e6410[1].xU = 0.0f;
            DAT_007e6410[1].xV = 1.0f;
            DAT_007e6410[2].stPosition.xX = PosX + XVX - stCross.xX;
            DAT_007e6410[2].stPosition.xY = PosY + XVY - stCross.xY;
            DAT_007e6410[2].stPosition.xZ = PosZ + XVZ - stCross.xZ + xRnd;
            DAT_007e6414[2].ulColor = 0xffffffff;
            DAT_007e6410[2].xU = 0.0f;
            DAT_007e6410[2].xV = 0.0f;
            DAT_007e6410[3].stPosition.xX = PosX - XVX - stCross.xX;
            DAT_007e6410[3].stPosition.xY = PosY - XVY - stCross.xY;
            DAT_007e6410[3].stPosition.xZ = PosZ - XVZ - stCross.xZ + xRnd;
            DAT_007e6414[3].ulColor = 0xffffffff;
            DAT_007e6410[3].xU = 1.0f;
            DAT_007e6410[3].xV = 0.0f;
            DAT_007e6410 += 4;
            DAT_007e6414 += 4;
            DAT_00637dbc += 4;
        }
        if (DAT_00637dbc >= C_Quads - 8)
        {
            DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
            if (FAILED(DAT_00637dc0->lpVtbl->Lock(DAT_00637dc0, 0, 0, (BYTE **)&DAT_007e6414, D3DLOCK_DISCARD)))
                DAT_007e6414 = NULL;
            DAT_007e6410 = DAT_007e6414;
            DAT_00637dbc = 0;
        }
    }
    if (DAT_00637dbc > 0)
    {
        DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_00637dc0, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, DAT_00637dbc, 0, DAT_00637dbc >> 1);
        DAT_00637dbc = 0;
    }
    else
        DAT_00637dc0->lpVtbl->Unlock(DAT_00637dc0);
    GLI_v_StopDrawingRain(pViewport);
}
