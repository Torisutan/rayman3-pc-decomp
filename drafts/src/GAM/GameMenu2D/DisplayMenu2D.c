#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "GAM.h"
#include "GLD.h"
#include "GLI.h"
#include "IPT.h"
#include "SVG.h"
#include "TMP.h"
#include "TXT.h"
#include "ago.h"
#include "GLI/Specif/mater_st.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"

long FUN_00464db0(char* p_szFileName, int bSame);
long FUN_00464e40(char* p_szFileName, int bSame);
BOOL FUN_004717b0(char* p_szFileName, ACP_tdxHandleOfMaterial* p_hMaterial);
void FUN_00471770(ACP_tdxHandleOfMaterial hMaterial);

#define M2D_C_ulTextColor     0xFFF5E9CF
#define M2D_C_ulSelectedColor 0xFFFFDA00
#define M2D_C_ulGrayedColor   0xFF003264
#define M2D_C_ulInfoColor     0xFF7A7777
#define M2D_C_ulTitleColor    0xFFF8E0AC
#define M2D_C_ulButtonColor   0xFFED9E4F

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
float DAT_005bf1a8 = 1.5f;
int g_CurrentSelectedTextSize = 250;
int g_IsIncreaseSelectedTextSize = 1;
int g_IsUpdateSelectedTextSize = 1;
float g_CurrentSelectedSpriteScale = 1.0f;
float g_YTitle = -20.0f;
float g_XTextLeft = 39.0f;
float g_XText = 75.0f;
float g_YButtonText = 95.0f;
int DAT_005bf1d0[] = { 0, 10, 9, 9, 12, 0, 3, 7, 10 };
int g_AreYouSureValue = 1;
char*                           DAT_005bf1f8 = "???";
char*                           DAT_005bf1fc = "...";
char                            DAT_005bf200[] = "\\f1:u";
char                            DAT_005bf208[] = "\\f1:d";
char                            DAT_005bf210[] = "\\f1:r";
char                            DAT_005bf218[] = "\\f1:l";
unsigned char g_aNbGradOn[3] = { 2, 5, 3 };
char g_aNumLesson[11][4] = { "134", "219", "502", "312", "100", "273", "321", "408", "069", "503", "169" };
float g_StepShake = 5.0f;
char g_SignStepShake = 1;
float g_XCenterStamp = 50.0f;
float g_YCenterStamp = 50.0f;
float g_ScaleStamp = 6.0f;
unsigned int g_aMaxHappyScoreByLevel[9] = { 20820, 44500, 25900, 58000, 55500, 26888, 26700, 43700, 48000 };

struct IPT_tdstEntryElement_* __cdecl IPT_fn_hGetEntryActionHandleForOptions(char* szName);
short FUN_00505770(struct IPT_tdstEntryElement_* _hElement);
void FUN_005057a0(struct IPT_tdstEntryElement_* _hElement, short _swValue);
int DAT_005e6a08 = 0;
float DAT_005e6a0c = 0.0f;
int g_IsIncreaseSelectedSpriteScale = 0;
float g_AngleGear1 = 0.0f;
float g_AngleGear2 = 0.0f;
char* g_szAreYouSureQuestion = NULL;
char* g_szHelp = NULL;
char g_CurrentSaveName[8] = "";
char g_CurrentNameForSavePage[10] = { 0 };
int g_CurrentColForSelection = 0;
int g_CurrentLineForSelection = 0;
int g_CurrentSelectedCharNumber = 0;
unsigned char                   g_NbArcadeOpen = 0;
unsigned char g_NbCinematicOpen = 0;
int g_bAlbumIsWorking = 0;
int g_bAlbumLoadInProgress = 0;
int g_bAlbumInitialized = 0;
int DAT_005e6a6c = 0;
int g_NumStepAnimeStamp = 0;

void FUN_004691a0(void);

int DAT_007a77d8;
struct tdst_Album_ g_stAlbum;
char g_szHallOfFameKeyString[20];
unsigned int g_aForKeyAlgo[4];
struct _tdstBinarizedDataForMenu g_aBinDataForMenu[131];
int g_StartMenuPage;
struct tdstMenu2DPages_ aMenu2DPages[35];

void FUN_00464ee0(char* szText, float* p_fWidth, float* p_fHeight)
{
    TXT_fn_fComputePixelLengthOfString(szText, p_fWidth, p_fHeight);
    *p_fWidth = 100.0f * (*p_fWidth / (float)g_p_stVpt->dwWidth);
    *p_fHeight = 100.0f * (*p_fHeight / (float)g_p_stVpt->dwHeight);
}

void fn_vDrawBackground(void)
{
    GLI_Material_fn_lSetTextureOp(g_hBGMaterialForMenu2D, 0, 2);
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 0.0f, 0.0f, 100.0f, 100.0f, 0.0f, 1.0f, 0.0f, 1.0f, g_hBGMaterialForMenu2D);
}

void fn_vDrawForeground(void)
{
    GLI_Material_fn_lSetTextureOp(g_hBGMaterialForMenu2D, 0, 3);
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 0.0f, 0.0f, 100.0f, 100.0f, 0.0f, 1.0f, 0.0f, 1.0f, g_hBGMaterialForMenu2D);
}

void FUN_00464ff0(float fLeft, float fRight, float fTop, float fBottom, unsigned long ulColor)
{
    GLI_vSetGlobalAlpha((float)(ulColor >> 24));
    GLI_vDraw2DRectangleWithColor(fLeft * (float)g_p_stVpt->dwWidth / 100.0f, fRight * (float)g_p_stVpt->dwWidth / 100.0f,
        fTop * (float)g_p_stVpt->dwHeight / 100.0f, fBottom * (float)g_p_stVpt->dwHeight / 100.0f, g_hSelectedFrameMaterialForMenu2D, ulColor);
    GLI_vSetGlobalAlpha(255.0f);
}

void FUN_004650b0(float X, float Y, char* szText, unsigned long ulColor)
{
    TXT_vAfficheSimpleWithShadow(g_p_stVpt, szText, X, Y, 0.0f, ulColor);
}

void FUN_004650e0(float X, float Y, float fWidthMax, char* szText, unsigned long ulColor)
{
    char szFirst[32];
    float fWidth, fHeight;
    char* p_szCurrent;
    unsigned int i;

    TXT_vAfficheSimpleWithColor(g_p_stVpt, szText + DAT_005e6a08, X - DAT_005e6a0c, Y, 0.0f, ulColor);
    DAT_005e6a0c += DAT_005bf1a8;
    if (DAT_005e6a0c > 20.0f)
    {
        i = 0;
        p_szCurrent = szText + DAT_005e6a08;
        while (p_szCurrent[i] == '\\')
        {
            if (p_szCurrent[++i] == 'f')
            {
                i++;
                while (p_szCurrent[i] != ':')
                    i++;
                i++;
            }
            else if (p_szCurrent[i] == 'c')
            {
                i++;
                while (p_szCurrent[i] != ':')
                    i++;
                i++;
                while (p_szCurrent[i] != ':')
                    i++;
                i++;
                while (p_szCurrent[i] != ':')
                    i++;
                i++;
            }
        }
        i++;
        strncpy(szFirst, p_szCurrent, i);
        szFirst[i] = '\0';
        FUN_00464ee0(szFirst, &fWidth, &fHeight);
        DAT_005e6a08 += i;
        DAT_005e6a0c -= fWidth * 10.0f;
        if (DAT_005e6a08 > strlen(szText))
        {
            DAT_005e6a08 = 0;
            DAT_005e6a0c = -fWidthMax;
        }
    }
}

