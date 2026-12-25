#ifndef __GLI_SPECIF_PC_DRAWLIST_H__
#define __GLI_SPECIF_PC_DRAWLIST_H__

#include "GLI/GLI_BigGlobals.h"
#include "GLI/Specif/d3d8.h"

#define GLI_C_lNbDrawElementsPerBlock	1024
#define GLI_C_lNbDrawMatricesPerBlock	256
#define GLI_C_lNbDrawStatesPerBlock	256
#define GLI_C_lNbLightsPerDrawState	8

struct GLI_tdstLight_;
struct IPO_tdstInstanciatedPhysicalObject_;

typedef struct GLI_tdstDrawState_
{
    unsigned char ucNbLights;
    struct GLI_tdstLight_ *a8_p_stLight[GLI_C_lNbLightsPerDrawState];
    unsigned long ulAmbientColor;
    float xGlobalAlpha;
    long lDrawModeMask;
} GLI_tdstDrawState;

typedef struct GLI_tdstDrawElement_
{
    long lType;
    struct IPO_tdstInstanciatedPhysicalObject_ *hIPO;
    void *p_vElement;
    struct GEO_tdstGeometricObject_ *p_stObj;
    D3DMATRIX *p_stMatrix;
    struct MAT_tdstTransformation_ stMatrix;
    GLI_tdstDrawState *p_stState;
    struct tdstFogParams_ stFog;
    struct ISI_tdstColor_ *p_stRLI;
    long lCurrentDrawMask;
    long xSkinIndex;
    long hSkinMaterial;
    long lUnknown_A0;
    struct GLI_tdstDrawElement_ *p_stNext;
    long lPriority;
} GLI_tdstDrawElement;

typedef struct GLI_tdstDrawSpriteList_
{
    struct GEO_tdstIndexedSprite_ *d_stSprite;
    short xNbSprites;
    unsigned long ulUnknown08;
    struct GEO_tdstGeometricObject_ *p_stObj;
} GLI_tdstDrawSpriteList;

typedef struct GLI_tdstDrawElementBlock_
{
    GLI_tdstDrawElement a_stElement[GLI_C_lNbDrawElementsPerBlock];
    struct GLI_tdstDrawElementBlock_ *p_stNext;
} GLI_tdstDrawElementBlock;

typedef struct GLI_tdstDrawMatrixBlock_
{
    D3DMATRIX a_stMatrix[GLI_C_lNbDrawMatricesPerBlock];
    struct GLI_tdstDrawMatrixBlock_ *p_stNext;
} GLI_tdstDrawMatrixBlock;

typedef struct GLI_tdstDrawStateBlock_
{
    GLI_tdstDrawState a_stState[GLI_C_lNbDrawStatesPerBlock];
    struct GLI_tdstDrawStateBlock_ *p_stNext;
} GLI_tdstDrawStateBlock;

typedef struct GLI_tdstDrawElementList_
{
    GLI_tdstDrawElementBlock stFirstBlock;
    GLI_tdstDrawElementBlock *p_stCurrentBlock;
    GLI_tdstDrawElement *p_stCurrent;
    long lNbBlocks;
    long lCurrentBlock;
    long lNbInBlock;
} GLI_tdstDrawElementList;

typedef struct GLI_tdstDrawMatrixList_
{
    GLI_tdstDrawMatrixBlock stFirstBlock;
    GLI_tdstDrawMatrixBlock *p_stCurrentBlock;
    D3DMATRIX *p_stCurrent;
    long lNbBlocks;
    long lCurrentBlock;
    long lNbInBlock;
} GLI_tdstDrawMatrixList;

typedef struct GLI_tdstDrawStateList_
{
    GLI_tdstDrawStateBlock stFirstBlock;
    GLI_tdstDrawStateBlock *p_stCurrentBlock;
    GLI_tdstDrawState *p_stCurrent;
    long lNbBlocks;
    long lCurrentBlock;
    long lNbInBlock;
    long lFlags;
    long lNbLightsEnabled;
} GLI_tdstDrawStateList;

typedef struct GLI_tdstDrawList_
{
    GLI_tdstDrawElementList stElements;
    GLI_tdstDrawMatrixList stMatrices;
    GLI_tdstDrawStateList stStates;
    GLI_tdstDrawElement *p_stFirstSorted;
} GLI_tdstDrawList;

#define GLI_C_lNbDrawLists	3
#define GLI_DRAW_LIST ((GLI_tdstDrawList *)GLI_BIG_GLOBALS->pvUnknown_5A668)

#define GLI_M_ulColorOfBytes(_A, _R, _G, _B) \
    ((((((((unsigned long)(_A) << 8) | (unsigned char)(_R)) << 8) | (unsigned char)(_G)) << 8) | (unsigned char)(_B)))

#define GLI_M_vSetRenderState( _ulCurrent, _eState, _ulValue ) \
    if ((_ulCurrent) != (_ulValue)) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, (_eState), (_ulValue)); \
        (_ulCurrent) = (_ulValue); \
    }

#define GLI_M_vSetTextureStageState( _ulCurrent, _ulStage, _eState, _ulValue ) \
    if ((_ulCurrent) != (_ulValue)) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, (_ulStage), (_eState), (_ulValue)); \
        (_ulCurrent) = (_ulValue); \
    }

typedef struct GLI_tdstSpriteVertex_ {
    struct MTH3D_tdstVector_ stPosition;
    unsigned long ulColor;
    float xU;
    float xV;
} GLI_tdstSpriteVertex;

#endif
