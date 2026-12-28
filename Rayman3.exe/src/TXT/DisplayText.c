#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "AI.h"
#include "FIL.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "IPT.h"
#include "SVG.h"
#include "TXT.h"
#include "ago.h"
#include "GLI/object.h"
#include "GLI/Specif/u_draw.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"
#include "GLI/Specif/PC_Device.h"

struct _JFFTXT_ {
    int pString;
    float a3_Pos[3];
    float xTempSize;
    unsigned int ulColor;
    unsigned char ucTransparency;
    unsigned char bFrozenDisplay;
    unsigned char bOther;
    int EffectParameter;
    unsigned char ucForcedColor;
    unsigned char DestinationViewport;
    unsigned char ucDrawThisStringDuringPauseGame;
    unsigned char ucDrawThisStringDuringPauseInventory;
    unsigned char ucDrawThisStringDuringSaveGame;
};

float TXT_g_CurrentHeightRatio = 1.0f;
float TXT_g_CurrentWidthRatio = 1.0f;
float g_fInterLetterRatio = 1.0f;
static int TXT_bFirstAlert = 1;
unsigned char TXT_g_EndCode[2] = { 58, 0 };

struct _JFFTXT_ g_JFFTXT[200];

#define TXT_M_vAfficheSimple(_stVpt, _String, _x, _y, _z)   \
    {                                                        \
        struct _JFFTXT_* _p;                                        \
        struct _JFFTXT_ _DummyString;                               \
        _p = &_DummyString;                                  \
        if (_String) {                                      \
            _p->pString = (int)(_String);                    \
            _p->ucTransparency = 255;                        \
            _p->a3_Pos[0] = (_x);                            \
            _p->a3_Pos[1] = (_y);                            \
            _p->a3_Pos[2] = (_z);                            \
            _p->ulColor = TXT_g_ulDefaultColor;              \
            _p->bOther = 0;                                  \
            g_GLI_bForceAAAColor = 0;                        \
            TXT_g_GettingExtents = 0;                        \
            GLI_vEnd2DSpritesWithUVs();                      \
        }                                                    \
    }

void ComputePixelWidthAndHeightOfString(unsigned char* szText, float* W, float* H);
void TXT_vDrawString(struct GLD_tdstViewportAttributes_* p_stVpt, struct _JFFTXT_* p);
void TXT_vReinitStates(void);

int TXT_g_GettingExtents = 0;
float g_fOOTexWidth = 0.0f;
float g_fOOTexHeight = 0.0f;
int g_hMaterialForText = NULL;
int TXT_g_WeirdThing = 0;
float TXT_Time = 0.0f;
unsigned char g_NbFont = 0;
unsigned char g_ucNbFontBitmap = 0;
struct _tdstBitmapFont g_TabBitmapFont[50];
struct _tdstFont g_ListOfFonts[2];
unsigned char g_ucPreviousChar;
float g_fCurrentSizeFontH;
float g_fLetterHeightMax;
float g_fCurrentSizeFontW;
unsigned char g_ucCurrentNumFont;
unsigned char g_ucCurrentNumTextureFont;
unsigned char g_szTmpStringToDisplay[300];
struct GLD_tdstViewportAttributes_* g_p_stVpt;
struct GEO_tdstColor_ g_stColor;
int g_p_TextData;
unsigned int TXT_g_ulDefaultColor;
float TXT_g_StringExtents[4];

static __inline unsigned int TXT_strlen(const char* s)
{
    unsigned int n = 0;
    while (*s++) n++;
    return n;
}

__inline char* TXT_strchr(char* s, char c)
{
    while (*s && *s != c) s++;
    return *s ? s : NULL;
}

__inline void TXT_memcpy(char* d, char* s, unsigned int n)
{
    while (n--) *d++ = *s++;
}

__inline int TXT_atoi(char* s)
{
    int n = 0;
    while (*s) n = n * 10 + (*s++ - '0');
    return n;
}

void TXT_PauseGameIWantToDrawThisStringNumber(int _iStringNumber)
{
    struct _JFFTXT_* p;
    if (_iStringNumber < 0 || _iStringNumber >= 200)
        return;
    p = &g_JFFTXT[_iStringNumber]; p->ucDrawThisStringDuringPauseGame = 1;
}

void TXT_PauseInvIWantToDrawThisStringNumber(int _iStringNumber)
{
    struct _JFFTXT_* p;
    if (_iStringNumber < 0 || _iStringNumber >= 200)
        return;
    p = &g_JFFTXT[_iStringNumber]; p->ucDrawThisStringDuringPauseInventory = 1;
}

