#ifndef __SPO_HIEDRAW_H__
#define __SPO_HIEDRAW_H__

#include "GLD/GLD_Pub.h"
#include "HDL.h"

struct GEO_tdstGeometricObject_;
struct GEO_tdstVisualSet_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct _tdstCheapCharacterList;

extern unsigned int g_lNbListOfCheapCharacterList;
extern short g_p_hHandleOfElementForShadow[10];
extern struct GLD_tdstDeviceAttributes_ g_stDevAttrib;
extern int GLI_g_CurrentSkinIndex;
extern int GLI_g_CurrentSkinMaterial;
extern unsigned int GLI_g_NbSkinsForThisCharacter;
extern short GLI_g_SkinIndice[4];
extern int GLI_g_SkinMaterials[4];
extern int Global_CharacterBeingDisplayed;
extern struct GLI_tdstMaterial_* g_hShadowPolygonVisualMaterial;
extern struct GEO_tdstGeometricObject_* g_p_hHandleOfGeometricShadowObject[10];
extern struct GLI_tdstTexture_* g_p_stTextureOfTextureShadow;

void GLIPS2_vManageLightsForThisCharacter(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int bBoundingSphere, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius);
void GLIPS2_vSendCharacterVisualSetToViewport(struct GEO_tdstVisualSet_* p_stVisualSet, int lDrawModeMask);
void GLI_vDrawVisualSetDynamicShadow(struct GEO_tdstVisualSet_* p_stVisualSet);
void GLI_vSetDynShadowParam(unsigned char bOnOff, struct MTH3D_tdstVector_* p_stLightDir, int lLevel, float fLength, unsigned char ucCloseState);
void GLI_vSetDynShadowState(unsigned char bOnOff);
void HIE_fn_SendListOfFakeInstanceToViewport(struct GLD_tdstViewportAttributes_* _hVpt, struct _tdstCheapCharacterList* pCharList);
int HIE_fn_bFindMirrorInHierarchy(struct HIE_tdstSuperObject_* _hSprObj);
ACP_tdxBool HIE_fn_bSendSPOToFixViewport(struct GLD_tdstViewportAttributes_* p_stFixViewportAttr, int _lDrawMask);
void HIE_fn_hFindAllMirrorsInHierarchy(GLD_tdxHandleToViewportAttributes _hVpt, struct HIE_tdstSuperObject_* _hSprObj, struct HIE_tdstSuperObject_** p_hHandleOfMirror, struct GEO_tdstGeometricObject_** p_hHandleOfGeometricMirror, short* p_shNbOfMirrors, short shNbMaxOfMirrors);
struct GEO_tdstGeometricObject_* HIE_fn_p_stGetGeometricObjectFromSuperObject(struct HIE_tdstSuperObject_* h_SuperObject);
void HIE_fn_vFastPS2PushMatrix(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vSendCharacterDynShadowToViewPort(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask);
void HIE_fn_vSendCharacterModulesToViewPortPS2(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask);
void HIE_fn_vSendCharacterToViewportPS2(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask, int _lCullingResult);
void HIE_fn_vSendSPOToFixViewport(GLD_tdxHandleToViewportAttributes _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask, int _lCullingResult);
void HIE_fn_vSendStaticWorldToViewport(GLD_tdxHandleToViewportAttributes _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask, int _lCullingResult);
void HIE_vSetCharactereRLI(unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, float xPercent);

#endif
