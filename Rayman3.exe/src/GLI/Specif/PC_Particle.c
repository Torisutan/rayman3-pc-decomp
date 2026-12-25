#include "GLI.h"
#include "MAT.h"
#include "GLD.h"
#include "MTH.h"
#include "ago.h"
#include "GLI/Specif/cache.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"

extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern D3DMATRIX         DAT_005c0338;
extern float             DAT_007e3a60[4], DAT_007e3a70[4];
extern struct MAT_tdstTransformation_ GLI_g_stInvertedCameraMatrix;

void GLI_vEndWorldSprites(void);
void FUN_0047cdc0(void);
void FUN_0047e9b0(void);
void FUN_0047ea10(void);
void FUN_00494e50(void);
void FUN_00590b20(struct _Toby_Part_ *p_stSegment);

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