void MJ_JFFTXT_vAddText(int ViewportNumber, int StringNumber, struct MTH3D_tdstVector_* p_stPosition, unsigned char* pszString, unsigned char ucParameter)
{
    struct _JFFTXT_* p;
    if (StringNumber < 200)
    {

        p = &g_JFFTXT[StringNumber];
        p->pString = (int)pszString;
        p->ulColor = TXT_g_ulDefaultColor;
        p->ucTransparency = ucParameter;
        p->bFrozenDisplay = 0;
        p->a3_Pos[0] = p_stPosition->xX;
        p->a3_Pos[1] = p_stPosition->xY;
        p->a3_Pos[2] = p_stPosition->xZ;
        p->bOther = 0;
        if (ViewportNumber == 0)
        {
            p->DestinationViewport = 0xff;
        }
        else
        {
            p->DestinationViewport = ViewportNumber - 1;
        }
    }
}

void MJ_JFFTXT_vAddText3D(int ViewportNumber, int StringNumber, struct MTH3D_tdstVector_* p_stPosition, float xSize, unsigned char* pszString, unsigned char ucParameter)
{
    struct _JFFTXT_* p;
    if (StringNumber < 200)
    {

        p = &g_JFFTXT[StringNumber];
        p->pString = (int)pszString;
        p->ulColor = TXT_g_ulDefaultColor;
        p->ucTransparency = ucParameter;
        p->bFrozenDisplay = 0;
        p->a3_Pos[0] = p_stPosition->xX;
        p->a3_Pos[1] = p_stPosition->xY;
        p->a3_Pos[2] = p_stPosition->xZ;
        p->xTempSize = xSize;
        p->bOther = 0x60;
        if (ViewportNumber == 0)
        {
            p->DestinationViewport = 0xff;
        }
        else
        {
            p->DestinationViewport = ViewportNumber - 1;
        }
    }
}

void JFFTXT_vAddText(int StringNumber, struct MTH3D_tdstVector_* p_stPosition, unsigned char* pszString, unsigned char ucParameter)
{
    struct _JFFTXT_* p;
    if (StringNumber < 200) {
        p = &g_JFFTXT[StringNumber];
        p->pString = (int)pszString;
        p->ulColor = TXT_g_ulDefaultColor;
        p->ucTransparency = ucParameter;
        p->ucDrawThisStringDuringSaveGame = 1;
        p->bFrozenDisplay = 0;
        p->a3_Pos[0] = p_stPosition->xX;
        p->a3_Pos[1] = p_stPosition->xY;
        p->a3_Pos[2] = p_stPosition->xZ;
        p->bOther = 0;
        p->DestinationViewport = 255;
    }
}

void TXT_vSetColor(int StringNumber, unsigned int ulRed, unsigned int ulGreen, unsigned int ulBlue)
{
    struct _JFFTXT_* param0;
    if (StringNumber < 200) {
        param0 = &g_JFFTXT[StringNumber];
        param0->ulColor = (ulRed << 16) | (ulGreen << 8) | ulBlue;
    }
}

void TXT_vSetTransparence(int StringNumber, unsigned int ulTransparence)
{
    struct _JFFTXT_* param0;
    if (StringNumber < 200) {
        param0 = &g_JFFTXT[StringNumber];
        param0->ucTransparency = ulTransparence;
    }
}

void TXT_vDoFadeIn(int StringNumber)
{
    struct _JFFTXT_* param0;
    if (StringNumber < 200) {
        param0 = &g_JFFTXT[StringNumber];
        param0->bOther = 1;
        param0->ucTransparency = 1;
    }
}

void TXT_vDoFadeOut(int StringNumber)
{
    struct _JFFTXT_* param0;
    if (StringNumber < 200) {
        param0 = &g_JFFTXT[StringNumber];
        param0->bOther = 2;
    }
}

void TXT_vSetFrameMode(int StringNumber, unsigned char bOnOff)
{
    struct _JFFTXT_* param0;
    if (StringNumber < 200) {
        param0 = &g_JFFTXT[StringNumber];
        if (bOnOff)
            param0->bOther |= 8;
        else
            param0->bOther &= ~8;
    }
}

void JFFTXT_vExtendText(int StringNumber, int ID, float xParameter)
{
    struct _JFFTXT_* p;
    if (StringNumber < 200) {
        p = &g_JFFTXT[StringNumber];
        switch (ID) {
        case 0:
            p->ucTransparency = (int)xParameter;
            break;
        case 2:
            p->bOther = 1;
            if (!p->ucTransparency) {
                p->ucTransparency = 1;
            }
            break;
        case 3:
            p->bOther = 2;
            break;
        case 4:
            p->a3_Pos[2] = xParameter;
            break;
        case 5:
            if ((int)xParameter == 0) {
                p->bOther &= ~4;
                break;
            }
            else {
                p->bOther |= 4;
                p->EffectParameter = (int)xParameter;
            }
            break;
        case 6:
            if (xParameter == 1.0f) {
                p->bOther |= 8;
            }
            else {
                p->bOther &= ~8;
            }
            break;
        case 7:
            switch ((int)xParameter) {
            case 0:
                p->bOther &= ~0x10;
                p->ucForcedColor = 0;
                break;
            case 1:
                p->bOther |= 0x10;
                p->ucForcedColor = 1;
                break;
            case 2:
                p->bOther |= 0x10;
                p->ucForcedColor = 2;
                break;
            case 3:
                p->bOther |= 0x10;
                p->ucForcedColor = 3;
                break;
            }
            break;
        case 8:
            switch ((int)xParameter) {
            case 0:
                p->bOther &= ~0x80;
                break;
            case 1:
                p->bOther |= 0x80;
            }
            break;
        }
    }
}

