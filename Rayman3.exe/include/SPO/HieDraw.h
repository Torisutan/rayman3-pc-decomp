#ifndef __SPO_HIEDRAW_H__
#define __SPO_HIEDRAW_H__

#include "acp_base.h"
#include "GAM/MultiVP.h"

struct GEO_tdstColor_;
struct GEO_tdstGeometricObject_;
union GEO_tduVSObject_;
struct GLD_tdstDeviceAttributes_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct PO_tdstPhysicalObject_;
struct _tdstCheapCharacterList;

struct GEO_tdstVisualSet_ {
    float xLastDistance;
    short xNbLodDefinitions;
    short xType;
    int d_xThresholdsTable;
    union GEO_tduVSObject_* d_p_stLodDefinitions;
    int d_hRLI;
    int lNumberOfRLI;
};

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

void GLI_fn_SinusEffect_vSetState(char _cState);
void GLI_vLockAnimatedTexture(struct GLI_tdstMaterial_* _hMaterial);
void GLI_vSetCurrentAnimatedTextureNumber(struct GLI_tdstMaterial_* hMaterial, int lTextureNumber);
void GLI_xSetMaterialDiffuseCoef(struct GLI_tdstMaterial_* hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xSetMaterialSpecularCoef(struct GLI_tdstMaterial_* hMaterial, int lSpecularExponent, struct GEO_tdstColor_* p_stColor);
void GLI_xSetMaterialType(struct GLI_tdstMaterial_* hMaterial, unsigned int xMType);
void GLD_bGetDeviceAttributes(short hDev, struct GLD_tdstDeviceAttributes_* p_stAttrib);
void GLI_vFogOff(void);
void GLI_vFogOn(void);
void GLI_vPopLightsInViewport(int lUnused, unsigned int lNbLightsToPop);
struct GEO_tdstVisualSet_* PO_fn_hGetVisualSet(struct PO_tdstPhysicalObject_* _hPhysicalObject);
void GLIPS2_vManageLightsForThisCharacter(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int bBoundingSphere, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius);
void GLIPS2_vSendCharacterVisualSetToViewport(struct GEO_tdstVisualSet_* p_stVisualSet, int lDrawModeMask);
char GLI_fn_SinusEffect_cIsSecondViewportAffected(void);
char GLI_fn_SinusEffect_vGetState(void);
void GLI_vDrawVisualSetDynamicShadow(struct GEO_tdstVisualSet_* p_stVisualSet);
void GLI_vGetVisualSetLOD(struct GEO_tdstVisualSet_* p_stVisualSet, int lNumberOfLodToGet, float* p_xThreshold, struct GEO_tdstGeometricObject_** h_stObject);
void GLI_vSetDynShadowParam(int iOnOff, void* pUnused, float fLength, int lLevel, int lCloseState);
void GLI_vSetDynShadowState(unsigned char bOnOff);
void GLI_xSetMaterialTexture(struct GLI_tdstMaterial_* hMaterial, struct GLI_tdstTexture_* p_stTexture);
void GLI_xSetViewportLightsOnOff(unsigned char bOnOff);
void HIE_fn_SendListOfFakeInstanceToViewport(struct GLD_tdstViewportAttributes_* _hVpt, struct _tdstCheapCharacterList* pCharList);
int HIE_fn_bFindMirrorInHierarchy(struct HIE_tdstSuperObject_* _hSprObj);
ACP_tdxBool HIE_fn_bSendSPOToFixViewport(struct GLD_tdstViewportAttributes_* p_stFixViewportAttr, int _lDrawMask);
void HIE_fn_hFindAllMirrorsInHierarchy(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, struct HIE_tdstSuperObject_** p_hHandleOfMirror, struct GEO_tdstGeometricObject_** p_hHandleOfGeometricMirror, short* p_shNbOfMirrors, short shNbMaxOfMirrors);
struct GEO_tdstGeometricObject_* HIE_fn_p_stGetGeometricObjectFromSuperObject(struct HIE_tdstSuperObject_* h_SuperObject);
void HIE_fn_vFastPS2PushMatrix(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vSendCharacterDynShadowToViewPort(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask);
void HIE_fn_vSendCharacterModulesToViewPortPS2(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask);
void HIE_fn_vSendCharacterToViewportPS2(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask, int _lCullingResult);
void HIE_fn_vSendSPOToFixViewport(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask, int _lCullingResult);
void HIE_fn_vSendStaticWorldToViewport(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask, int _lCullingResult);
void SHW_fn_vInitShadow(short _hGLDDevice, int bMustAlloc);

#endif
