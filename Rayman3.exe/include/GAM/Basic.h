#ifndef __GAM_BASIC_H__
#define __GAM_BASIC_H__

#include "GAM/transition.h"
#include "acp_base.h"

struct MTH3D_tdstVector_;

struct stLoadingLevelProperty {
    unsigned short uwMaskValue;
    char szScriptTag[2];
};

extern unsigned short GAM_g_uwLoadingLevel;
extern struct stLoadingLevelProperty GAM_g_a_stLoadingLevel_Properties[2];
extern enum GAM_eLoadingMode g_a_cAllocModeStack[10];
extern int g_iAllocModePos;
extern int g_lCurrentFrameSave;

void GAM_fn_vAskToChangeLevel(char* szNewLevelName, ACP_tdxBool bSaveGame);
void AskForLevelStart(void);
unsigned char GAM_fn_bIsEngineInFixMode(void);
unsigned char GAM_fn_bIsEngineInLevelMode(void);
unsigned char GAM_fn_bIsEngineInTransitionMode(void);
unsigned char GAM_fn_bLoadBitmapForAGO(int NumeroBitmap, char* p_ucFilenameOrMemoryAddress, unsigned char ucType, int NumeroVp, struct MTH3D_tdstVector_* p_stV1, struct MTH3D_tdstVector_* p_stV2);
unsigned short GAM_fn_uwGetEngineLoading(void);
unsigned char GAM_fn_vGetLoadingLevel(unsigned int _uiLevelTag);
void GAM_fn_vGetRandomMapAndDemoName(char** pp_cMapName, char** pp_cDemoName);
void GAM_fn_vPopAllocMode(void);
void GAM_fn_vPushAllocMode(enum GAM_eLoadingMode eMode);
void GAM_fn_vSetEngineInFixMode(void);
void GAM_fn_vSetEngineInLevelMode(void);
void GAM_fn_vSetEngineInTransitionMode(void);
void GAM_fn_vSetLoadingLevel(char* _szLevelTag);
void GAM_fn_vTreatExeParameters(void);
int GLI_fnl_InitDll(void);
unsigned char fn_bIsEngineInPause(void);
unsigned char fn_bIsNextLevelNameValid(void);
int fn_lGetSubMapNumber(void);
char* fn_p_szGetFirstLevelName(void);
char* fn_p_szGetLevelName(void);
char* fn_p_szGetNextLevelName(void);
void fn_vFreeNextLevelName(void);
void fn_vInitAndRegisterAllScriptSections(void);
void fn_vResetEngineFromPaused(void);
void fn_vSetDisplayFlag(unsigned int ulFlag, unsigned char ucValue);
void fn_vSetEngineInPaused(void);
void fn_vSetGLIDisplayFlag(unsigned int* p_DisplayMode, unsigned int ulFlag, unsigned char ucValue);
void fn_vSetLevelName(char* _szName);
void fn_vChangeEngineMode(unsigned char eNewMode);
void GAM_fn_vActualizeAllGameViewportSize(void);
void GAM_fn_vCreateGameDeviceAndViewPorts(void);
void GAM_fn_vDestroyGameDeviceAndViewPorts(void);
void fn_vChangeViewPortPercent(unsigned char _ucVPIndex, unsigned int _ulMode, unsigned int _ulWhat, unsigned int _ulWidth, unsigned int _ulHeight, unsigned int _ulClipTop, unsigned int _ulClipLeft, unsigned int _ulClipBottom, unsigned int _ulClipRight, int _iPosX, int _iPosY);
void fn_vChangeViewportRatio(unsigned char _ucVPIndex, unsigned int ulMode, float xRatio);
void fn_vReputGameViewportCamera(void);

extern struct stLoadingLevelProperty GAM_g_a_stLoadingLevel_Properties[2];

#endif