void JFFTXT_vModifyCaracter(int StringNumber, int Position, unsigned char newcar)
{
    struct _JFFTXT_* p;
    unsigned char* s;

    if (StringNumber < 200)
    {
        p = &g_JFFTXT[StringNumber];
        if (p->pString != 0)
        {
            s = (unsigned char*)p->pString;
            s += Position;
            *s = newcar;
        }
    }
}

void TXT_vAffiche(struct GLD_tdstViewportAttributes_* p_stVpt, float fFrameLenght)
{
    struct _JFFTXT_* p;
    int i;
    unsigned char ucDrawThisString;
    int trsp;
    struct MTH3D_tdstVector_ x1;
    struct MTH3D_tdstVector_ x2;

    FUN_00470ae0();
    for (i = 0; i < 200; i++)
    {
        p = &g_JFFTXT[i];
        if (p->ucTransparency && p->pString && (p->DestinationViewport == g_ucCurrentViewport))
        {
            if (!fn_bIsEngineInPause() || p->ucDrawThisStringDuringPauseGame)
            {
                if (p->bOther & 1)
                {
                    trsp = p->ucTransparency - (int)(fFrameLenght * -200.0f);
                    if (trsp >= 255)
                    {
                        trsp = 255;
                        p->bOther &= 0xFE;
                    }
                    p->ucTransparency = trsp;
                }
                else if (p->bOther & 2)
                {
                    trsp = p->ucTransparency - (int)(fFrameLenght * 200.0f);
                    if (trsp <= 0)
                    {
                        trsp = 0;
                        p->bOther &= 0xFD;
                    }
                    p->ucTransparency = trsp;
                }

                if (p->bOther & 8)
                {
                    g_GLI_bForceAAAColor = 0;
                    if (p->bOther & 0x40)
                        g_bCanResize2DSpriteWithPercentAccordingToViewportRatio = 0;
                    else
                        g_bCanResize2DSpriteWithPercentAccordingToViewportRatio = 1;
                    x1.xX = p->a3_Pos[0] * (float)p_stVpt->dwWidth * 0.001f;
                    x1.xY = p->a3_Pos[1] * (float)p_stVpt->dwHeight * 0.001f;
                    TXT_g_StringExtents[2] = x1.xX;
                    TXT_g_StringExtents[0] = x1.xX;
                    TXT_g_StringExtents[3] = x1.xY;
                    TXT_g_StringExtents[1] = x1.xY;
                    TXT_vReinitStates();
                    TXT_g_GettingExtents = 1;
                    TXT_vDrawString(p_stVpt, p);
                    TXT_g_GettingExtents = 0;
                    TXT_vReinitStates();

                    x1.xX = MTH_M_xSub(TXT_g_StringExtents[0] * 100.0f / (float)p_stVpt->dwWidth, 1.0f);
                    x1.xY = MTH_M_xSub(TXT_g_StringExtents[1] * 100.0f / (float)p_stVpt->dwHeight, 1.0f);
                    x2.xX = MTH_M_xAdd(TXT_g_StringExtents[2] * 100.0f / (float)p_stVpt->dwWidth, 1.0f);
                    x2.xY = MTH_M_xAdd(TXT_g_StringExtents[3] * 100.0f / (float)p_stVpt->dwHeight, 1.0f);
                    GLI_vDisplayFrame(&x1, &x2, MTH_M_xMul(p->ucTransparency, 0.7f), p_stVpt);
                    g_GLI_bForceAAAColor = 1;
                    g_bCanResize2DSpriteWithPercentAccordingToViewportRatio = 1;
                }
                GLI_vSetGlobalAlpha((float)p->ucTransparency);
                TXT_vDrawString(p_stVpt, p);
            }
        }
    }
    GLI_vEnd2DSpritesWithUVs();
    g_GLI_bForceAAAColor = 0;
}

void TXT_vInit(void)
{
    int i;
    static unsigned char ucInitOnlyOnce = 1;

    for (i = 0; i < 200; i++)
    {
        g_JFFTXT[i].pString = 0;
        g_JFFTXT[i].ucTransparency = 0;
        g_JFFTXT[i].bFrozenDisplay = 0;
        g_JFFTXT[i].bOther = 0;
        g_JFFTXT[i].EffectParameter = 0;
        g_JFFTXT[i].ucDrawThisStringDuringPauseGame = 0;
        g_JFFTXT[i].ucDrawThisStringDuringPauseInventory = 0;
        if (ucInitOnlyOnce)
        {
            g_JFFTXT[i].ucDrawThisStringDuringPauseGame = 0;
            g_JFFTXT[i].ucDrawThisStringDuringPauseInventory = 0;
        }
    }

    TXT_g_ulDefaultColor = 0xffffffff;
    ucInitOnlyOnce = 0;
}

