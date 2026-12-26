#include "GLI.h"

#include "ago.h"
#include "GAM.h"
#include "SCT.h"
#include "HIE.h"
#include "MAT.h"
#include "GLI/Specif/cache.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DrawList.h"
#include <math.h>

#include "MTH.h"
#include "SPO.h"

void FUN_0047cc80(MTH_tdxReal xAlpha);
MTH_tdxReal FUN_0047cd00(void);
void FUN_0047cdc0(void);
void FUN_00472310(unsigned long ulNbVertices);
void FUN_004782e0(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2]);
extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial;
extern GLI_tdstSpriteVertex *DAT_007eb1ec;
extern unsigned long     DAT_007eb1f0;
extern struct MAT_tdstTransformation_ GLI_g_stInvertedCameraMatrix;

unsigned char fn_bDisplaySky(void *hCamSector, void *hCamera, void *p_stVpt)
{
    struct GLD_tdstViewportAttributes_ *p_stVptAttr;
    struct SECT_tdstSector_ *hSectorObject;
    struct MTH3D_tdstVector_ a3_stVector[3];
    float a4_a4_xCorner[4][4];
    float a4_a2_xUV[4][2];
    float xAlpha;
    long lSavedFog;

    p_stVptAttr = (struct GLD_tdstViewportAttributes_ *)p_stVpt;
    hSectorObject = (struct SECT_tdstSector_ *)HIE_fn_hGetSuperObjectObject((struct HIE_tdstSuperObject_ *)hCamSector);
    if (hSectorObject->pSkyVisualMaterial == NULL)
        return 0;

    MTH3D_M_vCopyVector(&a3_stVector[0], &((struct MAT_tdstTransformation_ *)hCamera)->stTransformMatrix.stCol_0);
    MTH3D_M_vCopyVector(&a3_stVector[1], &((struct MAT_tdstTransformation_ *)hCamera)->stTransformMatrix.stCol_1);
    MTH3D_M_vCopyVector(&a3_stVector[2], &((struct MAT_tdstTransformation_ *)hCamera)->stTransformMatrix.stCol_2);

    if (MTH3D_M_xGetZofVector(&a3_stVector[0]) > 0.9f)
        xAlpha = 0.0f;
    else
        xAlpha = (float)-(atan2(MTH3D_M_xGetYofVector(&a3_stVector[0]), MTH3D_M_xGetXofVector(&a3_stVector[0])) * 0.3183098861837907);

    a4_a4_xCorner[0][0] = (float)p_stVptAttr->dwClipLeftInPix;
    a4_a4_xCorner[0][1] = (float)p_stVptAttr->dwClipTopInPix;
    a4_a4_xCorner[1][0] = (float)p_stVptAttr->dwClipRightInPix;
    a4_a4_xCorner[1][1] = (float)p_stVptAttr->dwClipTopInPix;
    a4_a4_xCorner[2][0] = (float)p_stVptAttr->dwClipRightInPix;
    a4_a4_xCorner[2][1] = (float)p_stVptAttr->dwClipBottomInPix;
    a4_a4_xCorner[3][0] = (float)p_stVptAttr->dwClipLeftInPix;
    a4_a4_xCorner[3][1] = (float)p_stVptAttr->dwClipBottomInPix;

    a4_a2_xUV[0][0] = xAlpha;
    a4_a2_xUV[0][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]);
    a4_a2_xUV[1][0] = xAlpha + 1.0f;
    a4_a2_xUV[1][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]);
    a4_a2_xUV[2][0] = xAlpha + 1.0f;
    a4_a2_xUV[2][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]) + 1.0f;
    a4_a2_xUV[3][0] = xAlpha;
    a4_a2_xUV[3][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]) + 1.0f;

    FUN_0047cc80(1.0f);

    GLI_BIG_GLOBALS->hCurrentMaterial = hSectorObject->pSkyVisualMaterial;
    GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBFF;
    GLI_BIG_GLOBALS->lCurrentDrawMask = 0xFFFFFBFF;
    lSavedFog = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_BIG_GLOBALS->xFogIsOn = 2;
    FUN_0047cdc0();
    FUN_004782e0(a4_a4_xCorner, a4_a2_xUV);
    GLI_BIG_GLOBALS->xFogIsOn = lSavedFog;
    return 1;
}

