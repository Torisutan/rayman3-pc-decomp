#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "IPT.h"
#include "MMG.h"
#include "PrivErm.h"
#include <stdio.h>
#include <windows.h>
#include "GLI/Specif/PC_Device.h"

#define Erm_M_PrintInfoWindow(szTxt1, szTxt2)

struct tdstLastErrorInfo_ {
    unsigned short uwLastErr;
    unsigned char ucLastFailedModuleId;
    unsigned int ulChannelId;
};

struct tdstLastErrorInfo_ g_stErmTheLastErrorInfo[3];
int DAT_005d2640;
unsigned char g_ucErmModuleId = C_ucModuleNotInitialized;
static int DAT_005bd454 = 204;
static int DAT_005bd458 = TRUE;
extern HWND DAT_005cf964;
char DAT_007825c0[64];
char DAT_00782600[64];

int FUN_00441d70(char *String, float x, float y, float z, unsigned int ulTextColor);

unsigned char g_ucErmNbOfModule = 0;
void (*p_fn_ExitAppliCallBack)(void) = NULL;

void Erm_fn_vSetCallBackForExit(void (*_p_fn_ExitAppliCallBack)(void))
{
    p_fn_ExitAppliCallBack = _p_fn_ExitAppliCallBack;
}

unsigned char Erm_fn_ucInitErrMsg(void)
{
    unsigned char ucI;

    if (g_ucErmNbOfModule == 0)
    {

        for (ucI = 0; ucI < C_ucErmNbOfErrorChannel; ucI++)
        {
            g_stErmTheLastErrorInfo[ucI].uwLastErr   = C_uwErmNoErr;
            g_stErmTheLastErrorInfo[ucI].ulChannelId = C_ucErmDefaultChannel;
        }
    }

    return (g_ucErmNbOfModule++);
}

unsigned short Erm_fn_uwCheckError(unsigned char ucModuleId, unsigned long ulChannelId)
{
    unsigned char ucI;
    for (ucI = 0;
         (  ucI < C_ucErmNbOfErrorChannel) &&
            (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr) &&
            (g_stErmTheLastErrorInfo[ucI].ulChannelId != ulChannelId);
         ucI++) {};

    if (ucI >= C_ucErmNbOfErrorChannel)
        return C_uwErmNoErr;
    else
    {
        if ((g_stErmTheLastErrorInfo[ucI].ulChannelId == ulChannelId) &&
            (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr) &&
            (g_stErmTheLastErrorInfo[ucI].ucLastFailedModuleId != ucModuleId))
        {
            char szTxt[C_ucSizeOfErrTxt];

            Erm_M_CheckLenOfTxt(szTxt);
            Erm_fn_v_PrintErrMsg(szTxt, "");
            Erm_M_PrintInfoWindow(szTxt, "");
        }
        return g_stErmTheLastErrorInfo[ucI].uwLastErr;
    }
}

struct tdstLastErrorInfo_ *Erm_fn_p_stFindstMyLastErrorInfo(unsigned long ulChannelId)
{
    unsigned char ucI;
    for (ucI = 0;
         (  ucI < C_ucErmNbOfErrorChannel) &&
            (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr) &&
            (g_stErmTheLastErrorInfo[ucI].ulChannelId != ulChannelId);
         ucI++) {};

    if (ucI >= C_ucErmNbOfErrorChannel)
    {

        return NULL;
    }
    else
    {

        return g_stErmTheLastErrorInfo + ucI;
    }
}

void Erm_fn_ClearLastError(unsigned int ulChannelId)
{
    unsigned char ucI;
    unsigned char ucJ;

    for (ucI = 0; ucI < 3 && g_stErmTheLastErrorInfo[ucI].uwLastErr != 0 && g_stErmTheLastErrorInfo[ucI].ulChannelId != ulChannelId; ucI++)
        ;

    if (ucI < 3 && g_stErmTheLastErrorInfo[ucI].uwLastErr != 0)
    {
        g_stErmTheLastErrorInfo[ucI].uwLastErr = 0;
        g_stErmTheLastErrorInfo[ucI].ulChannelId = 0;
        Erm_fn_v_PrintErrMsg("Explicit request for clear of the last error", "");
        ucJ = ucI + 1;
        if (ucJ < 3 && g_stErmTheLastErrorInfo[ucJ].uwLastErr != 0)
        {
            for (; ucJ < 3 && g_stErmTheLastErrorInfo[ucJ].uwLastErr != 0; ucJ++)
            {
                g_stErmTheLastErrorInfo[ucJ - 1] = g_stErmTheLastErrorInfo[ucJ];
                g_stErmTheLastErrorInfo[ucJ].uwLastErr = 0;
                g_stErmTheLastErrorInfo[ucJ].ulChannelId = 0;
            }
        }
    }
    else
    {
        Erm_fn_v_PrintErrMsg("Explicit request for clear of the last error.\n But there is no error !", "");
    }
}