void TXT_ChangeDefaultColor(float xR, float xG, float xB)
{
    TXT_g_ulDefaultColor = (int)(xR * 255.0f) << 16;
    TXT_g_ulDefaultColor |= (int)(xG * 255.0f) << 8;
    TXT_g_ulDefaultColor |= (int)(xB * 255.0f);
}

float TXT_fn_fGetKerning(unsigned char ucFont, unsigned char ucFirst, unsigned char ucSecond, struct _tdstDefCharacter* p_stDefC)
{
    unsigned short i;
    struct _tdstFont* p_stFont = &g_ListOfFonts[ucFont];

    for (i = 0; i < p_stFont->uwNbKerning; i++)
    {
        if (p_stFont->TabOfKerningPairsNotNull[i].wFirst == ucFirst && p_stFont->TabOfKerningPairsNotNull[i].wSecond == ucSecond)
        {
            if (p_stDefC->uwXBlackBox == 0)
                return 0.0f;
            return ((float)p_stDefC->uwW / (float)p_stDefC->uwXBlackBox) * p_stFont->TabOfKerningPairsNotNull[i].wKernAmount;
        }
    }
    return 0.0f;
}

float fn_fDrawAChar(float fX, float fY, unsigned char cChar)
{
    float fUorigin;
    float fVorigin;
    float fU;
    float fV;
    float fHeight;
    float fWidth;
    struct _tdstDefCharacter stDefC;
    float fKerning;
    float dx1;
    float dx2;
    float dy1;
    float dy2;
    float alphaval;

    stDefC = g_ListOfFonts[g_ucCurrentNumFont].TabOfCharacter[cChar];

    if (!stDefC.ucDef)
        return 16.0f;

    if (stDefC.ucRefToFontBitmap != g_ucCurrentNumTextureFont)
    {
        g_ucCurrentNumTextureFont = stDefC.ucRefToFontBitmap;
        g_p_TextData = (int)g_TabBitmapFont[stDefC.ucRefToFontBitmap].p_TextureData;
        TEX_fn_vSetTextureCaps(g_p_TextData, TEX_fn_lGetTextureCaps(g_p_TextData) | 0x200);
        GLI_xSetMaterialAmbientCoef(g_hMaterialForText, &g_stColor);
        GLI_xSetMaterialTexture(g_hMaterialForText, g_p_TextData);
        g_fOOTexWidth = 1.0f / (float)TEX_fn_lGetTextureRealWidth(g_p_TextData);
        g_fOOTexHeight = 1.0f / (float)TEX_fn_lGetTextureRealHeight(g_p_TextData);
    }

    fUorigin = (float)stDefC.uwX;
    fVorigin = (float)stDefC.uwY;
    fU = (float)stDefC.uwW;
    fV = (float)stDefC.uwH;
    fUorigin *= g_fOOTexWidth;
    fVorigin *= g_fOOTexHeight;
    fU *= g_fOOTexWidth;
    fV *= g_fOOTexHeight;
    fWidth = g_fCurrentSizeFontW * (float)stDefC.uwW;
    fHeight = g_fCurrentSizeFontH * (float)stDefC.uwH;
    fWidth = TXT_g_CurrentWidthRatio * (fWidth * (0.0015625f * (float)g_p_stVpt->dwWidth));
    fHeight = TXT_g_CurrentHeightRatio * (fHeight * (0.0020833f * (float)g_p_stVpt->dwHeight));

    if (!g_ucPreviousChar)
        fKerning = 0.0f;
    else
        fKerning = TXT_fn_fGetKerning(g_ucCurrentNumFont, g_ucPreviousChar, cChar, &stDefC);
    fX += g_fCurrentSizeFontW * fKerning;

    fY -= fHeight;
    fY += 0.0020833f * (g_fCurrentSizeFontH * (TXT_g_CurrentHeightRatio * ((float)g_p_stVpt->dwHeight * (float)stDefC.wYBaseLine)));

    if (!TXT_g_GettingExtents)
    {
        if (TXT_g_WeirdThing)
        {
            dx1 = FLOAT_RANGED_RANDOM(-0.7f * fWidth, 0.0f);
            dx2 = FLOAT_RANGED_RANDOM(0.0f, 0.7f * fWidth);
            dy1 = FLOAT_RANGED_RANDOM(-0.7f * fHeight, 0.0f);
            dy2 = FLOAT_RANGED_RANDOM(0.0f, 0.7f * fHeight);

            alphaval = GLI_vGetGlobalAlpha();
            GLI_vSetGlobalAlpha(FLOAT_RANGED_RANDOM(80.0f, 200.0f));
            FUN_0047ea10();

            GLI_vDraw2DSpriteWithUVWithOptimization(g_p_stVpt, fX + dx1, fX + fWidth + dx2, fY + dy1, fY + fHeight + dy2, fUorigin + fU, fUorigin, 1.0f - (fVorigin + fV), 1.0f - fVorigin, g_hMaterialForText);

            GLI_vSetGlobalAlpha(alphaval);
        }
        else
        {
            GLI_vDraw2DSpriteWithUVWithOptimization(g_p_stVpt, fX, fX + fWidth, fY, fY + fHeight, fUorigin + fU, fUorigin, 1.0f - (fVorigin + fV), 1.0f - fVorigin, g_hMaterialForText);
        }
    }
    else
    {
        if (fX < TXT_g_StringExtents[0]) TXT_g_StringExtents[0] = fX;
        if (fY < TXT_g_StringExtents[1]) TXT_g_StringExtents[1] = fY;
        if (fX + fWidth > TXT_g_StringExtents[2]) TXT_g_StringExtents[2] = fX + fWidth;
        if (fY + fHeight > TXT_g_StringExtents[3]) TXT_g_StringExtents[3] = fY + fHeight;
    }

    if (fHeight > g_fLetterHeightMax)
        g_fLetterHeightMax = fHeight;

    g_ucPreviousChar = cChar;
    return g_fInterLetterRatio * (fWidth + g_fCurrentSizeFontW * fKerning);
}