void fn_vUpdateSelectedTextSize(void)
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

void fn_vDrawSelectedText(float X, float Y, char* szText)
{
    char szMsg[100];
    float fWidth, fHeight;

    FUN_00464ee0(szText, &fWidth, &fHeight);
    if (strstr(szText, "\\l") != NULL)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 0.1 * X - fWidth - 2.0, 0.1 * Y - 7.0, 0.1 * X + fWidth + 1.0, 0.1 * Y + fHeight, 0.3f, 0.64f, 0.42f, 0.56f, g_hFixMaterialForMenu2D);
    else
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 0.1 * X - fWidth - 2.0, 0.1 * Y - 7.0, 0.1 * X + fWidth + 1.0, 0.1 * Y + fHeight, 0.3f, 0.64f, 0.42f, 0.56f, g_hFixMaterialForMenu2D);

    sprintf(szMsg, "\\jc\\z%d:%s", g_CurrentSelectedTextSize, szText + (szText[0] == '\\' && szText[1] == 'j' ? 3 : 0));
    FUN_004650b0(X, Y, szMsg, M2D_C_ulSelectedColor);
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

void fn_vAnimeBeginPage(void)
{
    if (g_YTitle < 12.0f)
        g_YTitle += 4.0f;

    if (g_GotoRight)
    {
        if (g_XText < g_XTextLeft)
            g_XText += 4.0f;
        if (g_XText > g_XTextLeft)
            g_XText = g_XTextLeft;
    }
    else
    {
        if (g_XText > g_XTextLeft)
            g_XText -= 4.0f;
        if (g_XText < g_XTextLeft)
            g_XText = g_XTextLeft;
    }

    if (g_YButtonText > 80.0f)
        g_YButtonText -= 4.0f;

    if (g_YTitle >= 12.0f && ((g_XText >= g_XTextLeft && g_GotoRight) || (g_XText <= g_XTextLeft && !g_GotoRight)) && g_YButtonText <= 80.0f)
    {
        g_XText = g_XTextLeft;
        if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eLevelTypePage)
        {
            g_CurrentActionMenu2D = eActionAnimeStamp;
            FUN_004691a0();
        }
        else
            g_CurrentActionMenu2D = eActionNothing;
    }

    g_AngleGear1 += 0.3f;
    g_AngleGear2 -= 0.4f;
}

void fn_vAnimeEndPage(void)
{
    if (g_YTitle >= -20.0f)
        g_YTitle -= 4.0f;

    if (g_GotoRight)
    {
        if (g_XText <= 75.0f)
            g_XText += 4.0f;
    }
    else
    {
        if (g_XText >= 0.0f)
            g_XText -= 4.0f;
    }

    if (g_YButtonText <= 95.0f)
        g_YButtonText += 4.0f;

    if (g_YTitle < -20.0f && (g_XText > 75.0f || g_XText < 0.0f))
    {
        g_CurrentSelection = 0;
        g_CurrentActionMenu2D = eActionBeginOfPage;
        g_CurrentMenu2DPage = g_NextPage;
        g_YTitle = -20.0f;
        if (g_GotoRight)
            g_XText = 0.0f;
        else
            g_XText = 75.0f;

        switch (aMenu2DPages[g_CurrentMenu2DPage].eTypePage)
        {
            case eSaveFileTypePage:
                g_XTextLeft = 18.0f;
                break;
            case eControlOptionTypePage:
            case eAudioOptionTypePage:
                g_XTextLeft = 27.0f;
                break;
            default:
                g_XTextLeft = 39.0f;
                break;
        }
    }

    g_AngleGear1 -= 0.3f;
    g_AngleGear2 += 0.4f;
}

void FUN_00465810(void)
{
    char szTmp[100];

    if (g_CurrentMenu2DPage == g_MaxIndCurrentEnv - 1 && !g_EndOfGameIsDone)
    {
        if (g_RevisitMode)
        {
            sprintf(szTmp, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[31].hText));
            fn_vDrawSelectedText(280.0f, 10.0f * g_YButtonText + 20.0f, szTmp);
        }
    }
    else
    {
        sprintf(szTmp, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[32].hText));
        fn_vDrawSelectedText(280.0f, 10.0f * g_YButtonText + 20.0f, szTmp);
    }

    sprintf(szTmp, "\\jc\\z250:%s\\l\\l%s %d/%d\\l\\l%s\\l%d", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[29].hText),
        FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[42].hText), fn_ulR3GetEnvNbCage(g_CurrentMenu2DPage + 1), DAT_005bf1d0[g_CurrentMenu2DPage],
        FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[28].hText), fn_ulR3GetEnvScore(g_CurrentMenu2DPage + 1));
    FUN_004650b0(10.0f * g_XText, 450.0f, szTmp, M2D_C_ulTextColor);
}

void fn_vDrawTitleFrame(float xX1, float xY1, float xX2, float xY2)
{
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1, xY1, xX1 + 3.0f, xY1 + 3.0f, 0.54f, 0.625f, 0.02f, 0.11f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1 + 3.0f, xY1, xX2 - 3.0f, xY1 + 3.0f, 0.625f, 0.88f, 0.02f, 0.11f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX2 - 3.0f, xY1, xX2, xY1 + 3.0f, 0.88f, 0.968f, 0.02f, 0.11f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1, xY1 + 3.0f, xX1 + 3.0f, xY2 - 3.0f, 0.54f, 0.625f, 0.11f, 0.28f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1, xY2 - 3.0f, xX1 + 3.0f, xY2, 0.54f, 0.625f, 0.28f, 0.367f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1 + 3.0f, xY2 - 3.0f, xX2 - 3.0f, xY2, 0.63f, 0.88f, 0.28f, 0.367f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX2 - 3.0f, xY2 - 3.0f, xX2, xY2, 0.88f, 0.968f, 0.28f, 0.367f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX2 - 3.0f, xY1 + 3.0f, xX2, xY2 - 3.0f, 0.88f, 0.968f, 0.11f, 0.28f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1 + 3.0f, xY1 + 3.0f, xX2 - 3.0f, xY2 - 3.0f, 0.625f, 0.88f, 0.11f, 0.28f, g_hFixMaterialForMenu2D);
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

void fn_vDrawAreYouSurePage(void)
{
    char szMsg[50];
    float fL, fH;
    float fY_YesNo;

    FUN_00464ee0(g_szAreYouSureQuestion, &fL, &fH);
    fL = fL / 2.0f + 5.0f;
    FUN_00464ff0(40.0f - fL, 40.0f + fL, 30.0f, 50.0f + fH, 0xBB000000);
    fY_YesNo = 10.0f * (50.0f + fH - 5.0f);
    FUN_004650b0(400.0f, 400.0f, g_szAreYouSureQuestion, M2D_C_ulTextColor);

    if (g_AreYouSureValue)
    {
        sprintf(szMsg, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[82].hText));
        fn_vDrawSelectedText(350.0f, fY_YesNo, szMsg);
        sprintf(szMsg, "\\jc%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[83].hText));
        FUN_004650b0(450.0f, fY_YesNo, szMsg, M2D_C_ulTextColor);
    }
    else
    {
        sprintf(szMsg, "\\jc%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[82].hText));
        FUN_004650b0(350.0f, fY_YesNo, szMsg, M2D_C_ulTextColor);
        sprintf(szMsg, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[83].hText));
        fn_vDrawSelectedText(450.0f, fY_YesNo, szMsg);
    }
}

