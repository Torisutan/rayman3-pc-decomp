#include "GLI.h"
#include "AI.h"
#include "HMU.h"
#include "SPO.h"
#include <string.h>
#include "GLI/Specif/cache.h"
#include "GLI/Specif/mater_st.h"
#include "GEO.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GAM.h"
#include "MTH.h"
#include "MAT.h"

#include "MTH.h"

struct GLI_tdstQuad_
{
    struct MTH3D_tdstVector_ stPosition;
    long lUnknown0C;
    struct MTH3D_tdstVector_ stAxis;
    long lUnknown1C;
    float xAlpha;
    BOOL bHidden;
    long lUnknown28;
    long lUnknown2C;
};

#define MTH3D_M_vNormalizeVector(VectDest, VectA)                                  \
         {																		   \
			register MTH_tdxReal inv_norm= MTH3D_M_xInvNormVector( VectA);         \
			MTH3D_M_vMulScalarVector(VectDest, (inv_norm), VectA );                \
         }
#define MTH3D_M_xInvNormVector( VectA )                                         \
                        MTH_M_xInvSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )

#define C_Quads 2000

extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;

struct GLI_tdstQuadParticle_
{
    struct MTH3D_tdstVector_ stPosition;
    long lUnknown0C;
    struct GEO_tdstColor_ stColor;
    unsigned char ucState;
    unsigned char ucNewAxis;
    struct MTH3D_tdstVector_ stAxis;
    long lUnknown30;
};

extern float             DAT_0063c03c;
extern unsigned long     DAT_00637da0;
unsigned long            DAT_005bfb10 = 10000;
unsigned long            DAT_00637db0;
unsigned long            DAT_00637dbc;
IDirect3DVertexBuffer8  *DAT_00637dc0;
IDirect3DIndexBuffer8   *DAT_00637dc4;
struct GLI_tdstMaterial_ *DAT_00637dc8;
GLI_tdstSpriteVertex    *DAT_007e6410;
GLI_tdstSpriteVertex    *DAT_007e6414;
struct MTH3D_tdstVector_ DAT_007e6430;
struct MTH3D_tdstVector_ DAT_007e6420;
struct GLI_tdstCamera_  *DAT_007e643c;
struct GLD_tdstViewportAttributes_ *DAT_007e6440;

unsigned char FUN_00470670(void);
void FUN_00470b30(HRESULT hr);
void FUN_0047fe10(void);
void FUN_00485e60(struct GLI_tdstMaterial_ *hMaterial);
IDirect3DVertexBuffer8 *FUN_0048efc0(long lNbVertices);
IDirect3DIndexBuffer8 *FUN_0048f020(long lNbQuads);

void FUN_0048f280(void);

