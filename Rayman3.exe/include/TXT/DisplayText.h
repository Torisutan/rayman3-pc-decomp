#ifndef __TXT_DISPLAYTEXT_H__
#define __TXT_DISPLAYTEXT_H__

#include "AI/AIGame/Procedur.h"

struct GEO_tdstColor_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct MTH3D_tdstVector_;

struct _tdstBitmapFont {
    struct GLI_tdstTexture_* p_TextureData;
};

struct _tdstDefCharacter {
    unsigned short uwX;
    unsigned short uwY;
    unsigned short uwH;
    unsigned short uwW;
    unsigned short uwXBlackBox;
    short wYBaseLine;
    unsigned char ucRefToFontBitmap;
    unsigned char ucDef;
};

struct tdstKerningPair {
    short wFirst;
    short wSecond;
    short wKernAmount;
};

struct _tdstFont {
    struct _tdstDefCharacter TabOfCharacter[256];
    struct tdstKerningPair TabOfKerningPairsNotNull[200];
    unsigned short uwNbKerning;
};

extern char g_bCanResize2DSpriteWithPercentAccordingToViewportRatio;
extern int g_hMaterialForText;
extern unsigned char g_NbFont;
extern struct _tdstBitmapFont g_TabBitmapFont[50];
extern unsigned char g_ucNbFontBitmap;
extern unsigned int TXT_g_ulDefaultColor;
extern float TXT_Time;
extern float TXT_g_CurrentHeightRatio;
extern float TXT_g_CurrentWidthRatio;
extern unsigned char TXT_g_EndCode[2];
extern int TXT_g_GettingExtents;
extern float TXT_g_StringExtents[4];
extern int TXT_g_WeirdThing;
extern char g_GLI_bForceAAAColor;
extern struct _tdstFont g_ListOfFonts[2];
extern float g_fCurrentSizeFontH;
extern float g_fCurrentSizeFontW;
extern float g_fInterLetterRatio;
extern float g_fLetterHeightMax;
extern float g_fOOTexHeight;
extern float g_fOOTexWidth;
extern int g_p_TextData;
extern struct GEO_tdstColor_ g_stColor;
extern unsigned char g_szTmpStringToDisplay[300];
extern unsigned char g_ucCurrentNumFont;
extern unsigned char g_ucCurrentNumTextureFont;
extern unsigned char g_ucPreviousChar;

void GLI_xSetMaterialAmbientCoef(struct GLI_tdstMaterial_* hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_vEnd2DSpritesWithUVs(void);
void ComputePixelWidthAndHeightOfString(unsigned char* szText, float* W, float* H);
void GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_* p_stVpt, float xXMin, float xXMax, float xYMin, float xYMax, float xUMin, float xUMax, float xVMin, float xVMax, int hMaterial);
void GLI_xSetMaterialTextureForTXT(int hMaterial, int p_stTexture);
void JFFTXT_vAddText(int StringNumber, struct MTH3D_tdstVector_* p_stPosition, unsigned char* pszString, unsigned char ucParameter);
void JFFTXT_vExtendText(int StringNumber, int ID, float xParameter);
void JFFTXT_vModifyCaracter(int StringNumber, int Position, unsigned char newcar);
void MJ_JFFTXT_vAddText(int ViewportNumber, int StringNumber, struct MTH3D_tdstVector_* p_stPosition, unsigned char* pszString, unsigned char ucParameter);
void MJ_JFFTXT_vAddText3D(int ViewportNumber, int StringNumber, struct MTH3D_tdstVector_* p_stPosition, float xSize, unsigned char* pszString, unsigned char ucParameter);
int TEX_fn_lGetTextureCaps(int p_stTexture);
int TEX_fn_lGetTextureRealHeight(int p_stTexture);
int TEX_fn_lGetTextureRealWidth(int p_stTexture);
void TEX_fn_vSetTextureCaps(int p_stTexture, int _lTextureCaps);
void TXT_ChangeDefaultColor(float xR, float xG, float xB);
void TXT_GetBoundingBox(int Index, int* x1, int* y1f, int* x2, int* y2);
void TXT_GetBoundingBox2(struct GLD_tdstViewportAttributes_* p_stVpt, unsigned char* String, int* x1, int* y1f, int* x2, int* y2, int XPosText, int YPosText);
void TXT_PauseInvIWantToDrawThisStringNumber(int _iStringNumber);
void TXT_fn_fComputePixelLengthOfString(char* _szText, float* W, float* H);
void TXT_vAffiche(struct GLD_tdstViewportAttributes_* p_stVpt, float fFrameLenght);
void TXT_vAfficheSimple(struct GLD_tdstViewportAttributes_* stVpt, char* String, float x, float y, float z);
void TXT_vAfficheSimpleWithColor(struct GLD_tdstViewportAttributes_* stVpt, char* String, float x, float y, float z, unsigned int ulTextColor);
void TXT_vAfficheSimpleWithShadow(struct GLD_tdstViewportAttributes_* stVpt, char* String, float x, float y, float z, unsigned int ulTextColor);
void TXT_vAfficheSpecial(char* String, float* a3_Pos);
void TXT_vAfficheSpecialWithTransparency(char* String, float* a3_Pos, float f0_255Transparency);
void TXT_vDoFadeIn(int StringNumber);
void TXT_vDoFadeOut(int StringNumber);
void TXT_vDrawAStringOnLine(float fX, float fY, unsigned char* szText, struct _JFFTXT_* p);
void TXT_vDrawString(struct GLD_tdstViewportAttributes_* p_stVpt, struct _JFFTXT_* p);
void TXT_vInit(void);
void TXT_vRedrawStringByNumber(int Num);
void TXT_vReinitStates(void);
void TXT_vSetColor(int StringNumber, unsigned int ulRed, unsigned int ulGreen, unsigned int ulBlue);
void TXT_vSetFrameMode(int StringNumber, unsigned char bOnOff);
void TXT_vSetTransparence(int StringNumber, unsigned int ulTransparence);
float atoff(const char* _szString);
float fn_fDrawAChar(float fX, float fY, unsigned char cChar);
void fn_vInitFont(void);

#endif