void fn_vDrawHelpPage(void)
{
    char szMsg[50];
    float fL, fH;
    float fY_Ok;

    FUN_00464ee0(g_szHelp, &fL, &fH);
    fL = fL / 2.0f + 5.0f;
    FUN_00464ff0(40.0f - fL, 40.0f + fL, 30.0f, 50.0f + fH, 0xBB000000);
    fY_Ok = 10.0f * (50.0f + fH - 5.0f);
    FUN_004650b0(400.0f, 400.0f, g_szHelp, M2D_C_ulTextColor);
    sprintf(szMsg, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[58].hText));
    fn_vDrawSelectedText(400.0f, fY_Ok, szMsg);
}

void FUN_00465dd0(void)
{
    char szTmp[512];

    sprintf(szTmp, "\\jc\\z200:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[0]);
    FUN_004650b0(10.0f * g_XText, 400.0f, szTmp, M2D_C_ulTextColor);
    fn_vDrawCenteredYesNo(10.0f * g_XText, 510.0f, g_CurrentSelection - 1);
}

void FUN_00465e50(void)
{
    char szTmp[512];

    sprintf(szTmp, "\\jc\\z200:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[0]);
    FUN_004650b0(10.0f * g_XText, 400.0f, szTmp, M2D_C_ulTextColor);
}

void FUN_00465e50_twin(void)
{
    char szTmp[512];

    sprintf(szTmp, "\\jc\\z200:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[0]);
    FUN_004650b0(10.0f * g_XText, 400.0f, szTmp, M2D_C_ulTextColor);
}

void fn_vDrawClassicPage(void)
{
    float Y;
    unsigned int i;
    char szTmp[50];

    Y = 300.0f;
    if (strlen(aMenu2DPages[g_CurrentMenu2DPage].Title) != 0)
        Y = 400.0f;

    for (i = 0; i < aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++)
    {
        if (i == g_CurrentSelection)
        {
            sprintf(szTmp, "%s", aMenu2DPages[g_CurrentMenu2DPage].aText[i]);
            fn_vDrawSelectedText(10.0f * g_XText, Y, szTmp);
        }
        else if (aMenu2DPages[g_CurrentMenu2DPage].abGrayed[i])
        {
            sprintf(szTmp, "\\jc\\z250:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[i]);
            FUN_004650b0(10.0f * g_XText, Y, szTmp, M2D_C_ulGrayedColor);
        }
        else
        {
            sprintf(szTmp, "\\jc\\z250:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[i]);
            FUN_004650b0(10.0f * g_XText, Y, szTmp, M2D_C_ulTextColor);
        }

        if (strstr(aMenu2DPages[g_CurrentMenu2DPage].aText[i], "\\l") != NULL)
            Y += 140.0f;
        else
            Y += 110.0f;
    }
}

void fn_vDrawOnOff(float X, float Y, int State)
{
    float fWidth, fHeight;

    if (State)
    {
        FUN_004650b0(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[68].hText), M2D_C_ulSelectedColor);
        FUN_00464ee0(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[68].hText), &fWidth, &fHeight);
        X += fWidth * 10.0f;
        FUN_004650b0(X, Y, " - ", M2D_C_ulTextColor);
        FUN_00464ee0(" - ", &fWidth, &fHeight);
        X += fWidth * 10.0f;
        FUN_004650b0(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[69].hText), M2D_C_ulGrayedColor);
    }
    else
    {
        FUN_004650b0(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[68].hText), M2D_C_ulGrayedColor);
        FUN_00464ee0(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[68].hText), &fWidth, &fHeight);
        X += fWidth * 10.0f;
        FUN_004650b0(X, Y, " - ", M2D_C_ulTextColor);
        FUN_00464ee0(" - ", &fWidth, &fHeight);
        X += fWidth * 10.0f;
        FUN_004650b0(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[69].hText), M2D_C_ulSelectedColor);
    }
}

void fn_vDrawCenteredYesNo(float X, float Y, int State)
{
    float fL, fH;
    float fW, fW2;

    FUN_00464ee0(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[82].hText), &fW, &fH);
    FUN_00464ee0(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[83].hText), &fW2, &fH);
    fW += fW2;
    FUN_00464ee0("-", &fW2, &fH);
    fW += fW2;
    fW += 6.0f;
    X -= 5.0f * fW;

    if (!State)
    {
        FUN_004650b0(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[82].hText), M2D_C_ulSelectedColor);
        FUN_00464ee0(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[82].hText), &fL, &fH);
        X += 10.0f * fL;
        X += 3.0f;
        FUN_004650b0(X, Y, "-", M2D_C_ulTextColor);
        FUN_00464ee0("-", &fL, &fH);
        X += 10.0f * fL;
        X += 3.0f;
        FUN_004650b0(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[83].hText), M2D_C_ulGrayedColor);
    }
    else
    {
        FUN_004650b0(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[82].hText), M2D_C_ulGrayedColor);
        FUN_00464ee0(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[82].hText), &fL, &fH);
        X += 10.0f * fL;
        X += 3.0f;
        FUN_004650b0(X, Y, "-", M2D_C_ulTextColor);
        FUN_00464ee0("-", &fL, &fH);
        X += 10.0f * fL;
        X += 3.0f;
        FUN_004650b0(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[83].hText), M2D_C_ulSelectedColor);
    }
}

void FUN_004663e0(void)
{
    float Y = 400.0f;
    unsigned int i;

    fn_vDrawClassicPage();
    for (i = 0; i < aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++)
    {
        fn_vDrawOnOff(10.0f * g_XText + 230.0f, Y, aMenu2DPages[g_CurrentMenu2DPage].aValue[i]);
        if (strstr(aMenu2DPages[g_CurrentMenu2DPage].aText[i], "\\l") != NULL)
            Y += 140.0f;
        else
            Y += 110.0f;
    }
}

void fn_vDrawVideoOptionPage(void)
{
    char szMsg[50];
    unsigned int i;
    int g_XTextOld;

    g_XTextOld = 0;
    for (i = 0; i < aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++)
    {
        if (i == 1)
        {
            g_XTextOld = g_XText;
            g_XText -= 12.0f;
        }
        if (i == g_CurrentSelection)
        {
            sprintf(szMsg, "%s", aMenu2DPages[g_CurrentMenu2DPage].aText[i]);
            fn_vDrawSelectedText(10.0f * g_XText, 400 + 110 * i, szMsg);
        }
        else
        {
            sprintf(szMsg, "\\jc\\z250:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[i]);
            FUN_004650b0(10.0f * g_XText, 400 + 110 * i, szMsg, M2D_C_ulTextColor);
        }
        if (i == 1)
        {
            fn_vDrawOnOff(10.0f * g_XText + 250.0f, 400 + 110 * i, aMenu2DPages[g_CurrentMenu2DPage].aValue[i]);
            g_XText = g_XTextOld;
        }
    }
}

void fn_vDrawScrollArrows(void)
{
    if (aMenu2DPages[g_CurrentMenu2DPage].NbEntry >= aMenu2DPages[g_CurrentMenu2DPage].NbSelection)
    {
        if (aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry != 0)
            GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 37.0f, 26.0f, 42.0f, 30.0f, 0.31f, 0.41f, 0.12f, 0.19f, g_hFixMaterialForMenu2D);
        if (aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection < aMenu2DPages[g_CurrentMenu2DPage].NbEntry)
            GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 37.0f, 79.0f, 42.0f, 83.0f, 0.3f, 0.41f, 0.007f, 0.086f, g_hFixMaterialForMenu2D);
    }
}