void TXT_fn_fComputePixelLengthOfString(char* _szText, float* W, float* H)
{
    ComputePixelWidthAndHeightOfString((unsigned char*)_szText, W, H);
}

void TXT_vDrawAStringOnLine(float fX, float fY, unsigned char* szText, struct _JFFTXT_* p)
{
    unsigned char* szTmp;
    unsigned char* szTmp2;
    unsigned char szNum[5];
    float fCurX;
    unsigned short L;
    unsigned short i;
    float sintime;
    char Str[100];

    fCurX = fX;

    if (p->bOther & 0x80)
        TXT_g_WeirdThing = 1;

    L = TXT_strlen((char*)szText);
    for (i = 0; i < L; i++)
    {
        switch (szText[i])
        {
        case '\\':
            i++;
            switch (szText[i])
            {
            case 'f':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    if (TXT_bFirstAlert)
                    {
                        char Str[100];
                        TXT_bFirstAlert = 0;
                        sprintf(Str, "Num = %d, String = %s", p - g_JFFTXT, p->pString);
                        Erm_fn_iMessageBox(Str, "Bad Text", 0);
                    }
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_ucCurrentNumFont = TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'z':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    if (TXT_bFirstAlert)
                    {
                        char Str[100];
                        TXT_bFirstAlert = 0;
                        sprintf(Str, "Num = %d, String = %s", p - g_JFFTXT, p->pString);
                        Erm_fn_iMessageBox(Str, "Bad Text", 0);
                    }
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_fCurrentSizeFontW = 0.004901961f * (float)TXT_atoi((char*)szNum);
                g_fCurrentSizeFontH = 0.004901961f * (float)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'w':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    if (TXT_bFirstAlert)
                    {
                        char Str[100];
                        TXT_bFirstAlert = 0;
                        sprintf(Str, "Num = %d, String = %s", p - g_JFFTXT, p->pString);
                        Erm_fn_iMessageBox(Str, "Bad Text", 0);
                    }
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_fCurrentSizeFontW = 0.004901961f * (float)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'h':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    if (TXT_bFirstAlert)
                    {
                        char Str[100];
                        TXT_bFirstAlert = 0;
                        sprintf(Str, "Num = %d, String = %s", p - g_JFFTXT, p->pString);
                        Erm_fn_iMessageBox(Str, "Bad Text", 0);
                    }
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_fCurrentSizeFontH = 0.004901961f * (float)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 's':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    if (TXT_bFirstAlert)
                    {
                        char Str[100];
                        TXT_bFirstAlert = 0;
                        sprintf(Str, "Num = %d, String = %s", p - g_JFFTXT, p->pString);
                        Erm_fn_iMessageBox(Str, "Bad Text", 0);
                    }
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_fInterLetterRatio = (float)atof((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'b':
                sintime = MTH_M_xSin(5.0f * TXT_Time);
                g_stColor.xR = 0.65f + 0.35f * sintime;
                g_stColor.xG = (1.0f + sintime) * 0.2f;
                g_stColor.xB = (1.0f + sintime) * 0.2f;
                GLI_xSetMaterialAmbientCoef(g_hMaterialForText, &g_stColor);
                break;
            case 'c':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, ':');
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_stColor.xR = 0.003921569f * (float)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                szTmp = szTmp2 + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, ':');
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_stColor.xG = 0.003921569f * (float)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                szTmp = szTmp2 + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    if (TXT_bFirstAlert)
                    {
                        char Str[100];
                        TXT_bFirstAlert = 0;
                        sprintf(Str, "Num = %d, String = %s", p - g_JFFTXT, p->pString);
                        Erm_fn_iMessageBox(Str, "Bad Text", 0);
                    }
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_stColor.xB = 0.003921569f * (float)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                if (g_stColor.xR == 0.0f && g_stColor.xG == 0.0f && g_stColor.xB == 0.0f)
                {
                    g_stColor.xR = MTH_M_xMul((float)((p->ulColor >> 16) & 0xFF), 0.003921569f);
                    g_stColor.xG = MTH_M_xMul((float)((p->ulColor >> 8) & 0xFF), 0.003921569f);
                    g_stColor.xB = MTH_M_xMul((float)(p->ulColor & 0xFF), 0.003921569f);
                }
                GLI_xSetMaterialAmbientCoef(g_hMaterialForText, &g_stColor);
                break;
            default:
                fCurX += fn_fDrawAChar(fCurX, fY, szText[i - 1]);
                fCurX += fn_fDrawAChar(fCurX, fY, szText[i]);
                break;
            }
            break;
        default:
            fCurX += fn_fDrawAChar(fCurX, fY, szText[i]);
            break;
        }

        if (TXT_g_GettingExtents)
        {
            if (fCurX < TXT_g_StringExtents[0]) TXT_g_StringExtents[0] = fCurX;
            if (fCurX > TXT_g_StringExtents[2]) TXT_g_StringExtents[2] = fCurX;
        }
    }

    TXT_g_WeirdThing = 0;

}