void FUN_0048cb60(void *p_vUnused, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, long lUnused)
{
    struct MAT_tdstTransformation_ stInverse;

    if (DAT_00637dc0 == NULL)
        DAT_00637dc0 = FUN_0048efc0(C_Quads);
    if (DAT_00637dc4 == NULL)
        DAT_00637dc4 = FUN_0048f020(C_Quads);
    if (DAT_00637dc8 == NULL)
        GLI_xCreateMaterial(&DAT_00637dc8);
    *DAT_00637dc8 = *GLI_BIG_GLOBALS->hCurrentMaterial;
    DAT_00637dc8->a_stMultiMaterial[0].a2_fDynamicTrans[0] = 0.0f;
    DAT_00637dc8->a_stMultiMaterial[0].a2_fDynamicTrans[1] = 0.0f;
    GLI_BIG_GLOBALS->hCurrentMaterial = DAT_00637dc8;
    GLI_BIG_GLOBALS->pvUnknown_5A588 = NULL;
    FUN_0047fe10();
    DAT_007e643c = ((struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD)->p_stCam;
    MAT_fn_vCompose(&stInverse, &DAT_007e643c->stMatrix, GLI_BIG_GLOBALS->gs_st_CurrentMatrix);
    MAT_fn_vFastInvert(&stInverse, &stInverse);
    DAT_007e6430.xX = stInverse.stTransformMatrix.stCol_0.xX * xSizeX;
    DAT_007e6430.xY = stInverse.stTransformMatrix.stCol_0.xY * xSizeX;
    DAT_007e6430.xZ = stInverse.stTransformMatrix.stCol_0.xZ * xSizeX;
    DAT_007e6420.xX = stInverse.stTransformMatrix.stCol_1.xX * xSizeY;
    DAT_007e6420.xY = stInverse.stTransformMatrix.stCol_1.xY * xSizeY;
    DAT_007e6420.xZ = stInverse.stTransformMatrix.stCol_1.xZ * xSizeY;
    if (DAT_00637dc0 != NULL && SUCCEEDED(DAT_00637dc0->lpVtbl->Lock(DAT_00637dc0, 0, 0, (BYTE **)&DAT_007e6414, D3DLOCK_DISCARD)))
        DAT_007e6410 = DAT_007e6414;
    else
        DAT_007e6414 = NULL;
}

void FUN_0048d110(struct MAT_tdstTransformation_ *p_stTransform, struct GLI_tdstQuadParticle_ *p_stParticle, float xSizeX, float xSizeY)
{
    struct MTH3D_tdstVector_ stCross, stFront, stDirection;

    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stTransform, &stFront);
    DAT_007e6420.xX = p_stParticle->stAxis.xX;
    DAT_007e6420.xY = p_stParticle->stAxis.xY;
    DAT_007e6420.xZ = p_stParticle->stAxis.xZ;
    MTH3D_M_vCrossProductVector(&stCross, &DAT_007e6420, &stDirection);
    MTH3D_M_vNormalizeVector(&DAT_007e6430, &stCross);
    DAT_007e6430.xX *= xSizeX;
    DAT_007e6430.xY *= xSizeX;
    DAT_007e6430.xZ *= xSizeX;
    DAT_007e6420.xX *= xSizeY;
    DAT_007e6420.xY *= xSizeY;
    DAT_007e6420.xZ *= xSizeY;
}