void FUN_00466710(void)
{
    strcpy(DAT_007a7920[0].szPadAction, "Pad_Start");
    strcpy(DAT_007a7920[0].szTitle, "Menu");
    DAT_007a7920[0].lType = 2;

    strcpy(DAT_007a7920[1].szKeyAction, "Key_Sauter");
    strcpy(DAT_007a7920[1].szPadAction, "Pad_Sauter");
    DAT_007a7920[1].lType = 3;
    strcpy(DAT_007a7920[1].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[109].hText));

    strcpy(DAT_007a7920[2].szKeyAction, "Key_Baisser");
    strcpy(DAT_007a7920[2].szPadAction, "Pad_Baisser");
    DAT_007a7920[2].lType = 3;
    strcpy(DAT_007a7920[2].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[110].hText));

    strcpy(DAT_007a7920[3].szKeyAction, "Key_Strafe");
    strcpy(DAT_007a7920[3].szPadAction, "Pad_Strafe");
    DAT_007a7920[3].lType = 3;
    strcpy(DAT_007a7920[3].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[111].hText));

    strcpy(DAT_007a7920[4].szKeyAction, "Key_Tirer");
    strcpy(DAT_007a7920[4].szPadAction, "Pad_Tirer");
    DAT_007a7920[4].lType = 3;
    strcpy(DAT_007a7920[4].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[112].hText));

    strcpy(DAT_007a7920[5].szKeyAction, "Key_Camera_Look");
    strcpy(DAT_007a7920[5].szPadAction, "Pad_Camera_Look");
    DAT_007a7920[5].lType = 3;
    strcpy(DAT_007a7920[5].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[113].hText));

    strcpy(DAT_007a7920[6].szKeyAction, "Key_Affiche_Jauge");
    strcpy(DAT_007a7920[6].szPadAction, "Pad_Affiche_Jauge");
    DAT_007a7920[6].lType = 3;
    strcpy(DAT_007a7920[6].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[114].hText));

    strcpy(DAT_007a7920[7].szKeyAction, "Key_Help");
    strcpy(DAT_007a7920[7].szPadAction, "Pad_Help");
    DAT_007a7920[7].lType = 3;
    strcpy(DAT_007a7920[7].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[84].hText));

    strcpy(DAT_007a7920[8].szKeyAction, "Key_Walk");
    DAT_007a7920[8].lType = 1;
    strcpy(DAT_007a7920[8].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[127].hText));

    strcpy(DAT_007a7920[9].szKeyAction, "Action_Clavier_Haut");
    DAT_007a7920[9].lType = 1;
    strcpy(DAT_007a7920[9].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[115].hText));

    strcpy(DAT_007a7920[10].szKeyAction, "Action_Clavier_Bas");
    DAT_007a7920[10].lType = 1;
    strcpy(DAT_007a7920[10].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[116].hText));

    strcpy(DAT_007a7920[11].szKeyAction, "Action_Clavier_Droite");
    DAT_007a7920[11].lType = 1;
    strcpy(DAT_007a7920[11].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[117].hText));

    strcpy(DAT_007a7920[12].szKeyAction, "Action_Clavier_Gauche");
    DAT_007a7920[12].lType = 1;
    strcpy(DAT_007a7920[12].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[118].hText));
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

void FUN_00467030(void)
{
    char szMsg[100];
    unsigned int i, j;

    i = 0;
    for (j = aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry; j < aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++, j++)
    {
        if (i == g_CurrentSelection)
        {
            if (DAT_007a7914)
                FUN_00466f90(szMsg, j);
            else
                FUN_00466ef0(szMsg, j);
            fn_vDrawSelectedText(10.0f * g_XText, 380 + 100 * i, szMsg);
        }
        else
        {
            FUN_00466ef0(szMsg, j);
            FUN_004650b0(10.0f * g_XText, 380 + 100 * i, szMsg, M2D_C_ulTextColor);
        }
    }
    fn_vDrawScrollArrows();
}

void fn_vDrawGraduation(float xX, float yY, unsigned char NbGradOn)
{
    unsigned char i;

    for (i = 0; i < 10; i++)
    {
        float fLeft = xX + 2.0f * (float)i;

        if (i >= NbGradOn)
            FUN_00464ff0(fLeft, fLeft + 1.5f, yY, yY + 4.0f, 0xFF9597B0);
        else
            FUN_00464ff0(fLeft, fLeft + 1.5f, yY, yY + 4.0f, M2D_C_ulSelectedColor);
    }
}

void FUN_004671d0(void)
{
    fn_vDrawClassicPage();
    GLI_vSetGlobalAlpha(255.0f);
    fn_vDrawGraduation(g_XText + 13.0f, 36.0f, g_aNbGradOn[0]);
    fn_vDrawGraduation(g_XText + 13.0f, 47.0f, g_aNbGradOn[1]);
    fn_vDrawGraduation(g_XText + 13.0f, 58.0f, g_aNbGradOn[2]);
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

void fn_vDrawSavePage(void)
{
    char szChar[50];
    int l;
    int i;
    char* szTmp;
    unsigned int j;
    int c;
    int N;
    float fL;
    float fH;

    szTmp = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[39].hText);
    N = strlen(szTmp);
    i = 0;
    l = 0;

    fn_vDrawTitleFrame(g_XText - 5.0f, 16.0f, g_XText + 50.0f, 28.0f);

    sprintf(szChar, "\\z300:%s  ", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[40].hText));
    FUN_004650b0(10.0f * g_XText, 250.0f, szChar, M2D_C_ulTextColor);
    FUN_00464ee0(szChar, &fL, &fH);
    fL *= 10.0f;

    for (j = 0; j < strlen(g_CurrentNameForSavePage); j++)
    {
        if (j == g_NbCharForSaveName - 1)
        {
            sprintf(szChar, "%c", g_CurrentNameForSavePage[j]);
            fn_vDrawSelectedText(10.0f * g_XText + 49.0f * j + fL, 250.0f, szChar);
        }
        else
        {
            sprintf(szChar, "\\jc\\z300:%c", g_CurrentNameForSavePage[j]);
            FUN_004650b0(10.0f * g_XText + 49.0f * j + fL, 250.0f, szChar, M2D_C_ulTextColor);
        }
    }

    for (j = strlen(g_CurrentNameForSavePage); j < g_NbCharForSaveName; j++)
    {
        if (j == strlen(g_CurrentNameForSavePage))
        {
            sprintf(szChar, "-");
            fn_vDrawSelectedText(10.0f * g_XText + 49.0f * j + fL, 250.0f, szChar);
        }
        else
        {
            sprintf(szChar, "\\jc\\z300:-");
            FUN_004650b0(10.0f * g_XText + 49.0f * j + fL, 250.0f, szChar, M2D_C_ulTextColor);
        }
    }

    if (g_CurrentLineForSelection < g_NbLineForSelection - 1)
    {
        if (g_CurrentColForSelection + g_CurrentLineForSelection * g_NbColForSelection >= N)
            g_CurrentColForSelection = N - g_CurrentLineForSelection * g_NbColForSelection - 1;
    }

    while (i < N)
    {
        for (c = 0; c < g_NbColForSelection; c++)
        {
            if (c == g_CurrentColForSelection && l == g_CurrentLineForSelection)
            {
                sprintf(szChar, "%c", szTmp[i++]);
                fn_vDrawSelectedText(10.0f * (g_XText + 4.9f * c), (float)((8 * l + 40) * 10), szChar);
            }
            else
            {
                sprintf(szChar, "\\jc\\z300:%c", szTmp[i++]);
                FUN_004650b0(10.0f * (g_XText + 4.9f * c), (float)((8 * l + 40) * 10), szChar, M2D_C_ulTextColor);
            }
        }
        l++;
    }

    if (g_CurrentLineForSelection < g_NbLineForSelection - 1)
    {
        sprintf(szChar, "\\jc\\z300:%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[58].hText));
        FUN_004650b0(390.0f, (float)((8 * l + 43) * 10), szChar, M2D_C_ulTextColor);
    }
    else
    {
        sprintf(szChar, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[58].hText));
        fn_vDrawSelectedText(390.0f, (float)((8 * l + 43) * 10), szChar);
    }
}

