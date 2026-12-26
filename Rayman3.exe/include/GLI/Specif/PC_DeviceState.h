#ifndef __GLI_SPECIF_PC_DEVICESTATE_H__
#define __GLI_SPECIF_PC_DEVICESTATE_H__

#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DrawList.h"

#define GLI_C_lNbTextureStages	8

typedef struct GLI_tdstRenderStates_
{
    unsigned long ulSrcBlend;
    unsigned long ulDestBlend;
    float xCullMode;
    unsigned long ulUnknown0C;
    float xFogStart;
    float xFogEnd;
    unsigned long ulFogColor;
    unsigned long ulZFunc;
    unsigned long ulUnknown20;
    unsigned long ulUnknown24;
    unsigned long ulUnknown28;
    unsigned long ulFogEnable;
    unsigned long ulAlphaTestEnable;
    unsigned long ulAlphaBlendEnable;
    unsigned long ulUnknown38;
    unsigned long ulZWriteEnable;
    unsigned long ulUnknown40;
    unsigned long ulNormalizeNormals;
    unsigned long ulColorWriteEnable;
} GLI_tdstRenderStates;

typedef struct GLI_tdstTextureStage_
{
    unsigned long a6_ulState[6];
    unsigned long ulAddressU;
    unsigned long ulAddressV;
    float xTextureTransformFlags;
    float xTexCoordIndex;
    IDirect3DTexture8 *p_stTexture;
} GLI_tdstTextureStage;

extern GLI_tdstRenderStates DAT_007eaf60;
extern GLI_tdstTextureStage DAT_007eb020[GLI_C_lNbTextureStages];

#define GLI_M_vSetTextureBlendState( _ulStage, _eState, _ulValue ) \
    GLI_M_vSetTextureStageState(DAT_007eb020[_ulStage].a6_ulState[(_eState) - 1], _ulStage, _eState, _ulValue)

#define GLI_M_vSetCullMode( _eMode ) \
    if (DAT_007eaf60.xCullMode != (float)(_eMode)) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, (_eMode)); \
        DAT_007eaf60.xCullMode = (float)(_eMode); \
    }

#endif