float TXT_fn_fGetCharPixelWidth(unsigned char cChar, unsigned char ucFont, float fSizeW)
{
    float fCharWidth;
    float fScreenWidth;

    if (!g_ListOfFonts[ucFont].TabOfCharacter[cChar].ucDef)
        return 16.0f;

    fCharWidth = (float)g_ListOfFonts[ucFont].TabOfCharacter[cChar].uwW;
    fScreenWidth = (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwWidth * 0.0015625f;
    return fCharWidth * fScreenWidth * TXT_g_CurrentWidthRatio * fSizeW;
}

float TXT_fn_fGetCharPixelHeight(unsigned char cChar, unsigned char ucFont, float fSizeH)
{
    if (!g_ListOfFonts[ucFont].TabOfCharacter[cChar].ucDef)
        return 66.0f;

    return ((float)g_ListOfFonts[ucFont].TabOfCharacter[cChar].uwH * ((float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwHeight * 0.0020833f) * TXT_g_CurrentHeightRatio
            + 0.0020833f * ((float)g_ListOfFonts[ucFont].TabOfCharacter[cChar].wYBaseLine * (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwHeight * TXT_g_CurrentHeightRatio)) * fSizeH;
}

void ComputePixelWidthAndHeightOfString(unsigned char* szText, float* W, float* H)
{
    float fWidthMax = 0.0f, fPixelSize = 0.0f;
    float fHeightMax = 0.0f, fHeightMax2 = 0.0f;
    float fCurrentSizeFontW = g_fCurrentSizeFontW;
    float fCurrentSizeFontH = g_fCurrentSizeFontH;
    unsigned char ucCurrentNumFont = g_ucCurrentNumFont;
    unsigned char* szTmp;
    unsigned char* szTmp2;
    unsigned char szNum[5];
    unsigned short i;
    unsigned short L;

    L = TXT_strlen((char*)szText);
    for (i = 0; i < L; i++)
    {
        switch (szText[i])
        {
        case '\\':
            i++;
            switch (szText[i])
            {
            case 'l':
                if (fPixelSize > fWidthMax)
                    fWidthMax = fPixelSize;
                fPixelSize = 0.0f;
                fHeightMax = fHeightMax + (fHeightMax2 + 4.0f);
                break;
            case 'f':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                ucCurrentNumFont = TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'z':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                fCurrentSizeFontW = 0.004901961f * (float)TXT_atoi((char*)szNum);
                fCurrentSizeFontH = 0.004901961f * (float)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'w':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                fCurrentSizeFontW = 0.004901961f * (float)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'h':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                fCurrentSizeFontH = 0.004901961f * (float)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 's':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'b':
                break;
            case 'c':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, ':');
                i += (unsigned short)(szTmp2 - szTmp + 1);
                szTmp = szTmp2 + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, ':');
                i += (unsigned short)(szTmp2 - szTmp + 1);
                szTmp = szTmp2 + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                i += (unsigned short)(szTmp2 - szTmp + 1);
                break;
            case 'j':
                i++;
                break;
            default:
                fPixelSize += TXT_fn_fGetCharPixelWidth(szText[i - 1], ucCurrentNumFont, fCurrentSizeFontW);
                fPixelSize += TXT_fn_fGetCharPixelWidth(szText[i], ucCurrentNumFont, fCurrentSizeFontW);
                break;
            }
            break;
        default:
            fPixelSize += TXT_fn_fGetCharPixelWidth(szText[i], ucCurrentNumFont, fCurrentSizeFontW);
            {
                float fCharHeight = TXT_fn_fGetCharPixelHeight(szText[i], ucCurrentNumFont, fCurrentSizeFontH);
                if (fCharHeight > fHeightMax2)
                    fHeightMax2 = fCharHeight;
            }
            break;
        }
    }

    if (fPixelSize > fWidthMax)
        fWidthMax = fPixelSize;
    fHeightMax += fHeightMax2;
    *W = fWidthMax;
    *H = fHeightMax;
}

void TXT_vDrawString(struct GLD_tdstViewportAttributes_* p_stVpt, struct _JFFTXT_* p)
{
    float H;
    float Lp;
    unsigned short L;
    unsigned char* pDest;
    unsigned char* szDisplayString;
    unsigned char g_ucFormatCenter;
    float fRatioVpt;
    float fX;
    float fY;
    unsigned char* szString;

    TXT_Time += 0.016f;

    g_p_stVpt = (int)p_stVpt;
    g_ucCurrentNumFont = 0;
    g_fCurrentSizeFontW = 1.0f;
    g_fCurrentSizeFontH = 1.0f;
    g_fInterLetterRatio = 1.0f;

    TXT_g_CurrentWidthRatio = 1.0f;
    TXT_g_CurrentHeightRatio = 1.0f;
    fRatioVpt = (float)p_stVpt->dwHeight / (float)p_stVpt->dwWidth;
    if (fRatioVpt > 0.75f)
    {
        TXT_g_CurrentHeightRatio = 0.75f / fRatioVpt;
    }
    else if (fRatioVpt < 0.75f)
    {
        TXT_g_CurrentWidthRatio = fRatioVpt / 0.75f;
    }

    g_stColor.xR = MTH_M_xMul((float)((p->ulColor >> 16) & 0xFF), 0.003921569f);
    g_stColor.xG = MTH_M_xMul((float)((p->ulColor >> 8) & 0xFF), 0.003921569f);
    g_stColor.xB = MTH_M_xMul((float)(p->ulColor & 0xFF), 0.003921569f);
    g_stColor.xA = 1.0f;

    GLI_xSetMaterialAmbientCoef(g_hMaterialForText, &g_stColor);
    GLI_vSetGlobalAlpha((float)p->ucTransparency);

    szString = (unsigned char*)p->pString;
    if (szString)
    {
        fY = p->a3_Pos[1] * (float)p_stVpt->dwHeight / 1000.0f;

        if (TXT_g_GettingExtents)
        {
            if (fY < TXT_g_StringExtents[1]) TXT_g_StringExtents[1] = fY;
            if (fY > TXT_g_StringExtents[3]) TXT_g_StringExtents[3] = fY;
        }

        g_ucCurrentNumTextureFont = 50;

        g_ucFormatCenter = 1;

        do
        {
            g_fLetterHeightMax = 0.0f;
            pDest = (unsigned char*)strstr((char*)szString, "\\l");
            if (pDest)
            {
                L = pDest - szString;
                pDest += 2;
            }
            else
            {
                L = TXT_strlen((char*)szString);
            }
            {
                char* szSrc = (char*)szString;
                char* szDst = (char*)g_szTmpStringToDisplay;
                unsigned int n = L;
                while (n--) *szDst++ = *szSrc++;
            }
            szDisplayString = g_szTmpStringToDisplay;
            g_szTmpStringToDisplay[L] = 0;
            szString = pDest;

            fX = p->a3_Pos[0] * (float)p_stVpt->dwWidth / 1000.0f;

            if (g_szTmpStringToDisplay[0] == '\\')
            {
                switch (g_szTmpStringToDisplay[1])
                {
                case 'j':
                    switch (g_szTmpStringToDisplay[2])
                    {
                    case 'c':
                        g_ucFormatCenter = 3;
                        break;
                    case 'l':
                        g_ucFormatCenter = 1;
                        break;
                    case 'r':
                        g_ucFormatCenter = 2;
                        break;
                    }
                    szDisplayString += 3;
                    break;
                }
            }

            switch (g_ucFormatCenter)
            {
            case 3:
                ComputePixelWidthAndHeightOfString(szDisplayString, &Lp, &H);
                fX -= Lp * 0.5f;
                break;
            case 1:
                break;
            case 2:
                ComputePixelWidthAndHeightOfString(szDisplayString, &Lp, &H);
                fX -= Lp;
                break;
            }
            TXT_vDrawAStringOnLine(fX, fY, szDisplayString, p);

            fY += (4.0f + g_fCurrentSizeFontH * (float)g_ListOfFonts[g_ucCurrentNumFont].TabOfCharacter['a'].uwH > 4.0f + g_fLetterHeightMax) ? 4.0f + g_fCurrentSizeFontH * (float)g_ListOfFonts[g_ucCurrentNumFont].TabOfCharacter['a'].uwH : 4.0f + g_fLetterHeightMax;
        } while (pDest);
    }

    TXT_g_CurrentWidthRatio = 1.0f;
    TXT_g_CurrentHeightRatio = 1.0f;
}

void TXT_GetBoundingBox2(struct GLD_tdstViewportAttributes_* p_stVpt, unsigned char* String, int* x1, int* y1f, int* x2, int* y2, int XPosText, int YPosText)
{
    float fRatioVpt;
    float W;
    float H;

    if (String)
    {
        TXT_g_CurrentWidthRatio = 1.0f;
        TXT_g_CurrentHeightRatio = 1.0f;
        g_p_stVpt = (int)p_stVpt;
        fRatioVpt = (float)p_stVpt->dwHeight / (float)p_stVpt->dwWidth;
        if (fRatioVpt > 0.75f)
        {
            TXT_g_CurrentHeightRatio = 0.75f / fRatioVpt;
        }
        else if (fRatioVpt < 0.75f)
        {
            TXT_g_CurrentWidthRatio = fRatioVpt / 0.75f;
        }

        g_ucCurrentNumFont = 0;
        ComputePixelWidthAndHeightOfString(String, &W, &H);
        *x1 = XPosText;
        if (String[0] == '\\')
        {
            switch (String[1])
            {
            case 'j':
                switch (String[2])
                {
                case 'c':
                    *x1 = (int)((float)XPosText - 50.0f * W / (float)p_stVpt->dwWidth);
                    break;
                case 'l':
                    *x1 = XPosText;
                    break;
                case 'r':
                    *x1 = (int)((float)XPosText - 100.0f * W / (float)p_stVpt->dwWidth);
                    break;
                }
                break;
            }
        }

        *y2 = YPosText;
        *y1f = (int)((float)*y2 - 100.0f * H / (float)p_stVpt->dwHeight);
        *x2 = (int)((float)*x1 + 100.0f * W / (float)p_stVpt->dwWidth);
    }
}

void TXT_GetBoundingBox(int Index, int* x1, int* y1f, int* x2, int* y2)
{
    struct GLD_tdstViewportAttributes_* p_stVpt;
    struct _JFFTXT_* p;
    p = &g_JFFTXT[Index];
    if (p->pString) {
        if (p->DestinationViewport != 255)
            p_stVpt = &g_stEngineStructure.a_stViewportAttr[p->DestinationViewport];
        else
            p_stVpt = &g_stEngineStructure.a_stFixViewportAttr[0];
        TXT_GetBoundingBox2(p_stVpt, (unsigned char*)p->pString, x1, y1f, x2, y2, (int)(p->a3_Pos[0] / 10.0f), (int)(p->a3_Pos[1] / 10.0f));
    }
}

void TXT_vReinitStates(void)
{
    g_ucCurrentNumTextureFont = 50;
    g_fCurrentSizeFontW = 1.0f;
    g_fCurrentSizeFontH = 1.0f;
    g_fInterLetterRatio = 1.0f;
    g_ucCurrentNumFont = 0;
}

void TXT_vAfficheSimple(struct GLD_tdstViewportAttributes_* stVpt, char* String, float x, float y, float z)
{
    struct _JFFTXT_* p;
    struct _JFFTXT_ DummyString;
    p = &DummyString;
    if (String) {
        p->pString = (int)String;
        p->ucTransparency = 255;
        p->a3_Pos[0] = x;
        p->a3_Pos[1] = y;
        p->a3_Pos[2] = z;
        p->ulColor = TXT_g_ulDefaultColor;
        p->bOther = 0;
        g_GLI_bForceAAAColor = 0;
        TXT_g_GettingExtents = 0;
        TXT_vDrawString(stVpt, p);
    }
}

void TXT_vAfficheSimpleWithColor(struct GLD_tdstViewportAttributes_* stVpt, char* String, float x, float y, float z, unsigned int ulTextColor)
{
    unsigned int ulOldDefaultColor = TXT_g_ulDefaultColor;

    TXT_g_ulDefaultColor = ulTextColor;
    TXT_vAfficheSimple(stVpt, String, x, y, z);
    TXT_g_ulDefaultColor = ulOldDefaultColor;
}

int FUN_00441d70(char* String, float x, float y, float z, unsigned int ulTextColor)
{
    if (g_hMaterialForText)
    {
        TXT_vAfficheSimpleWithColor(&g_stEngineStructure.a_stViewportAttr[0], String, x, y, z, ulTextColor);
        return TRUE;
    }
    return FALSE;
}

void TXT_vAfficheSimpleWithShadow(struct GLD_tdstViewportAttributes_* stVpt, char* String, float x, float y, float z, unsigned int ulTextColor)
{
    TXT_vAfficheSimpleWithColor(stVpt, String, x + 2.0f, y + 2.0f, z, 0xFF010101);
    TXT_vAfficheSimpleWithColor(stVpt, String, x, y, z, ulTextColor);
}

void fn_vInitFont(void)
{
    g_NbFont = 0;
    g_ucNbFontBitmap = 0;
    TXT_ChangeDefaultColor(1.0f, 1.0f, 1.0f);
    TXT_vInit();
}