void FUN_00467840(void)
{
    char szMsg[50];
    unsigned int i, j;

    i = 0;
    for (j = aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry; j < aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++, j++)
    {
        if (i == g_CurrentSelection)
            FUN_00464ff0(g_XText - 25.0f, g_XText + 23.0f, 31 + 18 * i, 42 + 18 * i, 0x8000AA88);
        sprintf(szMsg, "\\jc%s - %s", g_aFileEntryArray[j].Name, g_aFileEntryArray[j].DateTime);
        FUN_004650b0(10.0f * g_XText, 360 + 180 * i, szMsg, M2D_C_ulTextColor);
        sprintf(szMsg, "\\jc%s : %d - %s : %d", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[59].hText), g_aFileEntryArray[j].ulScore,
            FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[60].hText), g_aFileEntryArray[j].ulNbCage);
        FUN_004650b0(10.0f * g_XText, 410 + 180 * i, szMsg, M2D_C_ulTextColor);
    }
    fn_vDrawScrollArrows();
}

void fn_vDrawArcadePage(void)
{
    char szMsg[50];
    unsigned int j;
    unsigned int i;

    i = 0;
    for (j = aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry; j < aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++, j++)
    {
        if (j < g_NbArcadeOpen)
        {
            if (i == g_CurrentSelection)
                fn_vDrawSelectedText(10.0f * g_XText, 380 + 100 * i, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[g_FirstArcadeNameText + j].hText));
            else
            {
                sprintf(szMsg, "\\jc%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[g_FirstArcadeNameText + j].hText));
                FUN_004650b0(10.0f * g_XText, 380 + 100 * i, szMsg, M2D_C_ulTextColor);
            }
        }
        else
        {
            if (i == g_CurrentSelection)
                fn_vDrawSelectedText(10.0f * g_XText, 380 + 100 * i, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[99].hText));
            else
            {
                sprintf(szMsg, "\\jc%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[99].hText));
                FUN_004650b0(10.0f * g_XText, 380 + 100 * i, szMsg, M2D_C_ulTextColor);
            }
        }
    }
    fn_vDrawScrollArrows();
}

void fn_vDrawCinematicPage(void)
{
    int l;
    int c;
    int j;
    int bSelected;

    j = 0;
    for (l = 0; l < g_NbLineForSelection; l++)
    {
        for (c = 0; c < g_NbColForSelection; c++)
        {
            bSelected = (c == g_CurrentColForSelection && l == g_CurrentLineForSelection);
            if (j < g_NbCinematicOpen)
            {
                if (bSelected)
                    fn_vDraw2DSelectedSpriteWithPercentAndUVs(g_p_stVpt, 22.0f + 11.0f * c, 28.0f + 17.0f * l, 22.0f + 10.0f * (c + 1) + c, 28.0f + 16.0f * (l + 1) + l - 1.5f,
                        0.33f * c, 0.33f * (c + 1.0f), 0.33f * l, 0.33f * (l + 1.0f), g_hFixMaterialForSelectedFilms);
                else
                    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 22.0f + 11.0f * c, 28.0f + 17.0f * l, 22.0f + 10.0f * (c + 1) + c, 28.0f + 16.0f * (l + 1) + l - 1.5f,
                        0.33f * c, 0.33f * (c + 1.0f), 0.33f * l, 0.33f * (l + 1.0f), g_hFixMaterialForSelectedFilms);
            }
            else
            {
                if (bSelected)
                    fn_vDraw2DSelectedSpriteWithPercentAndUVs(g_p_stVpt, 22.0f + 11.0f * c, 28.0f + 17.0f * l, 22.0f + 10.0f * (c + 1) + c, 28.0f + 16.0f * (l + 1) + l - 1.5f,
                        0.5f, 1.0f, 0.0f, 0.5f, g_hFixMaterialForArcadeAndFilms);
                else
                    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 22.0f + 11.0f * c, 28.0f + 17.0f * l, 22.0f + 10.0f * (c + 1) + c, 28.0f + 16.0f * (l + 1) + l - 1.5,
                        0.5f, 1.0f, 0.0f, 0.5f, g_hFixMaterialForArcadeAndFilms);
            }
            j++;
        }
    }

    if (g_CurrentColForSelection + g_NbColForSelection * g_CurrentLineForSelection < g_NbCinematicOpen)
        FUN_004650b0(120.0f, 825.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[g_FirstCineNameText + g_CurrentColForSelection + g_NbColForSelection * g_CurrentLineForSelection].hText), M2D_C_ulTextColor);
    else
        FUN_004650b0(120.0f, 825.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[99].hText), M2D_C_ulTextColor);
}