void GLI_vDisplayFrame(struct MTH3D_tdstVector_ *pPosition,
                       struct MTH3D_tdstVector_ *pDirection,
                       MTH_tdxReal Transparency,
                       struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    MTH_tdxReal xSavedAlpha;

    xSavedAlpha = FUN_0047cd00();
    GLI_vSetGlobalAlpha(Transparency);

    gs_hDefaultMaterial->stAmbient.xB = 0.0f;
    gs_hDefaultMaterial->stAmbient.xG = 0.0f;
    gs_hDefaultMaterial->stAmbient.xR = 0.0f;

    GLI_vDraw2DSpriteWithPercent(
        _p_stViewport,
        pPosition->xX,  pPosition->xY,
        pDirection->xX, pDirection->xY,
        gs_hDefaultMaterial);

    FUN_0047cc80(xSavedAlpha);
}

int GLI_vDrawWorldSpriteWithUVsOpt(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, float xU0, float xV0, float xU1, float xV1, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned int AnimTime)
{
    struct MTH3D_tdstVector_ stX;
    struct MTH3D_tdstVector_ stY;
    unsigned long ulColor;
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)AnimTime;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    ulColor = ((unsigned long)(unsigned char)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    stX.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xX * xSizeX;
    stX.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xY * xSizeX;
    stX.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xZ * xSizeX;
    stY.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xX * xSizeY;
    stY.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xY * xSizeY;
    stY.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xZ * xSizeY;
    FUN_00472310(4);
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xX = p_stCenter->xX + stX.xX + stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xX = p_stCenter->xX + stX.xX - stY.xX;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xX = p_stCenter->xX - stX.xX + stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xX = p_stCenter->xX - stX.xX - stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xZ = p_stCenter->xZ + stX.xZ - stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xZ = p_stCenter->xZ - stX.xZ - stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xZ = p_stCenter->xZ - stX.xZ + stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xZ = p_stCenter->xZ + stX.xZ + stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xY = p_stCenter->xY - stX.xY + stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xY = p_stCenter->xY + stX.xY + stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xY = p_stCenter->xY + stX.xY - stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xY = p_stCenter->xY - stX.xY - stY.xY;
    DAT_007eb1ec[DAT_007eb1f0].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 1].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 2].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 3].ulColor = ulColor;
    DAT_007eb1ec[DAT_007eb1f0].xU = xU0;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xU = xU1;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xU = xU1;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xU = xU0;
    DAT_007eb1ec[DAT_007eb1f0].xV = xV1;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xV = xV1;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xV = xV0;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xV = xV0;
    DAT_007eb1f0 += 4;
    return g_bHasTextureAnimationFinished;
}

