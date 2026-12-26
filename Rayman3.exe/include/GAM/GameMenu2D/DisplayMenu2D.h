#ifndef __GAM_GAMEMENU2D_DISPLAYMENU2D_H__
#define __GAM_GAMEMENU2D_DISPLAYMENU2D_H__

#include <stddef.h>
#include <string.h>

struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;

struct _tdstBinarizedDataForMenu {
    int hText;
};

struct tdst_Album_ {
    float fPicturePercentage;
    int bMoveForward;
    int bMoveBackward;
    char szFileName[256];
    int lPreviousNextInc;
    int lSnapID;
    int lSnapID2;
};

extern int g_CurrentColForSelection;
extern int g_CurrentLineForSelection;
extern char g_CurrentNameForSavePage[10];
extern int g_FirstArcadeNameText;
extern int g_FirstCineNameText;
extern unsigned char g_NbArcadeOpen;
extern unsigned char g_NbCharForSaveName;
extern int g_NbColForSelection;
extern int g_NbLineForSelection;
extern int g_NoValidate;
extern int g_StartMenuPage;
extern float g_XText;
extern struct _tdstBinarizedDataForMenu g_aBinDataForMenu[131];
extern int g_bAlbumIsWorking;
extern int g_bAlbumLoadInProgress;
extern struct GLI_tdstMaterial_* g_hBGMaterialForMenu2D;
extern struct GLI_tdstMaterial_* g_hFixMaterialForAlbum[2];
extern struct GLI_tdstMaterial_* g_hFixMaterialForMenu2D;
extern struct GLI_tdstMaterial_* g_hSelectedFrameMaterialForMenu2D;
extern struct GLD_tdstViewportAttributes_* g_p_stVpt;
extern struct tdst_Album_ g_stAlbum;
extern char* g_szAreYouSureQuestion;
extern char* g_szHelp;
extern float g_AngleGear1;
extern float g_AngleGear2;
extern int g_AreYouSureValue;
extern float g_CurrentSelectedSpriteScale;
extern int g_CurrentSelectedTextSize;
extern int g_IsIncreaseSelectedSpriteScale;
extern int g_IsIncreaseSelectedTextSize;
extern int g_IsUpdateSelectedTextSize;
extern int g_NumStepAnimeStamp;
extern float g_ScaleStamp;
extern char g_SignStepShake;
extern float g_StepShake;
extern float g_XCenterStamp;
extern float g_YButtonText;
extern float g_YCenterStamp;
extern float g_YTitle;
extern unsigned int g_aMaxHappyScoreByLevel[9];
extern char g_aNumLesson[11][4];
extern char g_szHallOfFameKeyString[20];

size_t strlen(const char*);
extern void GLI_vDraw2DSpriteWithPercentAndUVs(struct GLD_tdstViewportAttributes_* p_stVpt, float xXMin, float yYMin, float xXMax, float yYMax, float xUMin, float xUMax, float xVMin, float xVMax, void* hMaterial);
void DisableAlphaTest(struct GLI_tdstMaterial_* p_stMaterial);
void DrawCurrentPage(void);
void DrawTitle(void);
void EnableAlphaTest(struct GLI_tdstMaterial_* p_stMaterial);
int GLI_bLoadSnapShotTexture(char* _pFileName, int* p_hMaterial);
void GLI_vDraw2DRectangleWithColor(float xXMin, float xXMax, float xYMin, float xYMax, struct GLI_tdstMaterial_* hMaterial, unsigned int ulColor);
void GLI_vDraw2DSpriteAndRotateWithPercentAndUVs(struct GLD_tdstViewportAttributes_* p_stVpt, float XMin, float YMin, float XMax, float YMax, float u1, float u2, float v1, float v2, float xAngle, struct GLI_tdstMaterial_* hMaterial);
void SetAreYouSureValue(int Val);
int fn_GetAreYouSureValue(void);
int fn_dwFindNextSnappedPicture(int lSnapID, char* _szFileName);
int fn_dwFindPreviousSnappedPicture(int lSnapID, char* _szFileName);
unsigned int fn_uiOpenStream(char* szFilename);
void fn_vAnimeBeginPage(void);
void fn_vAnimeEndPage(void);
void fn_vChangeAreYouSureValue(void);
void fn_vChangeCurrentSelectedChar(void);
void fn_vDecreaseGrad(void);
void fn_vDisplayInGameMenu2D(struct GLD_tdstViewportAttributes_* p_stVpt);
void fn_vDraw2DSelectedSpriteWithPercentAndUVs(struct GLD_tdstViewportAttributes_* p_stVpt, float xXMin, float xYMin, float xXMax, float xYMax, float xUMin, float xUMax, float xVMin, float xVMax, struct GLI_tdstMaterial_* hMaterial);
void fn_vDrawArcadePage(void);
void fn_vDrawAreYouSurePage(void);
void fn_vDrawCenteredYesNo(float X, float Y, int State);
void fn_vDrawCinematicPage(void);
void fn_vDrawClassicPage(void);
void fn_vDrawGlobalInfo(void);
void fn_vDrawGraduation(float xX, float yY, unsigned char NbGradOn);
void fn_vDrawOnOff(float X, float Y, int State);
void fn_vDrawRecapPage(void);
void fn_vDrawSavePage(void);
void fn_vDrawVideoOptionPage(void);
void fn_vDrawXTraPage(void);
void fn_vIncreaseGrad(void);
void fn_vNextSnapShot(void);
void fn_vPreviousSnapShot(void);
void fn_vReinitSpriteScale(void);

#endif