void fn_vDrawXTraPage(void)
{
    unsigned int i;
    unsigned int j;
    unsigned int N;
    char szMsg[50];

    N = g_NbArcadeOpen;
    i = 0;
    if (N > 9)
        N = 9;
    for (j = aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry; j < aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++, j++)
    {
        if (j < N)
        {
            if (i == g_CurrentSelection)
            {
                sprintf(szMsg, "%s%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[48].hText), g_aNumLesson[j]);
                fn_vDrawSelectedText(10.0f * g_XText, 380 + 100 * i, szMsg);
            }
            else
            {
                sprintf(szMsg, "\\jc%s%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[48].hText), g_aNumLesson[j]);
                FUN_004650b0(10.0f * g_XText, 380 + 100 * i, szMsg, M2D_C_ulTextColor);
            }
        }
        else
        {
            if (i == g_CurrentSelection)
                fn_vDrawSelectedText(10.0f * g_XText, 380 + 100 * i, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[99].hText));
            else
            {
                sprintf(szMsg, "\\jc%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[99].hText));
                FUN_004650b0(10.0f * g_XText, 380 + 100 * i, szMsg, M2D_C_ulTextColor);
            }
        }
    }
    fn_vDrawScrollArrows();
}

void FUN_00468040(void)
{
    char szMsg[20];
    unsigned int i;

    fn_vEncodeKey(g_szHallOfFameKeyString, fn_ulR3GetEnvScore(0), fn_ulR3GetEnvNbCage(0), g_aForKeyAlgo[3]);
    for (i = 0; i < strlen(g_szHallOfFameKeyString); i++)
    {
        if (g_szHallOfFameKeyString[i] == '-')
            g_szHallOfFameKeyString[i] = '|';
    }
    sprintf(szMsg, "\\jc%s", g_szHallOfFameKeyString);
    FUN_004650b0(400.0f, 400.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[50].hText), M2D_C_ulTextColor);
    FUN_00464ff0(25.0f, 55.0f, 60.0f, 66.0f, 0xBB000000);
    FUN_004650b0(400.0f, 650.0f, szMsg, M2D_C_ulTextColor);
}

void fn_vDrawRecapPage(void)
{
    unsigned int i;
    char szTmp[2048];

    fn_vEncodeKey(g_szHallOfFameKeyString, fn_ulR3GetEnvScore(0), fn_ulR3GetEnvNbCage(0), g_aForKeyAlgo[3]);
    for (i = 0; i < strlen(g_szHallOfFameKeyString); i++)
    {
        if (g_szHallOfFameKeyString[i] == '-')
            g_szHallOfFameKeyString[i] = '|';
    }
    sprintf(szTmp, "\\jc%s\\l\\l%s\\l\\l%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[102].hText), g_szHallOfFameKeyString, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[103].hText));
    FUN_004650b0(500.0f, 120.0f, szTmp, M2D_C_ulTextColor);
}

void FUN_004681e0(void)
{
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 65.0f, 29.0f, 68.0f, 34.0f, 0.89f, 0.97f, 0.75f, 0.85f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 12.0f, 29.0f, 15.0f, 34.0f, 0.89f, 0.97f, 0.875f, 0.98f, g_hFixMaterialForMenu2D);
}

void fn_vPreviousSnapShot(void)
{
    ACP_tdxHandleOfMaterial hMaterial;

    if (g_stAlbum.bMoveForward == 0 && g_stAlbum.bMoveBackward == 0)
    {
        if (FUN_00464db0(g_stAlbum.szFileName, 0) == -1)
            return;
        hMaterial = g_hFixMaterialForAlbum[1];
        g_hFixMaterialForAlbum[1] = g_hFixMaterialForAlbum[0];
        g_hFixMaterialForAlbum[0] = hMaterial;
        FUN_004717b0(g_stAlbum.szFileName, &g_hFixMaterialForAlbum[0]);
        g_stAlbum.fPicturePercentage = 0.0f;
    }
    else
    {
        g_stAlbum.lSnapID--;
        if (g_stAlbum.lSnapID != 0)
            return;
        FUN_00464db0(g_stAlbum.szFileName, 0);
        g_stAlbum.bMoveForward = 0;
    }
    g_stAlbum.bMoveBackward = 1;
    g_stAlbum.lSnapID--;
}

void fn_vNextSnapShot(void)
{
    if (g_stAlbum.bMoveForward == 0 && g_stAlbum.bMoveBackward == 0)
    {
        if (FUN_00464e40(g_stAlbum.szFileName, 0) == -1)
            return;
        FUN_004717b0(g_stAlbum.szFileName, &g_hFixMaterialForAlbum[1]);
    }
    else
    {
        g_stAlbum.lSnapID++;
        if (g_stAlbum.lSnapID != 0)
            return;
        FUN_00464e40(g_stAlbum.szFileName, 0);
        g_stAlbum.bMoveBackward = 0;
    }
    g_stAlbum.bMoveForward = 1;
    g_stAlbum.lSnapID++;
}

void FUN_00468380(void)
{
    ACP_tdxHandleOfMaterial hMaterial;
    float fNext;

    FUN_004681e0();
    if (DAT_007a77d8)
    {
        g_stAlbum.fPicturePercentage = 1.0f;
        g_stAlbum.bMoveForward = 0;
        g_stAlbum.bMoveBackward = 0;
        g_stAlbum.lSnapID = 0;
        DAT_007a77d8 = 0;
        if (FUN_00464db0(g_stAlbum.szFileName, 1) != -1)
            FUN_004717b0(g_stAlbum.szFileName, &g_hFixMaterialForAlbum[0]);
        else
            g_hFixMaterialForAlbum[0] = NULL;
    }

    if (g_stAlbum.bMoveForward)
    {
        g_stAlbum.fPicturePercentage -= 2.0f * g_fTimeDifference;
        if (g_stAlbum.fPicturePercentage <= 0.0f)
        {
            g_stAlbum.bMoveForward = 0;
            hMaterial = g_hFixMaterialForAlbum[1];
            g_hFixMaterialForAlbum[1] = g_hFixMaterialForAlbum[0];
            g_hFixMaterialForAlbum[0] = hMaterial;
            g_stAlbum.fPicturePercentage = 1.0f;
            g_stAlbum.lSnapID--;
            if (g_stAlbum.lSnapID > 0)
            {
                fn_vNextSnapShot();
                g_stAlbum.lSnapID--;
            }
        }
    }

    if (g_stAlbum.bMoveBackward)
    {
        g_stAlbum.fPicturePercentage += 2.0f * g_fTimeDifference;
        if (g_stAlbum.fPicturePercentage >= 1.0f)
        {
            g_stAlbum.bMoveBackward = 0;
            g_stAlbum.fPicturePercentage = 1.0f;
            g_stAlbum.lSnapID++;
            if (g_stAlbum.lSnapID < 0)
            {
                fn_vPreviousSnapShot();
                g_stAlbum.lSnapID++;
            }
        }
    }

    fNext = 1.0f - g_stAlbum.fPicturePercentage;
    if (g_hFixMaterialForAlbum[0] != NULL && g_stAlbum.fPicturePercentage != 0.0f)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 17.3f, 30.4f, 44.7f * g_stAlbum.fPicturePercentage + 17.3f, 75.1f, fNext, 1.0f, 5.0f / 6.0f, 1.0f / 6.0f, g_hFixMaterialForAlbum[0]);
    if (g_hFixMaterialForAlbum[1] != NULL && g_stAlbum.fPicturePercentage != 1.0f)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 44.7f * g_stAlbum.fPicturePercentage + 17.3f, 30.4f, 62.0f, 75.1f, 0.0f, fNext, 5.0f / 6.0f, 1.0f / 6.0f, g_hFixMaterialForAlbum[1]);
}

void FUN_00468580(void)
{
    if (g_hFixMaterialForAlbum[0] != NULL)
    {
        FUN_00471770(g_hFixMaterialForAlbum[0]);
        g_hFixMaterialForAlbum[0] = NULL;
    }
    if (g_hFixMaterialForAlbum[1] != NULL)
    {
        FUN_00471770(g_hFixMaterialForAlbum[1]);
        g_hFixMaterialForAlbum[1] = NULL;
    }
}

void FUN_004685c0(void)
{
    FUN_004650e0(744.0f, 159.0f, 180.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[DAT_005e6a6c + 119].hText), 0xFF000000);
}

