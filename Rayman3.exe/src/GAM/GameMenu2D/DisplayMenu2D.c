#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "GAM.h"
#include "GLD.h"
#include "GLI.h"
#include "IPT.h"
#include "SVG.h"
#include "TXT.h"
#include "ago.h"
#include "GLI/Specif/mater_st.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"

extern ACP_tdxHandleOfMaterial DAT_005e696c;
extern ACP_tdxHandleOfMaterial DAT_005e6970;
extern int DAT_007a77e0;
extern int DAT_007a77e4;
extern int DAT_007a77e8;
extern char DAT_007a77ec[260];
extern int DAT_007a78f0;
int FUN_00464db0(char *szName, int iIndex);
void FUN_004717b0(char *szName, ACP_tdxHandleOfMaterial *p_hMaterial);
int FUN_00464e40(char *szName, int iIndex);
void FUN_00471770(ACP_tdxHandleOfMaterial hMaterial);

struct {
    unsigned int Reserved_Key;
    unsigned int Reserved_Key2;
    char Name[8];
    char DateTime[26];
    unsigned int ulScore;
    unsigned int ulNbCage;
} g_aFileEntryArray;

typedef struct GAM_tdstMenuControl_ {
    char szTitle[50];
    char szKeyAction[50];
    char szPadAction[50];
    char szUnknown96[50];
    int  lType;
} GAM_tdstMenuControl;

GAM_tdstMenuControl             DAT_007a7920[13];
int                             DAT_007a7914;
struct IPT_tdstEntryElement_*   DAT_005e6a24;
struct IPT_tdstEntryElement_*   DAT_005e6a28;
unsigned int                    DAT_005e6a2c;
unsigned int                    DAT_005e6a30;
char*                           DAT_005bf1f8 = "???";
char*                           DAT_005bf1fc = "...";
char                            DAT_005bf200[] = "\\f1:u";
char                            DAT_005bf208[] = "\\f1:d";
char                            DAT_005bf210[] = "\\f1:r";
char                            DAT_005bf218[] = "\\f1:l";

short FUN_00505770(struct IPT_tdstEntryElement_* _hElement);
void FUN_005057a0(struct IPT_tdstEntryElement_* _hElement, short _swValue);

void fn_vDrawSelectedText(float X, float Y, char* szText);

void fn_vDrawSelectedText(float X, float Y, char* szText);

void fn_vDrawTitleFrame(float xX1, float xY1, float xX2, float xY2);

static __inline void fn_vDrawUnselectedText(char* szText, float X, float Y)
{
    TXT_vAfficheSimpleWithShadow((struct GLD_tdstViewportAttributes_*)g_p_stVpt, szText, X, Y, 0.0f, 0xFFF5E9CF);
}

