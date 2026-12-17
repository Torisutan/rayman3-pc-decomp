#ifndef __SCT_SECTDRAW_H__
#define __SCT_SECTDRAW_H__

struct GEO_tdstColor_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstLight_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct SECT_tdstSector_;

struct SECT_tdstListOfSOSectorsInGraphicInteraction_ {
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hNextBrotherSLk;
    short wLevelOfDetail;
    char cDisplayMode;
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
};

struct SECT_tdstListOfStaticLights_ {
    struct SECT_tdstListOfStaticLights_* hNextBrotherSLk;
    struct GLI_tdstLight_* hStaticLights;
};

extern unsigned char g_bInGameMenu;
extern unsigned int SCT_g_DrawingMirrored;
extern unsigned short SECT_g_uwActiveSectorList_NumberOfElements;
extern unsigned int g_bDisplayingActors;
extern struct HIE_tdstSuperObject_* g_pActorBeingDisplayed;

unsigned short GLI_lGetLightType(struct GLI_tdstLight_* p_stLight);
void GLIPS2_vPrepareCullingForThisFrame(struct GLD_tdstViewportAttributes_* p_stVpt);
void GLIPS2_vPrepareDisplay(struct GLD_tdstViewportAttributes_* p_stVpt);
float GLI_fn_xFogGetBlendFar(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetBlendNear(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetFar(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetInfinite(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetNear(struct GLI_tdstLight_* p_stLight);
unsigned char GLI_ucGetObjectLighted(struct GLI_tdstLight_* p_stLight);
void GLI_vAddLightToViewport(struct GLD_tdstViewportAttributes_* p_stVpt, struct GLI_tdstLight_* p_stLight);
void GLI_vClearListOfLightInViewport(void);
void GLI_vDMASendObject(unsigned int hSdl);
void GLI_vDMASendTransparentObject(unsigned int DisplayList);
void GLI_vResetTableOfActiveLightsForChar(char _cValue);
void GLI_vSetFog2(float xBlendNear, float xNear, float xBlendFar, float xFar, float xInfinite, struct GEO_tdstColor_* p_stColor);
void GLI_vSetModifierIntensity(int lMul, int lAdd);
void GLI_vSetOptimizedSDC(int flag);
void GLI_vUpdateFogFromSector(struct SECT_tdstSector_* hSectorObject);
void GLI_xGetLightColor(struct GLI_tdstLight_* p_stLight, struct GEO_tdstColor_* p_stColor);
int SCT_fn_lSendSectorToViewportStatic(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask);
void SCT_fn_vSendSectorToViewportDynamic(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask, int _lCullingResult);
void SCT_fn_vSendSectorWhereIAmToViewport(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask);
void SCT_vClearCop0Register24(void);
void SCT_vClearCop0Register24Sync(void);
void SECT_fn_vAddSectorInList(struct HIE_tdstSuperObject_* _hSectorSO);
void SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector);
void SECT_fn_vSendDynamicLightsOfASector();
void SECT_fn_vSendFogToViewport(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector);
void SCT_vClearCop0Register24Sched(void);

#endif