void FUN_00468600(void)
{
    if (g_CurrentIndSubMenu > -1)
        FUN_004650b0(830.0f, 658.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[35].hText), M2D_C_ulButtonColor);
    else if (g_CurrentMenu2DPage != g_StartMenuPage && g_2DMenuID != 1 && !g_ExitForbidden)
        FUN_004650b0(830.0f, 634.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[34].hText), M2D_C_ulButtonColor);
    if (!g_NoValidate)
        FUN_004650b0(830.0f, 737.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[36].hText), M2D_C_ulButtonColor);
    if (g_2DMenuID != 1)
    {
        if (!g_NoBonusShortcut)
            FUN_004650b0(830.0f, 818.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[43].hText), M2D_C_ulButtonColor);
        if (!g_NoGameShortcut)
            FUN_004650b0(830.0f, 899.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[55].hText), M2D_C_ulButtonColor);
    }
}

void fn_vDrawGlobalInfo(void)
{
    char szTmp1[50];
    char* szGlobalScore;
    unsigned int ulScore;
    unsigned int ulValue;
    unsigned int ulNbCage;
    float XChar;

    szGlobalScore = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[61].hText);
    XChar = 755.0f;
    FUN_004650b0(750.0f, 220.0f, szGlobalScore, M2D_C_ulInfoColor);

    ulScore = fn_ulR3GetEnvScore(0);

    ulValue = ulScore / 100000;
    sprintf(szTmp1, "\\jc\\z%d:%d", 250, ulValue);
    FUN_004650b0(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);
    XChar += 29.0f;

    ulScore -= ulValue * 100000;
    ulValue = ulScore / 10000;
    sprintf(szTmp1, "\\jc\\z%d:%d", 250, ulValue);
    FUN_004650b0(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);
    XChar += 29.0f;

    ulScore -= ulValue * 10000;
    ulValue = ulScore / 1000;
    sprintf(szTmp1, "\\jc\\z%d:%d", 250, ulValue);
    FUN_004650b0(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);
    XChar += 29.0f;

    ulScore -= ulValue * 1000;
    ulValue = ulScore / 100;
    sprintf(szTmp1, "\\jc\\z%d:%d", 250, ulValue);
    FUN_004650b0(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);
    XChar += 29.0f;

    ulScore -= ulValue * 100;
    ulValue = ulScore / 10;
    sprintf(szTmp1, "\\jc\\z%d:%d", 250, ulValue);
    FUN_004650b0(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);
    XChar += 29.0f;

    ulScore -= ulValue * 10;
    sprintf(szTmp1, "\\jc\\z%d:%d", 250, ulScore);
    FUN_004650b0(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);

    ulNbCage = fn_ulR3GetEnvNbCage(0);
    FUN_004650b0(782.0f, 420.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[42].hText), M2D_C_ulInfoColor);

    ulValue = ulNbCage / 10;
    sprintf(szTmp1, "\\jc\\z%d:%d", 250, ulValue);
    FUN_004650b0(861.0f, 422.0f, szTmp1, M2D_C_ulInfoColor);

    ulNbCage -= ulValue * 10;
    sprintf(szTmp1, "\\jc\\z%d:%d", 250, ulNbCage);
    FUN_004650b0(890.0f, 422.0f, szTmp1, M2D_C_ulInfoColor);

    FUN_00468600();
}

void DrawCurrentPage(void)
{
    switch (aMenu2DPages[g_CurrentMenu2DPage].eTypePage)
    {
    case eLevelTypePage:
        FUN_00465810();
        break;
    case 5:
        FUN_00467030();
        break;
    case eAudioOptionTypePage:
        FUN_004671d0();
        break;
    case eLoadFileTypePage:
        FUN_00467840();
        break;
    case eSaveFileTypePage:
        fn_vDrawSavePage();
        break;
    case eArcadeTypePage:
        fn_vDrawArcadePage();
        break;
    case eXTraTypePage:
        fn_vDrawXTraPage();
        break;
    case eCinematicTypePage:
        fn_vDrawCinematicPage();
        break;
    case eAlbumTypePage:
        FUN_00468380();
        break;
    case eHallOfFameTypePage:
        FUN_00468040();
        break;
    case eControlOptionTypePage:
        FUN_004663e0();
        break;
    case eVideoOptionTypePage:
        fn_vDrawVideoOptionPage();
        break;
    case eCenterScreenTypePage:
        FUN_00465e50_twin();
        break;
    case ePal60_1_TypePage:
    case ePal60_2_TypePage:
    case eProgressive_1_TypePage:
    case eProgressive_2_TypePage:
        FUN_00465e50();
        break;
    case ePal60_3_TypePage:
    case eProgressive_3_TypePage:
        FUN_00465dd0();
        break;
    case eEndOfGamePage:
        fn_vDrawRecapPage();
        break;
    default:
        fn_vDrawClassicPage();
        break;
    }
}

void DrawTitle(void)
{
    int x1;
    int y1f;
    int x2;
    int y2;
    int _x1;
    int _y1;
    int _x2;
    int _y2;
    int D;
    int D1;
    int D2;
    char szTitle2[50];
    char szTitle1[50];
    char* szTmp;

    if (strlen(aMenu2DPages[g_CurrentMenu2DPage].Title) != 0)
    {
        szTmp = strstr(aMenu2DPages[g_CurrentMenu2DPage].Title, "\\l");
        if (szTmp != NULL)
        {
            strncpy(szTitle1, aMenu2DPages[g_CurrentMenu2DPage].Title, szTmp - aMenu2DPages[g_CurrentMenu2DPage].Title);
            szTitle1[szTmp - aMenu2DPages[g_CurrentMenu2DPage].Title] = 0;
            sprintf(szTitle2, "\\jc\\z300:%s", szTitle1);
            sprintf(szTitle1, "\\jc\\z300:%s", szTmp + 2);

            TXT_GetBoundingBox2(g_p_stVpt, szTitle2, &x1, &y1f, &x2, &y2, 35, (int)(g_YTitle + 10.0f));
            TXT_GetBoundingBox2(g_p_stVpt, szTitle1, &_x1, &_y1, &_x2, &_y2, 40, (int)(g_YTitle + 16.0f));

            D1 = x2 - x1;
            D2 = _x2 - _x1;
            if (D1 > D2)
                D = (D1 + 13) / 2;
            else
                D = (D2 + 13) / 2;
            if (x1 > _x1)
                x1 = _x1;

            fn_vDrawTitleFrame(35 - D, g_YTitle, D + 43, _y2 + 4);

            szTitle2[2] = 'l';
            szTitle1[2] = 'l';
            FUN_004650b0((float)(10 * (39 - D)), 10.0f * g_YTitle + 100.0f, szTitle2, M2D_C_ulTitleColor);
            FUN_004650b0((float)(10 * (49 - D)), 10.0f * g_YTitle + 160.0f, szTitle1, M2D_C_ulTitleColor);
        }
        else
        {
            sprintf(szTitle1, "\\z300:%s", aMenu2DPages[g_CurrentMenu2DPage].Title);

            TXT_GetBoundingBox2(g_p_stVpt, szTitle1, &x1, &y1f, &x2, &y2, 37, (int)(g_YTitle + 10.0f));
            D = (x2 - x1 + 13) / 2;

            fn_vDrawTitleFrame(35 - D, g_YTitle, D + 43, y2 + 4);
            FUN_004650b0((float)(10 * (39 - D)), 10.0f * g_YTitle + 100.0f, szTitle1, M2D_C_ulTitleColor);
        }

        if (aMenu2DPages[g_CurrentMenu2DPage].hMaterial)
            GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, D + 29, g_YTitle, D + 39, g_YTitle + 13.0f, 0.0f, 1.0f, 0.0f, 1.0f, aMenu2DPages[g_CurrentMenu2DPage].hMaterial);
    }
}