void Erm_fn_v_UpdateLastError(unsigned short uwStartOfWarningsId, unsigned char ucModuleId,
                              unsigned int ulChannelId, unsigned short uwErrNum,
                              int lDebugData, unsigned char ucOpenInfoWindow,
                              unsigned char ucStopForDebug, char *szPersonalMsg)
{
    struct tdstLastErrorInfo_ *p_stMyLastErrorInfo;

    Erm_M_PrintSeparationBegin();
    p_stMyLastErrorInfo = Erm_M_p_stFindstMyLastErrorInfo(ulChannelId);
    if (p_stMyLastErrorInfo == NULL)
    {
        Erm_fn_v_PrintErrMsg("Error in the Erm:", "There is no more Channel error to raise the new error.\nPerhaps the constant C_ucErmNbOfErrorChannel is too low.");
        Erm_M_PrintInfoWindow("Error in the Erm:", "There is no more Channel error to raise the new error.\nPerhaps the constant C_ucErmNbOfErrorChannel is too low.");
        Erm_M_Error_Exit();
    }
    else
    {
        if ((*p_stMyLastErrorInfo).uwLastErr != C_uwErmNoErr)
        {
            Erm_fn_v_PrintErrMsg("Strange!\nThe last error was never treated", "");
            Erm_M_PrintInfoWindow("Strange!\tThe last error was never treated\n\nThe last error was:", Erm_M_szGetLastErrorString(*p_stMyLastErrorInfo));
        }
        Erm_M_AffectLastErrorInfo((*p_stMyLastErrorInfo), ModuleName, uwErrNum, ulChannelId, lDebugData, ucModuleId, p_cFileName, uwLineNumber);
        if ((*p_stMyLastErrorInfo).uwLastErr < uwStartOfWarningsId)
        {

            if (szPersonalMsg == NULL)
            {
                Erm_fn_v_PrintErrMsg("Fatale error: ", Erm_M_szGetLastErrorString((*p_stMyLastErrorInfo)));
                Erm_M_PrintInfoWindow("Fatale error: ", Erm_M_szGetLastErrorString((*p_stMyLastErrorInfo)));
            }
            else
            {
                Erm_fn_v_PrintErrMsgWithPersonalMsg("\nFatale error: ", Erm_M_szGetLastErrorString((*p_stMyLastErrorInfo)), szPersonalMsg);
                Erm_M_PrintInfoWindowWithPersonalMsg("Fatale error: ", Erm_M_szGetLastErrorString((*p_stMyLastErrorInfo)), szPersonalMsg);
            }
            Erm_M_Error_Exit();
        }
        else
        {

            if (szPersonalMsg == NULL)
            {
                Erm_fn_v_PrintErrMsg("Warning error: ", Erm_M_szGetLastErrorString((*p_stMyLastErrorInfo)));
            }
            else
            {
                Erm_fn_v_PrintErrMsgWithPersonalMsg("Warning error: ", Erm_M_szGetLastErrorString((*p_stMyLastErrorInfo)), szPersonalMsg);
            }
        }
    }
    Erm_M_PrintSeparationEnd();
}

void FUN_0043e4f0(void)
{
    if (DAT_005bd458)
    {
        DAT_005bd454 += 5;
        if (DAT_005bd454 > 244)
            DAT_005bd458 = FALSE;
    }
    else
    {
        DAT_005bd454 -= 5;
        if (DAT_005bd454 < 164)
            DAT_005bd458 = TRUE;
    }
}

int Erm_fn_iMessageBox(char *_szText, char *_szTitle, unsigned int _uiStyle)
{
    char szText[100];

    FUN_0046fe20(1, 1, 0);
    if (FUN_00441d70(_szText, 100.0f, 200.0f, 0.0f, 0xFFFFFFFF))
    {
        if (_uiStyle & MB_RETRYCANCEL)
        {
            FUN_00441d70(DAT_007825c0, 100.0f, 280.0f, 0.0f, 0xFFFFFFFF);
            FUN_0043e4f0();
            sprintf(szText, "\\jc\\z%d:%s", DAT_005bd454, DAT_00782600);
            FUN_00441d70(szText, 180.0f, 360.0f, 0.0f, 0xFFFFFFFF);
            FUN_0046fed0();
            IPT_fn_vReadInput(0);
            return (GetAsyncKeyState(VK_ESCAPE) & 0x8000) ? IDCANCEL : IDOK;
        }
        return IDOK;
    }
    return MessageBox(DAT_005cf964, _szText, _szTitle, _uiStyle | MB_SETFOREGROUND);
}

void FUN_0043e620(int _lValue)
{
    DAT_005d2640 = _lValue;
}