static __inline void fn_vDrawSelectedText(float X, float Y, char* szText)
{
    float fWidth;
    float fHeight;
    char szMsg[100];

    TXT_fn_fComputePixelLengthOfString(szText, &fWidth, &fHeight);
    fWidth = 100.0f * (fWidth / (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwWidth);
    fHeight = 100.0f * (fHeight / (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwHeight);

    if (strstr(szText, "\\l") != NULL)
    {
        float fYMin = 0.1f * Y - 7.0f;
        float fXMax = 1.0f + (0.1f * X + fWidth);
        GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt,
            0.1f * X - fWidth - 2.0f, fYMin, fXMax, 0.1f * Y + fHeight,
            0.3f, 0.64f, 0.42f, 0.56f,
            (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    }
    else
    {
        float fYMin = 0.1f * Y - 7.0f;
        float fXMax = 1.0f + (0.1f * X + fWidth);
        GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt,
            0.1f * X - fWidth - 2.0f, fYMin, fXMax, 0.1f * Y + fHeight,
            0.3f, 0.64f, 0.42f, 0.56f,
            (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    }

    sprintf(szMsg, "\\jc\\z%d:%s", g_CurrentSelectedTextSize, szText);
    TXT_vAfficheSimpleWithShadow((struct GLD_tdstViewportAttributes_*)g_p_stVpt, szMsg, X, Y, 0.0f, 0xFFFFDA00);
}

static __inline void fn_vDrawAreYouSureFrame(float fHalfWidth, float fRight, float fBottom)
{
    GLI_vEnd2DSpritesWithUVs();
    GLI_vSetGlobalAlpha(187.0f);
    GLI_vDraw2DRectangleWithColor((40.0f - fHalfWidth) * (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwWidth / 100.0f,
        fRight * (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwWidth / 100.0f,
        30.0f * (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwHeight / 100.0f,
        fBottom * (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwHeight / 100.0f, (struct GLI_tdstMaterial_*)g_hSelectedFrameMaterialForMenu2D, 0xBB000000);
    GLI_vEnd2DSpritesWithUVs();
    GLI_vSetGlobalAlpha(255.0f);
}

static __inline void fn_vDrawScrollArrows(void)
{
    if (aMenu2DPages[g_CurrentMenu2DPage].NbEntry >= aMenu2DPages[g_CurrentMenu2DPage].NbSelection)
    {
        if (aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry != 0)
            GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 37.0f, 26.0f, 42.0f, 30.0f, 0.31f, 0.41f, 0.12f, 0.19f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
        if (aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection < aMenu2DPages[g_CurrentMenu2DPage].NbEntry)
            GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 37.0f, 79.0f, 42.0f, 83.0f, 0.3f, 0.41f, 0.007f, 0.086f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    }
}

static __inline void fn_vDrawCineNameText(char* szText)
{
    TXT_vAfficheSimpleWithShadow((struct GLD_tdstViewportAttributes_*)g_p_stVpt, szText, 120.0f, 825.0f, 0.0f, 0xFFF5E9CF);
}

static __inline void fn_vDrawInfoText(char* szText, float X, float Y)
{
    TXT_vAfficheSimpleWithShadow((struct GLD_tdstViewportAttributes_*)g_p_stVpt, szText, X, Y, 0.0f, 0xFF7A7777);
}

static __inline void fn_vDrawHelpText(char* szText, float Y)
{
    TXT_vAfficheSimpleWithShadow((struct GLD_tdstViewportAttributes_*)g_p_stVpt, szText, 800.0f, Y, 0.0f, 0xFFED9E4F);
}

static __inline void fn_vDrawHelpLines(void)
{
    if (g_CurrentIndSubMenu > -1)
    {
        fn_vDrawHelpText(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[35].hText), 658.0f);
    }
    else if (g_CurrentMenu2DPage != g_StartMenuPage && g_2DMenuID != 1 && !g_ExitForbidden)
    {
        fn_vDrawHelpText(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[34].hText), 634.0f);
    }
    if (!g_NoValidate)
    {
        {
            float Y = 737.0f;
            TXT_vAfficheSimpleWithShadow((struct GLD_tdstViewportAttributes_*)g_p_stVpt, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[36].hText), 800.0f, Y, 0.0f, 0xFFED9E4F);
        }
    }
    if (g_2DMenuID != 1)
    {
        if (!g_NoBonusShortcut)
        {
            fn_vDrawHelpText(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[43].hText), 818.0f);
        }
        if (!g_NoGameShortcut)
        {
            {
                float Y = 899.0f;
                TXT_vAfficheSimpleWithShadow((struct GLD_tdstViewportAttributes_*)g_p_stVpt, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[55].hText), 800.0f, Y, 0.0f, 0xFFED9E4F);
            }
        }
    }
}

static __inline void fn_vDrawFramePart(struct GLD_tdstViewportAttributes_* p_stVpt, float xXMin, float xYMin, float xXMax, float xYMax, float xUMax, float xUMin, float xVMin, float xVMax, struct GLI_tdstMaterial_* hMaterial)
{
    GLI_vDraw2DSpriteWithPercentAndUVs(p_stVpt, xXMin, xYMin, xXMax, xYMax, xUMin, xUMax, xVMin, xVMax, hMaterial);
}

static __inline void fn_vDrawTitleFrame(float xX1, float xY1, float xX2, float xY2)
{
    fn_vDrawFramePart((struct GLD_tdstViewportAttributes_*)g_p_stVpt, xX1, xY1, xX1 + 3.0f, xY1 + 3.0f, 0.625f, 0.54f, 0.02f, 0.11f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    fn_vDrawFramePart((struct GLD_tdstViewportAttributes_*)g_p_stVpt, xX1 + 3.0f, xY1, xX2 - 3.0f, xY1 + 3.0f, 0.88f, 0.625f, 0.02f, 0.11f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    fn_vDrawFramePart((struct GLD_tdstViewportAttributes_*)g_p_stVpt, xX2 - 3.0f, xY1, xX2, xY1 + 3.0f, 0.968f, 0.88f, 0.02f, 0.11f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    fn_vDrawFramePart((struct GLD_tdstViewportAttributes_*)g_p_stVpt, xX1, xY1 + 3.0f, xX1 + 3.0f, xY2 - 3.0f, 0.625f, 0.54f, 0.11f, 0.28f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    fn_vDrawFramePart((struct GLD_tdstViewportAttributes_*)g_p_stVpt, xX1, xY2 - 3.0f, xX1 + 3.0f, xY2, 0.625f, 0.54f, 0.28f, 0.367f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    fn_vDrawFramePart((struct GLD_tdstViewportAttributes_*)g_p_stVpt, xX1 + 3.0f, xY2 - 3.0f, xX2 - 3.0f, xY2, 0.88f, 0.63f, 0.28f, 0.367f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    fn_vDrawFramePart((struct GLD_tdstViewportAttributes_*)g_p_stVpt, xX2 - 3.0f, xY2 - 3.0f, xX2, xY2, 0.968f, 0.88f, 0.28f, 0.367f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    fn_vDrawFramePart((struct GLD_tdstViewportAttributes_*)g_p_stVpt, xX2 - 3.0f, xY1 + 3.0f, xX2, xY2 - 3.0f, 0.968f, 0.88f, 0.11f, 0.28f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    fn_vDrawFramePart((struct GLD_tdstViewportAttributes_*)g_p_stVpt, xX1 + 3.0f, xY1 + 3.0f, xX2 - 3.0f, xY2 - 3.0f, 0.88f, 0.625f, 0.11f, 0.28f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
}

static __inline void fn_vUpdateSelectedTextSize(void)
{
    if (g_IsUpdateSelectedTextSize && g_CurrentActionMenu2D != eActionAreYouSure && g_CurrentActionMenu2D != eActionHelp)
    {
        if (g_IsIncreaseSelectedTextSize)
        {
            g_CurrentSelectedTextSize += 5;
            if (g_CurrentSelectedTextSize > 290)
                g_IsIncreaseSelectedTextSize = 0;
        }
        else
        {
            g_CurrentSelectedTextSize -= 5;
            if (g_CurrentSelectedTextSize < 210)
                g_IsIncreaseSelectedTextSize = 1;
        }
    }
}

static __inline void fn_vDrawBackground(void)
{
    GLI_Material_fn_lSetTextureOp((struct GLI_tdstMaterial_*)g_hBGMaterialForMenu2D, 0, 2);
    DisableAlphaTest((struct GLI_tdstMaterial_*)g_hBGMaterialForMenu2D);
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 0.0f, 0.0f, 100.0f, 100.0f, 0.0f, 1.0f, 0.0f, 1.0f, (struct GLI_tdstMaterial_*)g_hBGMaterialForMenu2D);
    GLI_vEnd2DSpritesWithUVs();
}

static __inline void fn_vDrawForeground(void)
{
    GLI_Material_fn_lSetTextureOp((struct GLI_tdstMaterial_*)g_hBGMaterialForMenu2D, 0, 3);
    EnableAlphaTest((struct GLI_tdstMaterial_*)g_hBGMaterialForMenu2D);
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 0.0f, 0.0f, 100.0f, 100.0f, 0.0f, 1.0f, 0.0f, 1.0f, (struct GLI_tdstMaterial_*)g_hBGMaterialForMenu2D);
    GLI_vEnd2DSpritesWithUVs();
}

static __inline void fn_vAnimeStamp(void)
{
    if (g_NumStepAnimeStamp < 5.0f)
    {
        g_NumStepAnimeStamp++;
        g_XCenterStamp += 0.6f;
        g_YCenterStamp += 4.6f;
        g_ScaleStamp -= 1.0f;
    }
    else
    {
        g_CurrentActionMenu2D = eActionShakeCamera;
        g_StepShake = 5.0f;
        fn_vPlaySoundInGameMenu2D(0);
    }
}

static __inline void fn_vShakeCamera(void)
{
    ((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->iOffsetPosX = (int)(g_SignStepShake * g_StepShake);
    ((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->iOffsetPosY = (int)(g_SignStepShake * g_StepShake);
    if (g_StepShake < 0.5f)
    {
        ((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->iOffsetPosX = 0;
        ((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->iOffsetPosY = 0;
        g_CurrentActionMenu2D = eActionNothing;
    }
    g_StepShake -= g_StepShake / 2.0f;
    g_SignStepShake -= 2 * g_SignStepShake;
}

static __inline void fn_vDrawBlackScreen(void)
{
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDraw2DRectangleWithColor(0.0f, (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwWidth, 0.0f, (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwHeight, NULL, 0xFF000000);
}

static __inline void fn_vDrawHelpPage(void)
{
    char szMsg[50];
    float fL;
    float fH;
    float fY_Ok;

    TXT_fn_fComputePixelLengthOfString((char*)g_szHelp, &fL, &fH);
    fL = 100.0f * (fL / (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwWidth);
    fH = 100.0f * (fH / (float)((struct GLD_tdstViewportAttributes_*)g_p_stVpt)->dwHeight);
    fL = 5.0f + fL / 2.0f;

    fn_vDrawAreYouSureFrame(fL, 40.0f + fL, 50.0f + fH);

    fY_Ok = 10.0f * (50.0f + fH - 5.0f);
    TXT_vAfficheSimpleWithShadow((struct GLD_tdstViewportAttributes_*)g_p_stVpt, (char*)g_szHelp, 400.0f, 400.0f, 0.0f, 0xFFF5E9CF);

    sprintf(szMsg, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[58].hText));
    fn_vDrawSelectedText(400.0f, fY_Ok, szMsg);
}

static __inline void fn_vDrawStamp(void)
{
    if (g_hFixMaterialForMenu2D)
    {
        if (fn_ulR3GetEnvScore(g_CurrentMenu2DPage + 1) > g_aMaxHappyScoreByLevel[g_CurrentMenu2DPage])
            GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, g_XCenterStamp - 6.0f * g_ScaleStamp, g_YCenterStamp - 6.0f * g_ScaleStamp, g_XCenterStamp + 6.0f * g_ScaleStamp, g_YCenterStamp + 6.0f * g_ScaleStamp, 0.0f, 0.28f, 0.28f, 0.56f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
        else
            GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, g_XCenterStamp - 6.0f * g_ScaleStamp, g_YCenterStamp - 6.0f * g_ScaleStamp, g_XCenterStamp + 6.0f * g_ScaleStamp, g_YCenterStamp + 6.0f * g_ScaleStamp, 0.0f, 0.28f, 0.0f, 0.28f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    }
}

static __inline void fn_vDrawArrows(void)
{
    if (g_NotLeft)
        GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 7.05f, 45.9f, 12.91f, 53.32f, 0.67f, 0.82f, 0.43f, 0.56f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    if (g_NotRight)
        GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 65.62f, 51.17f, 71.48f, 58.0f, 0.83f, 1.0f, 0.42f, 0.55f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
}

static __inline void fn_vDrawButtons(void)
{
    if (g_CurrentMenu2DPage == g_StartMenuPage || (g_ExitForbidden && g_CurrentIndSubMenu == -1))
        GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 73.82f, 61.32f, 77.14f, 66.79f, 0.85f, 0.98f, 0.57f, 0.7f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    if (g_NoBonusShortcut)
        GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 72.85f, 77.14f, 76.36f, 82.81f, 0.85f, 0.98f, 0.57f, 0.7f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    if (g_NoGameShortcut)
        GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 73.43f, 85.15f, 77.14f, 91.01f, 0.85f, 0.98f, 0.57f, 0.7f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    if (g_NoValidate)
        GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 73.04f, 69.14f, 76.56f, 74.8f, 0.85f, 0.98f, 0.57f, 0.7f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
}

static __inline void fn_vDrawGears(void)
{
    if (g_hFixMaterialForMenu2D)
    {
        GLI_vDraw2DSpriteAndRotateWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 48.5f, 84.0f, 63.0f, 103.5f, 0.5f, 0.83f, 0.63f, 0.98f, g_AngleGear1, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
        GLI_vDraw2DSpriteAndRotateWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 37.9f, 84.6f, 49.4f, 98.4f, 0.22f, 0.49f, 0.75f, 0.99f, g_AngleGear2, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
        GLI_vDraw2DSpriteAndRotateWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 24.41f, 94.33f, 35.91f, 108.13f, 0.22f, 0.49f, 0.75f, 0.99f, g_AngleGear2, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    }
}

static __inline void fn_vDrawQuitPage(void)
{
    if (g_hFixMaterialForMenu2D)
        GLI_vDraw2DSpriteWithPercentAndUVs((struct GLD_tdstViewportAttributes_*)g_p_stVpt, 8.0f, 20.0f, 60.0f, 60.0f, 0.0f, 1.0f, 0.05f, 0.625f, (struct GLI_tdstMaterial_*)g_hFixMaterialForMenu2D);
    fn_vDrawUnselectedText("\\jcDo you really want", 400.0f, 380.0f);
    fn_vDrawUnselectedText("\\jcto quit", 400.0f, 460.0f);
    if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eSaveFileTypePage)
        fn_vDrawUnselectedText("\\jcand load a new game ?", 400.0f, 540.0f);
    else if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eLevelTypePage)
        fn_vDrawUnselectedText("\\jcand revisit ?", 400.0f, 540.0f);
}

void fn_vReinitSpriteScale(void)
{
    g_CurrentSelectedSpriteScale = 1.0f;
}

void fn_vDraw2DSelectedSpriteWithPercentAndUVs(struct GLD_tdstViewportAttributes_* p_stVpt, float xXMin, float xYMin, float xXMax, float xYMax, float xUMin, float xUMax, float xVMin, float xVMax, struct GLI_tdstMaterial_* hMaterial)
{
    float H;
    float W1;
    float H1;
    float W;

    W = xXMax - xXMin;
    H = xYMax - xYMin;
    W1 = W * g_CurrentSelectedSpriteScale;
    H1 = H * g_CurrentSelectedSpriteScale;
    xXMin = xXMin + (W - W1) / 2.0f;
    xYMin = xYMin + (H - H1) / 2.0f;
    GLI_vDraw2DSpriteWithPercentAndUVs(p_stVpt, xXMin, xYMin, xXMin + W1, xYMin + H1, xUMin, xUMax, xVMin, xVMax, hMaterial);

    if (g_IsIncreaseSelectedSpriteScale)
    {
        g_CurrentSelectedSpriteScale += 0.02f;
        if (g_CurrentSelectedSpriteScale >= 1.0f)
            g_IsIncreaseSelectedSpriteScale = 0;
    }
    else
    {
        g_CurrentSelectedSpriteScale -= 0.02f;
        if (g_CurrentSelectedSpriteScale <= 0.7f)
            g_IsIncreaseSelectedSpriteScale = 1;
    }
}

void SetAreYouSureValue(int Val)
{
    g_AreYouSureValue = Val;
}

int fn_GetAreYouSureValue(void)
{
    return g_AreYouSureValue;
}

void fn_vChangeAreYouSureValue(void)
{
    g_AreYouSureValue = 1 - g_AreYouSureValue;
}

short FUN_00466c10(int lControl)
{
    if (DAT_007a7920[lControl].lType != 2)
        return FUN_00505770(IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szKeyAction));
    return 0;
}

void FUN_00466c50(int lControl, short wValue)
{
    if (DAT_007a7920[lControl].lType != 2)
        FUN_005057a0(IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szKeyAction), wValue);
}

short FUN_00466c90(int lControl)
{
    if (DAT_007a7920[lControl].lType != 1)
        return FUN_00505770(IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szPadAction));
    return 0;
}

void FUN_00466cd0(int lControl, short wValue)
{
    if (DAT_007a7920[lControl].lType != 1)
        FUN_005057a0(IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szPadAction), wValue);
}

void FUN_00466d10(void)
{
    int i;

    for (i = 0; i < 13; i++)
    {
        if (DAT_007a7920[i].lType != 2)
            IPT_fn_vResetIPTValueToDefault(IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[i].szKeyAction));
        if (DAT_007a7920[i].lType != 1)
            IPT_fn_vResetIPTValueToDefault(IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[i].szPadAction));
    }
}

void FUN_00466d60(void)
{
    int lControl;

    DAT_007a7914 = 1 - DAT_007a7914;
    if (DAT_007a7914)
    {
        lControl = aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + g_CurrentSelection;
        if (DAT_007a7920[lControl].lType == 1)
        {
            DAT_005e6a24 = IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szKeyAction);
            DAT_005e6a28 = NULL;
        }
        else if (DAT_007a7920[lControl].lType == 2)
        {
            DAT_005e6a24 = NULL;
            DAT_005e6a28 = IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szPadAction);
        }
        else if (DAT_007a7920[lControl].lType == 3)
        {
            DAT_005e6a24 = IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szKeyAction);
            DAT_005e6a28 = IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szPadAction);
        }
    }
    else
    {
        DAT_005e6a24 = NULL;
        DAT_005e6a28 = NULL;
        IPT_fn_vReadInput(++g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        IPT_fn_vReadInput(++g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    }
}

char* FUN_00466e60(struct IPT_tdstEntryElement_* hEntryElement)
{
    char* p_szName = IPT_fn_szGetStringOf(hEntryElement);

    if (p_szName == NULL)
        return DAT_005bf1f8;
    if (stricmp(p_szName, "Up") == 0)
        return DAT_005bf200;
    if (stricmp(p_szName, "Down") == 0)
        return DAT_005bf208;
    if (stricmp(p_szName, "Left") == 0)
        return DAT_005bf218;
    if (stricmp(p_szName, "Right") == 0)
        return DAT_005bf210;
    return p_szName;
}

void FUN_00466ef0(char* p_szText, int lControl)
{
    switch (DAT_007a7920[lControl].lType)
    {
    case 1:
        sprintf(p_szText, "\\jc%s : %s", DAT_007a7920[lControl].szTitle, FUN_00466e60(IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szKeyAction)));
        break;
    case 2:
        sprintf(p_szText, "\\jc%s : %s", DAT_007a7920[lControl].szTitle, FUN_00466e60(IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szPadAction)));
        break;
    case 3:
        sprintf(p_szText, "\\jc%s : %s / %s", DAT_007a7920[lControl].szTitle, FUN_00466e60(IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szKeyAction)), FUN_00466e60(IPT_fn_hGetEntryActionHandleForOptions(DAT_007a7920[lControl].szPadAction)));
        break;
    }
}

void FUN_00466f90(char* p_szText, int lControl)
{
    char szDots[12];

    strncpy(szDots, DAT_005bf1fc, DAT_005e6a2c);
    szDots[DAT_005e6a2c] = 0;
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - DAT_005e6a30 > 500)
    {
        if (DAT_005e6a2c == strlen(DAT_005bf1fc))
            DAT_005e6a2c = 0;
        else
            DAT_005e6a2c++;
        DAT_005e6a30 = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    }
    sprintf(p_szText, "\\jc%s : %s", DAT_007a7920[lControl].szTitle, szDots);
}

void fn_vIncreaseGrad(void)
{
    if (g_aNbGradOn[g_CurrentSelection] < 10) {
        g_aNbGradOn[g_CurrentSelection]++;
    }
    if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eAudioOptionTypePage) {
        fn_vUpdateVolumeLineGameMenu2D(g_CurrentSelection, g_aNbGradOn[g_CurrentSelection], 10);
    }
}

void fn_vDecreaseGrad(void)
{
    if (g_aNbGradOn[g_CurrentSelection] > 0) {
        g_aNbGradOn[g_CurrentSelection]--;
        if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eAudioOptionTypePage) {
            fn_vUpdateVolumeLineGameMenu2D(g_CurrentSelection, g_aNbGradOn[g_CurrentSelection], 10);
        }
    }
}

void fn_vChangeCurrentSelectedChar(void)
{
    char* szTmp;
    unsigned int N;

    szTmp = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[39].hText);

    N = g_CurrentColForSelection + g_CurrentLineForSelection * g_NbColForSelection; if (N >= strlen(szTmp))
    {
        g_CurrentColForSelection = (int)strlen(szTmp) - g_CurrentLineForSelection * g_NbColForSelection - 1;
    }

    N = g_CurrentColForSelection + g_CurrentLineForSelection * g_NbColForSelection;

    if (N == strlen(szTmp) - 1)
    {
        if (g_CurrentSelectedCharNumber > 0 && (g_CurrentSelectedCharNumber != g_NbCharForSaveName - 1 || g_CurrentNameForSavePage[g_CurrentSelectedCharNumber] == 0))
        {
            g_CurrentSelectedCharNumber--;
        }
        g_CurrentNameForSavePage[g_CurrentSelectedCharNumber] = 0;
    }
    else
    {
        g_CurrentNameForSavePage[g_CurrentSelectedCharNumber] = szTmp[N];

        if (g_CurrentSelectedCharNumber < g_NbCharForSaveName - 1)
            g_CurrentSelectedCharNumber++;
        else
            g_CurrentLineForSelection = g_NbLineForSelection - 1;
    }
}

unsigned int fn_uiOpenStream(char* szFilename)
{
    return fs_uiOpen__Q24usnd11CPS2FileMgrFPCc13_ERamLocation(szFilename, 0);
}

void FUN_00468260(void)
{
    ACP_tdxHandleOfMaterial hMaterial;

    if (DAT_007a77e4 == 0 && DAT_007a77e8 == 0)
    {
        if (FUN_00464db0(DAT_007a77ec, 0) == -1)
            return;
        hMaterial = DAT_005e6970;
        DAT_005e6970 = DAT_005e696c;
        DAT_005e696c = hMaterial;
        FUN_004717b0(DAT_007a77ec, &DAT_005e696c);
        DAT_007a77e0 = 0;
    }
    else
    {
        DAT_007a78f0--;
        if (DAT_007a78f0 != 0)
            return;
        FUN_00464db0(DAT_007a77ec, 0);
        DAT_007a77e4 = 0;
    }
    DAT_007a77e8 = 1;
    DAT_007a78f0--;
}

void FUN_00468300(void)
{
    if (DAT_007a77e4 == 0 && DAT_007a77e8 == 0)
    {
        if (FUN_00464e40(DAT_007a77ec, 0) == -1)
            return;
        FUN_004717b0(DAT_007a77ec, &DAT_005e6970);
    }
    else
    {
        DAT_007a78f0++;
        if (DAT_007a78f0 != 0)
            return;
        FUN_00464e40(DAT_007a77ec, 0);
        DAT_007a77e8 = 0;
    }
    DAT_007a77e4 = 1;
    DAT_007a78f0++;
}

void FUN_00468580(void)
{
    if (DAT_005e696c != NULL)
    {
        FUN_00471770(DAT_005e696c);
        DAT_005e696c = NULL;
    }
    if (DAT_005e6970 != NULL)
    {
        FUN_00471770(DAT_005e6970);
        DAT_005e6970 = NULL;
    }
}