void FUN_0048d260(struct MAT_tdstTransformation_ *p_stInverse, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    DAT_007e643c = ((struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD)->p_stCam;
    MAT_fn_vInvert(p_stInverse, &DAT_007e643c->stMatrix);
}

void FUN_0048d280(struct GLI_tdstMaterial_ *hMaterial, struct GLI_tdstQuadParticle_ *d_stParticles, unsigned long ulNbParticles)
{
    struct GEO_tdstColor_ stDiffuse;
    struct MAT_tdstTransformation_ stInverse;
    unsigned long ulFrames, ulNbColumns, ulNbRows, ulNbFrames, ulFrame, ulRow, ulColor, i, ulStep;
    float xSizeX, xSizeY, xStepU, xStepV, xU, xV;
    float xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xX, xY, xZ;

    GLI_xGetMaterialDiffuseCoef(hMaterial, &stDiffuse);
    ulFrames = (unsigned long)stDiffuse.xB;
    ulNbColumns = ulFrames & 0xff;
    ulNbRows = (ulFrames >> 8) & 0xff;
    ulNbFrames = (ulFrames >> 16) & 0xff;
    if (ulNbColumns == 0)
        ulNbColumns = 1;
    if (ulNbRows == 0)
        ulNbRows = 1;
    if (ulNbFrames == 0)
        ulNbFrames = 1;
    xStepU = 1.0f / (float)ulNbColumns;
    xStepV = 1.0f / (float)ulNbRows;
    if (ulNbParticles == 0)
        return;
    ulFrame = (unsigned long)(DAT_0063c03c * 20.0f) % ulNbFrames;
    xSizeX = hMaterial->stAmbient.xR * 10.0f;
    xSizeY = hMaterial->stAmbient.xG * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_0048d260(&stInverse, DAT_007e6440);
    FUN_0048cb60(hMaterial, xSizeX, xSizeY, DAT_007e6440, 1);
    xStepU = -xStepU;
    xStepV = -xStepV;
    xSumX = DAT_007e6430.xX + DAT_007e6420.xX;
    xSumY = DAT_007e6430.xY + DAT_007e6420.xY;
    xSumZ = DAT_007e6430.xZ + DAT_007e6420.xZ;
    xDiffX = DAT_007e6430.xX - DAT_007e6420.xX;
    xDiffY = DAT_007e6430.xY - DAT_007e6420.xY;
    xDiffZ = DAT_007e6430.xZ - DAT_007e6420.xZ;
    ulStep = DAT_00637da0;
    for (i = 0; i < ulNbParticles; i += ulStep)
    {
        if (d_stParticles[i].ucState == 2)
            continue;
        xX = d_stParticles[i].stPosition.xX;
        xY = d_stParticles[i].stPosition.xY;
        xZ = d_stParticles[i].stPosition.xZ;
        ulRow = ulFrame / ulNbColumns;
        xU = -((float)(ulFrame - ulRow * ulNbColumns) * xStepU);
        xV = (float)(long)ulRow * xStepV + 1.0f;
        ulFrame++;
        if (ulFrame == ulNbFrames)
            ulFrame = 0;
        ulColor = ((((((long)(d_stParticles[i].stColor.xA * 255.0f) << 8) | (long)(d_stParticles[i].stColor.xR * 255.0f)) << 8) | (long)(d_stParticles[i].stColor.xG * 255.0f)) << 8) | (long)(d_stParticles[i].stColor.xB * 255.0f);
        DAT_007e6410[0].stPosition.xX = xX - xSumX;
        DAT_007e6410[0].stPosition.xY = xY - xSumY;
        DAT_007e6410[0].stPosition.xZ = xZ - xSumZ;
        DAT_007e6414[0].ulColor = ulColor;
        DAT_007e6410[0].xU = xU;
        DAT_007e6410[0].xV = xV + xStepV;
        DAT_007e6410[1].stPosition.xX = xX + xDiffX;
        DAT_007e6410[1].stPosition.xY = xY + xDiffY;
        DAT_007e6410[1].stPosition.xZ = xZ + xDiffZ;
        DAT_007e6414[1].ulColor = ulColor;
        DAT_007e6410[1].xU = xU - xStepU;
        DAT_007e6410[1].xV = xV + xStepV;
        DAT_007e6410[2].stPosition.xX = xX + xSumX;
        DAT_007e6410[2].stPosition.xY = xY + xSumY;
        DAT_007e6410[2].stPosition.xZ = xZ + xSumZ;
        DAT_007e6414[2].ulColor = ulColor;
        DAT_007e6410[2].xU = xU - xStepU;
        DAT_007e6410[2].xV = xV;
        DAT_007e6410[3].stPosition.xX = xX - xDiffX;
        DAT_007e6410[3].stPosition.xY = xY - xDiffY;
        DAT_007e6410[3].stPosition.xZ = xZ - xDiffZ;
        DAT_007e6414[3].ulColor = ulColor;
        DAT_007e6410[3].xU = xU;
        DAT_007e6410[3].xV = xV;
        DAT_007e6410 += 4;
        DAT_007e6414 += 4;
        DAT_00637dbc += 4;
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
    FUN_0048f280();
}

void FUN_0048d760(struct GLI_tdstMaterial_ *hMaterial, struct GLI_tdstQuadParticle_ *d_stParticles, unsigned long ulNbParticles)
{
    struct MAT_tdstTransformation_ stInverse;
    float xSizeX, xSizeY;
    float xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xX, xY, xZ;
    unsigned long ulColor, i, j, ulStep;
    BOOL bNewAxis;

    if (ulNbParticles == 0)
        return;
    xSizeX = hMaterial->stAmbient.xR * 10.0f;
    xSizeY = hMaterial->stAmbient.xG * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_0048d260(&stInverse, DAT_007e6440);
    FUN_0048cb60(hMaterial, xSizeX, xSizeY, DAT_007e6440, 1);
    xSumX = 0.0f;
    xSumY = 0.0f;
    xSumZ = 0.0f;
    xDiffX = 0.0f;
    xDiffY = 0.0f;
    xDiffZ = 0.0f;
    bNewAxis = TRUE;
    ulStep = DAT_00637da0;
    if (DAT_007e6414 != NULL)
    {
        for (i = 0; i < ulNbParticles; i += ulStep)
        {
            if (bNewAxis)
            {
                bNewAxis = FALSE;
                FUN_0048d110(&stInverse, &d_stParticles[i], xSizeX, xSizeY);
                xSumX = DAT_007e6430.xX + DAT_007e6420.xX;
                xSumY = DAT_007e6430.xY + DAT_007e6420.xY;
                xSumZ = DAT_007e6430.xZ + DAT_007e6420.xZ;
                xDiffX = DAT_007e6430.xX - DAT_007e6420.xX;
                xDiffY = DAT_007e6430.xY - DAT_007e6420.xY;
                xDiffZ = DAT_007e6430.xZ - DAT_007e6420.xZ;
            }
            if (d_stParticles[i].ucState != 2)
            {
                xX = d_stParticles[i].stPosition.xX;
                xY = d_stParticles[i].stPosition.xY;
                xZ = d_stParticles[i].stPosition.xZ;
                ulColor = ((((((long)(d_stParticles[i].stColor.xA * 255.0f) << 8) | (long)(d_stParticles[i].stColor.xR * 255.0f)) << 8) | (long)(d_stParticles[i].stColor.xG * 255.0f)) << 8) | (long)(d_stParticles[i].stColor.xB * 255.0f);
                DAT_007e6410[0].stPosition.xX = xX - xSumX;
                DAT_007e6410[0].stPosition.xY = xY - xSumY;
                DAT_007e6410[0].stPosition.xZ = xZ - xSumZ;
                DAT_007e6414[0].ulColor = ulColor;
                DAT_007e6410[0].xU = 0.0f;
                DAT_007e6410[0].xV = 0.0f;
                DAT_007e6410[1].stPosition.xX = xX + xSumX;
                DAT_007e6410[1].stPosition.xY = xY + xSumY;
                DAT_007e6410[1].stPosition.xZ = xZ + xSumZ;
                DAT_007e6414[1].ulColor = ulColor;
                DAT_007e6410[1].xU = 1.0f;
                DAT_007e6410[1].xV = 0.0f;
                DAT_007e6410[2].stPosition.xX = xX + xDiffX;
                DAT_007e6410[2].stPosition.xY = xY + xDiffY;
                DAT_007e6410[2].stPosition.xZ = xZ + xDiffZ;
                DAT_007e6414[2].ulColor = ulColor;
                DAT_007e6410[2].xU = 1.0f;
                DAT_007e6410[2].xV = 1.0f;
                DAT_007e6410[3].stPosition.xX = xX - xDiffX;
                DAT_007e6410[3].stPosition.xY = xY - xDiffY;
                DAT_007e6410[3].stPosition.xZ = xZ - xDiffZ;
                DAT_007e6414[3].ulColor = ulColor;
                DAT_007e6410[3].xU = 0.0f;
                DAT_007e6410[3].xV = 1.0f;
                DAT_007e6410 += 4;
                DAT_007e6414 += 4;
                DAT_00637dbc += 4;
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
            for (j = i + 1; j <= i + ulStep; j++)
            {
                if (d_stParticles[j].ucNewAxis)
                    bNewAxis = TRUE;
            }
        }
    }
    FUN_0048f280();
}

void FUN_0048dbc0(struct GLI_tdstMaterial_ *hMaterial, struct GLI_tdstQuadParticle_ *d_stParticles, unsigned long ulNbParticles)
{
    struct GEO_tdstColor_ stDiffuse;
    struct MAT_tdstTransformation_ stInverse;
    unsigned long ulFrames, ulNbColumns, ulNbRows, ulNbFrames, ulFrame, ulRow, ulColor, i, ulStep;
    float xSizeX, xSizeY, xStepU, xStepV, xU, xV;
    float xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xX, xY, xZ;
    unsigned long j;
    BOOL bNewAxis;

    GLI_xGetMaterialDiffuseCoef(hMaterial, &stDiffuse);
    ulFrames = (unsigned long)stDiffuse.xB;
    ulNbColumns = ulFrames & 0xff;
    ulNbRows = (ulFrames >> 8) & 0xff;
    ulNbFrames = (ulFrames >> 16) & 0xff;
    if (ulNbColumns == 0)
        ulNbColumns = 1;
    if (ulNbRows == 0)
        ulNbRows = 1;
    if (ulNbFrames == 0)
        ulNbFrames = 1;
    xStepU = 1.0f / (float)ulNbColumns;
    xStepV = 1.0f / (float)ulNbRows;
    if (ulNbParticles == 0)
        return;
    ulFrame = (unsigned long)(DAT_0063c03c * 20.0f) % ulNbFrames;
    xSizeX = hMaterial->stAmbient.xR * 10.0f;
    xSizeY = hMaterial->stAmbient.xG * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_0048d260(&stInverse, DAT_007e6440);
    FUN_0048cb60(hMaterial, xSizeX, xSizeY, DAT_007e6440, 1);
    ulStep = DAT_00637da0;
    xStepU = -xStepU;
    xStepV = -xStepV;
    xSumX = 0.0f;
    xSumY = 0.0f;
    xSumZ = 0.0f;
    xDiffX = 0.0f;
    xDiffY = 0.0f;
    xDiffZ = 0.0f;
    bNewAxis = TRUE;
    for (i = 0; i < ulNbParticles; i += ulStep)
    {
        if (bNewAxis)
        {
            bNewAxis = FALSE;
            FUN_0048d110(&stInverse, &d_stParticles[i], xSizeX, xSizeY);
            xSumX = DAT_007e6430.xX + DAT_007e6420.xX;
            xSumY = DAT_007e6430.xY + DAT_007e6420.xY;
            xSumZ = DAT_007e6430.xZ + DAT_007e6420.xZ;
            xDiffX = DAT_007e6430.xX - DAT_007e6420.xX;
            xDiffY = DAT_007e6430.xY - DAT_007e6420.xY;
            xDiffZ = DAT_007e6430.xZ - DAT_007e6420.xZ;
        }
        if (d_stParticles[i].ucState != 2)
        {
            xX = d_stParticles[i].stPosition.xX;
            xY = d_stParticles[i].stPosition.xY;
            xZ = d_stParticles[i].stPosition.xZ;
            ulRow = ulFrame / ulNbColumns;
            xU = -((float)(ulFrame - ulRow * ulNbColumns) * xStepU);
            xV = (float)(long)ulRow * xStepV + 1.0f;
            ulFrame++;
            if (ulFrame == ulNbFrames)
                ulFrame = 0;
            ulColor = ((((((long)(d_stParticles[i].stColor.xA * 255.0f) << 8) | (long)(d_stParticles[i].stColor.xR * 255.0f)) << 8) | (long)(d_stParticles[i].stColor.xG * 255.0f)) << 8) | (long)(d_stParticles[i].stColor.xB * 255.0f);
            DAT_007e6410[0].stPosition.xX = xX - xSumX;
            DAT_007e6410[0].stPosition.xY = xY - xSumY;
            DAT_007e6410[0].stPosition.xZ = xZ - xSumZ;
            DAT_007e6414[0].ulColor = ulColor;
            DAT_007e6410[0].xU = xU;
            DAT_007e6410[0].xV = xV + xStepV;
            DAT_007e6410[1].stPosition.xX = xX + xDiffX;
            DAT_007e6410[1].stPosition.xY = xY + xDiffY;
            DAT_007e6410[1].stPosition.xZ = xZ + xDiffZ;
            DAT_007e6414[1].ulColor = ulColor;
            DAT_007e6410[1].xU = xU - xStepU;
            DAT_007e6410[1].xV = xV + xStepV;
            DAT_007e6410[2].stPosition.xX = xX + xSumX;
            DAT_007e6410[2].stPosition.xY = xY + xSumY;
            DAT_007e6410[2].stPosition.xZ = xZ + xSumZ;
            DAT_007e6414[2].ulColor = ulColor;
            DAT_007e6410[2].xU = xU - xStepU;
            DAT_007e6410[2].xV = xV;
            DAT_007e6410[3].stPosition.xX = xX - xDiffX;
            DAT_007e6410[3].stPosition.xY = xY - xDiffY;
            DAT_007e6410[3].stPosition.xZ = xZ - xDiffZ;
            DAT_007e6414[3].ulColor = ulColor;
            DAT_007e6410[3].xU = xU;
            DAT_007e6410[3].xV = xV;
            DAT_007e6410 += 4;
            DAT_007e6414 += 4;
            DAT_00637dbc += 4;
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
        for (j = i + 1; j <= i + ulStep; j++)
        {
            if (d_stParticles[j].ucNewAxis)
                bNewAxis = TRUE;
        }
    }
    FUN_0048f280();
}

float FUN_0048e150(struct MTH3D_tdstVector_ *p_stCenter, float xRadius)
{
    struct MTH3D_tdstVector_ stCamera, stCenter, stDelta;
    struct MAT_tdstTransformation_ stInverse;

    MAT_fn_vFastInvert(&stInverse, GLI_BIG_GLOBALS->gs_st_CameraMatrix);
    stCamera.xX = stInverse.stTransformMatrix.stCol_3.xX;
    stCamera.xY = stInverse.stTransformMatrix.stCol_3.xY;
    stCamera.xZ = stInverse.stTransformMatrix.stCol_3.xZ;
    MAT_fn_vApplyOnVertex(&stCenter, GLI_BIG_GLOBALS->gs_st_CurrentMatrix, p_stCenter);
    stDelta.xX = stCenter.xX - stCamera.xX;
    stDelta.xY = stCenter.xY - stCamera.xY;
    stDelta.xZ = stCenter.xZ - stCamera.xZ;
    DAT_005bfb10 = 10000;
    DAT_00637db0 = 0;
    return MTH_M_xSqrt(MTH_M_xAdd(MTH_M_xAdd(MTH_M_xSqr(stDelta.xX), MTH_M_xSqr(stDelta.xY)), MTH_M_xSqr(stDelta.xZ))) - xRadius;
}

void FUN_0048f140(void)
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

void FUN_0048f280(void)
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

long FUN_0048f310(struct GLI_tdstMaterial_ *hMaterial)
{
    if (hMaterial != NULL && hMaterial->uwNumberOfDisplayNode > 1)
    {
        GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
        FUN_00485e60(hMaterial);
    }
    return 0;
}

void FUN_0048f340(struct MAT_tdstTransformation_ *p_stTransform, struct MTH3D_tdstVector_ *p_stAxis, float xSizeX, float xSizeY)
{
    struct MTH3D_tdstVector_ stCross, stFront, stDirection;

    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stTransform, &stFront);
    DAT_007e6420.xX = p_stAxis->xX;
    DAT_007e6420.xY = p_stAxis->xY;
    DAT_007e6420.xZ = p_stAxis->xZ;
    MTH3D_M_vNormalizeVector(&DAT_007e6420, &DAT_007e6420);
    MTH3D_M_vCrossProductVector(&stCross, &DAT_007e6420, &stDirection);
    MTH3D_M_vNormalizeVector(&DAT_007e6430, &stCross);
    DAT_007e6430.xX = DAT_007e6430.xX * xSizeX;
    DAT_007e6430.xY = DAT_007e6430.xY * xSizeX;
    DAT_007e6430.xZ = DAT_007e6430.xZ * xSizeX;
    DAT_007e6420.xX = DAT_007e6420.xX * xSizeY;
    DAT_007e6420.xY = DAT_007e6420.xY * xSizeY;
    DAT_007e6420.xZ = DAT_007e6420.xZ * xSizeY;
}

void FUN_0048f4d0(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GLI_tdstQuad_ *d_stQuads, long lNbQuads, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY)
{
    struct MAT_tdstTransformation_ stInverse;
    float xAxisXX, xAxisXY, xAxisXZ;
    float xAxisZX, xAxisZY, xAxisZZ;
    float xX, xY, xZ;
    unsigned long ulColor;
    long i;

    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    FUN_0047fe10();
    if (DAT_00637dc0 == NULL)
        DAT_00637dc0 = FUN_0048efc0(C_Quads);
    if (DAT_00637dc4 == NULL)
        DAT_00637dc4 = FUN_0048f020(C_Quads);
    if (DAT_00637dc8 == NULL)
        GLI_xCreateMaterial(&DAT_00637dc8);
    FUN_0048d260(&stInverse, p_stVpt);
    FUN_0048f340(&stInverse, &d_stQuads->stAxis, xSizeX, xSizeY);
    xAxisXX = DAT_007e6430.xX;
    xAxisXY = DAT_007e6430.xY;
    xAxisXZ = DAT_007e6430.xZ;
    xAxisZX = DAT_007e6420.xX;
    xAxisZY = DAT_007e6420.xY;
    xAxisZZ = DAT_007e6420.xZ;
    if (DAT_007e6414 == NULL)
        return;
    for (i = lNbQuads; i; i--, d_stQuads++)
    {
        if (!d_stQuads->bHidden)
        {
            ulColor = ((unsigned char)d_stQuads->xAlpha << 24) | 0xffffff;
            xX = d_stQuads->stPosition.xX;
            xY = d_stQuads->stPosition.xY;
            xZ = d_stQuads->stPosition.xZ;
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

void FUN_0048f890(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GLI_tdstQuad_ *d_stQuads, long lNbQuads, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY)
{
    struct MAT_tdstTransformation_ stInverse;
    float xAxisXX, xAxisXY, xAxisXZ;
    float xAxisZX, xAxisZY, xAxisZZ;
    float xX, xY, xZ;
    unsigned long ulColor;
    long i;

    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    FUN_0047fe10();
    FUN_0048d260(&stInverse, p_stVpt);
    xAxisXX = stInverse.stTransformMatrix.stCol_0.xX * xSizeX;
    xAxisXY = stInverse.stTransformMatrix.stCol_0.xY * xSizeX;
    xAxisXZ = stInverse.stTransformMatrix.stCol_0.xZ * xSizeX;
    xAxisZX = stInverse.stTransformMatrix.stCol_1.xX * xSizeY;
    xAxisZY = stInverse.stTransformMatrix.stCol_1.xY * xSizeY;
    xAxisZZ = stInverse.stTransformMatrix.stCol_1.xZ * xSizeY;
    if (DAT_007e6414 != NULL)
    {
        for (i = lNbQuads; i; i--, d_stQuads++)
        {
            if (!d_stQuads->bHidden)
            {
                ulColor = ((unsigned char)d_stQuads->xAlpha << 24) | 0xffffff;
                xX = d_stQuads->stPosition.xX;
                xY = d_stQuads->stPosition.xY;
                xZ = d_stQuads->stPosition.xZ;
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
