#ifndef __GLI_MATERIAL_H__
#define __GLI_MATERIAL_H__

#include "HDL.h"

struct GEO_tdstColor_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;

int GLI_lGetCurrentAnimatedTextureNumber(ACP_tdxHandleOfMaterial hMaterial);
int GLI_lGetMaterialNumberOfAnimatedTexture(ACP_tdxHandleOfMaterial hMaterial);
void GLI_xGetMaterialAmbientCoef(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xGetMaterialColor(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xGetMaterialDiffuseCoef(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xGetMaterialSpecularCoef(ACP_tdxHandleOfMaterial hMaterial, int* p_lSpecularExponent, struct GEO_tdstColor_* p_stColor);
void GLI_xGetMaterialTextureScrollingCoef(ACP_tdxHandleOfMaterial hMaterial, int lUnused, int* p_bSwitch, float* p_fUSpeed, float* p_fVSpeed);
void GLI_xSetMaterialTextureDecalage(ACP_tdxHandleOfMaterial hMaterial, long lNumberOfTexture, long bSwitch, float fUSpeed, float fVSpeed);
void GLI_xSetMaterialTextureScrollingCoef(struct GLI_tdstMaterial_*, int, int, float, float);
void GLI_xSetMaterialTextureScrollingOnOff(struct GLI_tdstMaterial_*, int);
void GLI_vLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial);
void GLI_vSetCurrentAnimatedTextureNumber(ACP_tdxHandleOfMaterial hMaterial, int lTextureNumber);
void GLI_vSetMaterialAsChromed(ACP_tdxHandleOfMaterial hMaterial, int bChromed);
void GLI_vUnLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial);
void GLI_xSetMaterialAmbientCoef(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xSetMaterialColor(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xSetMaterialDiffuseCoef(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xSetMaterialSpecularCoef(ACP_tdxHandleOfMaterial hMaterial, int lSpecularExponent, struct GEO_tdstColor_* p_stColor);
void GLI_xCreateMaterial(struct GLI_tdstMaterial_** hMaterial);
void GLI_xSetMaterialType(ACP_tdxHandleOfMaterial hMaterial, unsigned int xMType);
int GLI_Material_fn_lSetTextureOp(ACP_tdxHandleOfMaterial _hVisualMat, int _lIndex, int _lTextureOp);
void GLI_xSetMaterialTexture(ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_* p_stTexture);

#endif
