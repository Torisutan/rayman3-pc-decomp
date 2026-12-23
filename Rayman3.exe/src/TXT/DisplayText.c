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
#include "GLI/Specif/u_draw.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"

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

static int TXT_bFirstAlert;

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
            TXT_vDrawString((_stVpt), _p);                   \
            GLI_vEnd2DSpritesWithUVs();                      \
        }                                                    \
    }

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

__inline float TXT_fn_fGetCharPixelWidth(unsigned char ucFont, unsigned char cChar, float fSizeW)
{
    struct _tdstDefCharacter* p_stDefC = &g_ListOfFonts[ucFont].TabOfCharacter[cChar];

    if (!p_stDefC->ucDef)
        return 16.0f;
    return fSizeW * (TXT_g_CurrentWidthRatio * ((float)p_stDefC->uwW * (0.0015625f * (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwWidth)));
}

__inline float TXT_fn_fGetCharPixelHeight(unsigned char ucFont, unsigned char cChar, float fSizeH)
{
    if (!g_ListOfFonts[ucFont].TabOfCharacter[cChar].ucDef)
        return 66.0f;
    return fSizeH * (TXT_g_CurrentHeightRatio * ((float)g_ListOfFonts[ucFont].TabOfCharacter[cChar].uwH * (0.0020833f * (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwHeight))
                   + TXT_g_CurrentHeightRatio * (0.0020833f * ((float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwHeight * (float)g_ListOfFonts[ucFont].TabOfCharacter[cChar].wYBaseLine)));
}

#define RAND_MAX 0x7fffffff

__inline float TXT_fn_fGetKerning(unsigned char ucFirst, unsigned char ucSecond, struct _tdstDefCharacter* p_stDefC)
{
    unsigned short i;
    struct _tdstFont* p_stFont = &g_ListOfFonts[g_ucCurrentNumFont];

    for (i = 0; i < p_stFont->uwNbKerning; i++)
    {
        if (p_stFont->TabOfKerningPairsNotNull[i].wFirst == ucFirst && p_stFont->TabOfKerningPairsNotNull[i].wSecond == ucSecond)
        {
            if (p_stDefC->uwXBlackBox == 0)
                return 0.0f;
            return (float)p_stDefC->uwW / (float)p_stDefC->uwXBlackBox * (float)p_stFont->TabOfKerningPairsNotNull[i].wKernAmount;
        }
    }
    return 0.0f;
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

void TXT_fn_fComputePixelLengthOfString(char* _szText, float* W, float* H)
{
    ComputePixelWidthAndHeightOfString((unsigned char*)_szText, W, H);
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

void fn_vInitFont(void)
{
    g_NbFont = 0;
    g_ucNbFontBitmap = 0;
    TXT_ChangeDefaultColor(1.0f, 1.0f, 1.0f);
    TXT_vInit();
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