void fn_vDrawGears(void)
{
    if (g_hFixMaterialForMenu2D)
    {
        GLI_vDraw2DSpriteAndRotateWithPercentAndUVs(g_p_stVpt, 48.5f, 84.0f, 63.0f, 103.5f, 0.5f, 0.83f, 0.63f, 0.98f, g_AngleGear1, g_hFixMaterialForMenu2D);
        GLI_vDraw2DSpriteAndRotateWithPercentAndUVs(g_p_stVpt, 37.9f, 84.6f, 49.4f, 98.4f, 0.22f, 0.49f, 0.75f, 0.99f, g_AngleGear2, g_hFixMaterialForMenu2D);
        GLI_vDraw2DSpriteAndRotateWithPercentAndUVs(g_p_stVpt, 24.41f, 94.33f, 35.91f, 108.13f, 0.22f, 0.49f, 0.75f, 0.99f, g_AngleGear2, g_hFixMaterialForMenu2D);
    }
}

void fn_vDrawArrows(void)
{
    if (g_NotLeft)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 6.64f, 46.09f, 13.47f, 53.51f, 0.83f, 0.98f, 0.43f, 0.53f, g_hFixMaterialForMenu2D);
    if (g_NotRight)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 65.0f, 49.7f, 72.85f, 58.2f, 0.68f, 0.8f, 0.44f, 0.54f, g_hFixMaterialForMenu2D);
}

void fn_vDrawButtons(void)
{
    if (g_CurrentMenu2DPage == g_StartMenuPage || (g_ExitForbidden && g_CurrentIndSubMenu == -1))
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 73.63f, 61.71f, 81.0f, 66.6f, 0.867f, 0.976f, 0.586f, 0.687f, g_hFixMaterialForMenu2D);
    if (g_NoValidate)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 73.04f, 69.92f, 82.0f, 74.6f, 0.867f, 0.976f, 0.586f, 0.687f, g_hFixMaterialForMenu2D);
    if (g_NoBonusShortcut)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 73.82f, 78.12f, 77.34f, 82.81f, 0.867f, 0.976f, 0.586f, 0.687f, g_hFixMaterialForMenu2D);
    if (g_NoGameShortcut)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 73.43f, 85.93f, 76.95f, 90.62f, 0.867f, 0.976f, 0.586f, 0.687f, g_hFixMaterialForMenu2D);
}

void FUN_004690e0(void)
{
    g_CurrentActionMenu2D = eActionShakeCamera;
    g_StepShake = 5.0f;
}

void fn_vShakeCamera(void)
{
    g_p_stVpt->iOffsetPosX = (int)(g_SignStepShake * g_StepShake);
    g_p_stVpt->iOffsetPosY = (int)(g_SignStepShake * g_StepShake);
    if (g_StepShake < 0.5f)
    {
        g_p_stVpt->iOffsetPosX = 0;
        g_p_stVpt->iOffsetPosY = 0;
        g_CurrentActionMenu2D = eActionNothing;
    }
    g_StepShake -= g_StepShake / 2.0f;
    g_SignStepShake -= 2 * g_SignStepShake;
}

void FUN_004691a0(void)
{
    g_NumStepAnimeStamp = 0;
    g_XCenterStamp = 50.0f;
    g_YCenterStamp = 50.0f;
    g_ScaleStamp = 6.0f;
}

void fn_vAnimeStamp(void)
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
        FUN_004690e0();
        fn_vPlaySoundInGameMenu2D(0);
    }
}

void fn_vDrawStamp(void)
{
    if (g_hFixMaterialForMenu2D)
    {
        if (fn_ulR3GetEnvScore(g_CurrentMenu2DPage + 1) > g_aMaxHappyScoreByLevel[g_CurrentMenu2DPage])
            GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, g_XCenterStamp - 6.0f * g_ScaleStamp, g_YCenterStamp - 6.0f * g_ScaleStamp, g_XCenterStamp + 6.0f * g_ScaleStamp, g_YCenterStamp + 6.0f * g_ScaleStamp, 0.0f, 0.28f, 0.28f, 0.56f, g_hFixMaterialForMenu2D);
        else
            GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, g_XCenterStamp - 6.0f * g_ScaleStamp, g_YCenterStamp - 6.0f * g_ScaleStamp, g_XCenterStamp + 6.0f * g_ScaleStamp, g_YCenterStamp + 6.0f * g_ScaleStamp, 0.0f, 0.28f, 0.0f, 0.28f, g_hFixMaterialForMenu2D);
    }
}

void fn_vDrawQuitPage(void)
{
    if (g_hFixMaterialForMenu2D)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 8.0f, 20.0f, 60.0f, 60.0f, 0.0f, 1.0f, 0.05f, 0.625f, g_hFixMaterialForMenu2D);
    FUN_004650b0(400.0f, 380.0f, "\\jcDo you really want", M2D_C_ulTextColor);
    FUN_004650b0(400.0f, 460.0f, "\\jcto quit", M2D_C_ulTextColor);
    if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eSaveFileTypePage)
        FUN_004650b0(400.0f, 540.0f, "\\jcand load a new game ?", M2D_C_ulTextColor);
    else if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eLevelTypePage)
        FUN_004650b0(400.0f, 540.0f, "\\jcand revisit ?", M2D_C_ulTextColor);
}

void fn_vDisplayInGameMenu2D(struct GLD_tdstViewportAttributes_* p_stVpt)
{
    g_p_stVpt = p_stVpt;
    fn_vUpdateSelectedTextSize();
    fn_vManageMenu2D();

    if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage != eEndOfGamePage)
    {
        fn_vDrawBackground();
        switch (g_CurrentActionMenu2D)
        {
            case eActionBeginOfPage:
                fn_vAnimeBeginPage();
                break;
            case eActionEndOfPage:
                fn_vAnimeEndPage();
                break;
            case eActionAnimeStamp:
                fn_vAnimeStamp();
                break;
            case eActionShakeCamera:
                fn_vShakeCamera();
                break;
            case eActionNothing:
                break;
        }
    }
    else
    {
        g_CurrentActionMenu2D = eActionNothing;
        GLI_vSetGlobalAlpha(255.0f);
        GLI_vDraw2DRectangleWithColor(0.0f, (float)g_p_stVpt->dwWidth, 0.0f, (float)g_p_stVpt->dwHeight, NULL, 0xFF000000);
    }

    DrawCurrentPage();

    if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage != eEndOfGamePage)
    {
        if (g_CurrentActionMenu2D == eActionAreYouSure)
            fn_vDrawAreYouSurePage();
        if (g_CurrentActionMenu2D == eActionHelp)
            fn_vDrawHelpPage();
        if ((g_CurrentActionMenu2D == eActionNothing || g_CurrentActionMenu2D == eActionShakeCamera) && aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eLevelTypePage)
            fn_vDrawStamp();
        DrawTitle();
        FUN_004685c0();
        fn_vDrawForeground();
        if (g_CurrentActionMenu2D == eActionAnimeStamp)
            fn_vDrawStamp();
        fn_vDrawArrows();
        fn_vDrawButtons();
        fn_vDrawGlobalInfo();
        fn_vDrawGears();
    }

    if (g_CurrentActionMenu2D == eActionValidateSelection)
        fn_vDrawQuitPage();
}