int GLI_vDrawWorldSpriteWithUVAnimation(struct GLI_tdstMaterial_ *hMaterial, struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, float AnimTime)
{
    struct MTH3D_tdstVector_ stX;
    struct MTH3D_tdstVector_ stY;
    unsigned long ulColor;
    long lDrawModeMask;
    unsigned long ulNbFrames, ulRow;
    float xFrame, xSpeed, xU0, xV0, xU1, xV1;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = AnimTime;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    ulColor = ((unsigned long)(unsigned char)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    stX.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xX * xSizeX;
    stX.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xY * xSizeX;
    stX.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xZ * xSizeX;
    stY.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xX * xSizeY;
    stY.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xY * xSizeY;
    stY.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xZ * xSizeY;
    FUN_00472310(4);
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xX = p_stCenter->xX + stX.xX + stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xX = p_stCenter->xX + stX.xX - stY.xX;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xX = p_stCenter->xX - stX.xX + stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xX = p_stCenter->xX - stX.xX - stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xZ = p_stCenter->xZ + stX.xZ - stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xZ = p_stCenter->xZ - stX.xZ - stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xZ = p_stCenter->xZ - stX.xZ + stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xZ = p_stCenter->xZ + stX.xZ + stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xY = p_stCenter->xY - stX.xY + stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xY = p_stCenter->xY + stX.xY + stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xY = p_stCenter->xY + stX.xY - stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xY = p_stCenter->xY - stX.xY - stY.xY;
    DAT_007eb1ec[DAT_007eb1f0].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 1].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 2].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 3].ulColor = ulColor;
    ulNbFrames = (unsigned long)hMaterial->stDiffuse.xR;
    xSpeed = hMaterial->stDiffuse.xG;
    if (xSpeed == 0.0f)
        xSpeed = 0.05f;
    xFrame = (float)(unsigned long)((gs_fCoefOfMultiplicationForAnimatedTexture - AnimTime) / (g_AGO_AnimTimeScale * xSpeed) * 0.001f);
    if (xFrame >= (float)ulNbFrames)
        xFrame = (float)(ulNbFrames - 1);
    ulRow = (unsigned long)(xFrame * 0.25f);
    xV0 = ulRow * 0.25f;
    xV1 = xV0 + 0.25f;
    xU0 = ((unsigned long)xFrame - ulRow * 4) * 0.25f;
    xU1 = xU0 + 0.25f;
    xV0 = 1.0f - xV0;
    xV1 = 1.0f - xV1;
    DAT_007eb1ec[DAT_007eb1f0].xU = xU0;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xU = xU1;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xU = xU1;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xU = xU0;
    DAT_007eb1ec[DAT_007eb1f0].xV = xV1;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xV = xV1;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xV = xV0;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xV = xV0;
    DAT_007eb1f0 += 4;
    return g_bHasTextureAnimationFinished;
}

int GLI_vDrawWorldSpriteWithUVsOrientedOpt(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, float xU0, float xV0, float xU1, float xV1, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned int AnimTime, float xAngle)
{
    struct MTH3D_tdstVector_ stX;
    struct MTH3D_tdstVector_ stY;
    unsigned long ulColor;
    long lDrawModeMask;
    struct MTH3D_tdstVector_ stRotX;
    struct MTH3D_tdstVector_ stRotY;
    float xCos, xSin;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)AnimTime;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    ulColor = ((unsigned long)(unsigned char)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    stX.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xX * xSizeX;
    stX.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xY * xSizeX;
    stX.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xZ * xSizeX;
    stY.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xX * xSizeY;
    stY.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xY * xSizeY;
    stY.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xZ * xSizeY;
    xCos = MTH_M_xCos(xAngle);
    xSin = MTH_M_xSin(xAngle);
    stRotX.xX = xCos * stX.xX - xSin * stY.xX;
    stRotX.xY = xCos * stX.xY - xSin * stY.xY;
    stRotX.xZ = xCos * stX.xZ - xSin * stY.xZ;
    stRotY.xX = xCos * stY.xX + xSin * stX.xX;
    stRotY.xY = xCos * stY.xY + xSin * stX.xY;
    stRotY.xZ = xCos * stY.xZ + xSin * stX.xZ;
    FUN_00472310(4);
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xX = p_stCenter->xX + stRotX.xX + stRotY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xX = p_stCenter->xX + stRotX.xX - stRotY.xX;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xX = p_stCenter->xX - stRotX.xX + stRotY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xX = p_stCenter->xX - stRotX.xX - stRotY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xZ = p_stCenter->xZ + stRotX.xZ - stRotY.xZ;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xZ = p_stCenter->xZ - stRotX.xZ - stRotY.xZ;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xZ = p_stCenter->xZ - stRotX.xZ + stRotY.xZ;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xZ = p_stCenter->xZ + stRotX.xZ + stRotY.xZ;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xY = p_stCenter->xY - stRotX.xY + stRotY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xY = p_stCenter->xY + stRotX.xY + stRotY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xY = p_stCenter->xY + stRotX.xY - stRotY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xY = p_stCenter->xY - stRotX.xY - stRotY.xY;
    DAT_007eb1ec[DAT_007eb1f0].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 1].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 2].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 3].ulColor = ulColor;
    DAT_007eb1ec[DAT_007eb1f0].xU = xU0;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xU = xU1;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xU = xU1;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xU = xU0;
    DAT_007eb1ec[DAT_007eb1f0].xV = xV1;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xV = xV1;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xV = xV0;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xV = xV0;
    DAT_007eb1f0 += 4;
    return g_bHasTextureAnimationFinished;
}
