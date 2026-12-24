#include <windows.h>
#include <stdlib.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "GLI.h"
#include "GMT.h"
#include "IPT.h"
#include "MMG.h"
#include "RM3.h"
#include "SPO.h"

HINSTANCE GAM_PC_g_hInstance;
HWND g_hWnd;
HANDLE DAT_0077d4c8;
HANDLE GAM_PC_g_hSemDraw;
char GAM_g_szCmdLine[256];
char GAM_PC_g_szWindowTitle[256];
char GAM_PC_g_szPauseTitle[256];
char GAM_PC_g_szRestoreTitle[256];
char DAT_0077d5e0[256];
unsigned char GAM_PC_g_bClipCursor;
HBITMAP DAT_005cf968;
int DAT_0077d0ac;
extern int DAT_0077d0a8;
extern int DAT_0077d0b0;
extern int DAT_0077d0b4;
extern int DAT_005d2680;

void FUN_00401100(void);
int FUN_0047bae0(void);
int FUN_0047baf0(void);
int FUN_0047bb00(void);
int FUN_00485bd0(void);
void FUN_0040a1b0(void);
void FUN_0040a1e0(void);
void FUN_00442c20(void);
void FUN_00442c50(void);
void FUN_00442f70(long _lViewport);
void FUN_00443120(long _lViewport);
void FUN_00470f20(void);
void FUN_004725a0(void);
void FUN_00470410(void);
void FUN_00470350(void);
void FUN_00470be0(void);
void FUN_00470db0(void);
void FUN_00472150(void);
void FUN_00471760(void);
void FUN_0051a900(short _hDevice);
void FUN_005038e0(void);
void FUN_00503710(void);
void FUN_00446fc0(void);
unsigned char fn_eGetEngineMode(void);
void SHW_fn_vInitShadow(short _hDevice, short _hViewport);
void VIG_fn_vFreeVignette(void);
void VIG_fn_vRefreshActualVignette(void);
void GLI_fn_vCloseBigFileTextures(void);
int GLD_bCreateViewport(short _hDevice, struct GLD_tdstViewportAttributes_ *_p_stAttrib, short *_p_hViewport);
int GLD_bCreateDevice(struct GLD_tdstDeviceAttributes_ *_p_stAttrib, short *_p_hDevice);

HWND GAM_fn_hGetWindowHandle(void);
void FUN_00402470(HWND hWnd);

void fn_v_EngMain_EmptyFunction__Fv(void)
{
}

short fn_hGetGLDDevice(unsigned long _ulValue)
{
    return g_h_AllCm_MainDisplayDevice;
}

HANDLE FUN_00401280(void)
{
    return DAT_0077d4c8;
}

char *GAM_PC_fn_szGetCmdLine(void)
{
    return GAM_g_szCmdLine;
}

void FUN_004012a0(unsigned int _ulWidth, unsigned int _ulHeight)
{
    g_ulWidth = _ulWidth;
    g_ulHeigh = _ulHeight;
}

unsigned int GAM_PC_fn_ulGetDisplayWidth(void)
{
    return g_ulWidth;
}

unsigned int GAM_PC_fn_ulGetDisplayHeight(void)
{
    return g_ulHeigh;
}

int FUN_004012e0(void)
{
    if (DAT_0077d0b0 && DAT_0077d0b4)
        return 1;
    return 0;
}

HWND FUN_00401300(void)
{
    return GAM_fn_hGetWindowHandle();
}

void FUN_00401310(void)
{
    GAM_PC_g_bClipCursor = 1;
}

void FUN_00401320(void)
{
    RECT stWindow;
    RECT stClient;
    RECT stClip;

    if (GAM_PC_g_bClipCursor)
    {
        GetWindowRect(FUN_00401300(), &stWindow);
        GetClientRect(FUN_00401300(), &stClient);
        stClip.left = stWindow.left + 5;
        stClip.top = stWindow.bottom - stClient.bottom;
        stClip.right = stClip.left + stClient.right - 5;
        stClip.bottom = stClip.top + stClient.bottom - 5;
        ClipCursor(&stClip);
        ShowCursor(FALSE);
    }
}

void FUN_004013a0(void)
{
    SetCursor(LoadCursor(NULL, IDC_ARROW));
    ClipCursor(NULL);
    ShowCursor(TRUE);
}

void fn_vInitSoundStruct(unsigned long *p_aContext)
{
    p_aContext[0] = (unsigned long)GAM_PC_g_hInstance;
    p_aContext[1] = (unsigned long)g_hWnd;
    p_aContext[2] = 0;
}

void *fn_hGetDrawSemaphore(void)
{
    return GAM_PC_g_hSemDraw;
}

HINSTANCE GAM_PC_fn_hGetAppInstance(void)
{
    return GAM_PC_g_hInstance;
}

HWND GAM_fn_hGetWindowHandle(void)
{
    return g_hWnd;
}

int FUN_00401420(int _iReason)
{
    HWND hWnd;

    if (DAT_0077d0b4)
    {
        FUN_00470f20();
        p_fn_v_EngMain_Engine = (int)FUN_00401100;
        p_fn_v_EngMain_ReadInput = (int)fn_v_EngMain_EmptyFunction__Fv;
        IPT_fn_vResetInputEntry();
        IPT_fn_vDesactivateAllEntryElements();
        hWnd = g_hWnd;
        DAT_0077d0ac = DAT_0077d0a8;
        g_stEngineStructure.eInputMode = 1;
        if (hWnd != NULL)
        {
            SetWindowText(hWnd, GAM_PC_g_szPauseTitle);
            UpdateWindow(hWnd);
        }
        FUN_00442c20();
        FUN_0040a1b0();
        FUN_004013a0();
    }
    return 0;
}

int FUN_00401490(int _iReason)
{
    HWND hWnd;

    if (!DAT_0077d0b4 && (hWnd = g_hWnd) != NULL)
    {
        SetWindowText(hWnd, GAM_PC_g_szRestoreTitle);
        UpdateWindow(hWnd);
        SetForegroundWindow(hWnd);
        if (p_fn_v_EngMain_Engine == (int)FUN_00401100)
            p_fn_v_EngMain_Engine = (int)FUN_00446fc0;
        if (p_fn_v_EngMain_ReadInput == (int)fn_v_EngMain_EmptyFunction__Fv)
        {
            p_fn_v_EngMain_ReadInput = (int)fn_vEngineReadInput;
            IPT_fn_vActivateAllEntryElements();
        }
        if (FUN_0047bae0())
        {
            if (WaitForSingleObject(GAM_PC_g_hSemDraw, 500) == WAIT_TIMEOUT)
                return 0;
            FUN_004725a0();
            if (!DAT_005d2680)
                FUN_00470410();
            FUN_0051a900(g_stEngineStructure.hGLDDevice);
            FUN_005038e0();
            FUN_00503710();
            VIG_fn_vFreeVignette();
            FUN_00472150();
            FUN_00470db0();
            GAM_fn_vSetEngineInFixMode();
            FUN_00470be0();
            GAM_fn_vSetEngineInLevelMode();
            FUN_00402470(hWnd);
            SHW_fn_vInitShadow(g_stEngineStructure.hGLDDevice, 0);
            if (!DAT_005d2680)
            {
                FUN_00442f70(0);
                FUN_00443120(0);
                FUN_00442f70(1);
                FUN_00443120(1);
                FUN_00470350();
            }
            if (DAT_005d2680)
                GAM_fn_vSetEngineInFixMode();
            FUN_00471760();
            switch (fn_eGetEngineMode())
            {
            case 1:
            case 3:
            case 5:
                VIG_fn_vRefreshActualVignette();
                break;
            }
            GLI_fn_vCloseBigFileTextures();
            ReleaseSemaphore(GAM_PC_g_hSemDraw, 1, NULL);
        }
        g_stEngineStructure.eInputMode = 0;
        SetWindowText(hWnd, GAM_PC_g_szWindowTitle);
        UpdateWindow(hWnd);
        SetForegroundWindow(hWnd);
        FUN_00442c50();
        FUN_0040a1e0();
        FUN_00401320();
    }
    return 0;
}

BOOL fn_bCreateMainDisplayScreen(void)
{
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    struct GLD_tdstViewportAttributes_ stVpAttrib;
    RECT rect;

    if (!FUN_00485bd0())
        exit(-1);
    if (!FUN_00485bd0())
        exit(-1);

    FUN_004012a0(FUN_0047baf0(), FUN_0047bb00());
    GetClientRect(g_hWnd, &rect);

    stDevAttrib.bFullScreen = 1;
    stDevAttrib.dwFullScreenModeX = GAM_PC_fn_ulGetDisplayWidth();
    stDevAttrib.dwFullScreenModeY = GAM_PC_fn_ulGetDisplayHeight();
    stDevAttrib.dwFullScreenModeBpp = 16;
    stDevAttrib.hFullScreenModeWnd = (int)g_hWnd;
    stDevAttrib.hNormalModeWnd = (int)g_hWnd;
    stDevAttrib.uiTypeDriver = 10;

    if (GLD_bCreateDevice(&stDevAttrib, &g_h_AllCm_MainDisplayDevice))
    {
        stVpAttrib.dwClipRightInPerMille = 1000;
        stVpAttrib.dwClipBottomInPerMille = 1000;
        stVpAttrib.dwClipLeftInPerMille = 0;
        stVpAttrib.dwClipTopInPerMille = 0;
        stVpAttrib.dwWidthInPercent = 100;
        stVpAttrib.dwHeightInPercent = 100;
        stVpAttrib.iOffsetPosX = 0;
        stVpAttrib.iOffsetPosY = 0;

        if (GLD_bCreateViewport(g_h_AllCm_MainDisplayDevice, &stVpAttrib, &g_h_AllCm_MainDisplayViewPort)
            && GLD_bGiveSpecificAttributesToViewport(g_h_AllCm_MainDisplayDevice, g_h_AllCm_MainDisplayViewPort, &g_st_AllCm_Attributes3D))
        {
            if (g_st_AllCm_Attributes3D.p_stCam != 0)
                GLI_xAdjustCameraToViewport(g_h_AllCm_MainDisplayDevice, g_h_AllCm_MainDisplayViewPort, (struct GLI_tdstCamera_*)g_st_AllCm_Attributes3D.p_stCam);
            return 1;
        }
    }
    return 0;
}

HBITMAP FUN_00402450(HWND hWnd)
{
    if (DAT_005cf968 == NULL)
        DAT_005cf968 = LoadBitmap(GAM_PC_g_hInstance, MAKEINTRESOURCE(129));
    return DAT_005cf968;
}

void FUN_00402470(HWND hWnd)
{
    PAINTSTRUCT stPaint;
    BITMAP stBitmap;
    RECT stRect;
    HDC hDC;
    HDC hMemDC;
    HGDIOBJ hOldBitmap;

    hDC = BeginPaint(hWnd, &stPaint);
    hMemDC = CreateCompatibleDC(NULL);
    hOldBitmap = SelectObject(hMemDC, DAT_005cf968);
    GetObject(DAT_005cf968, sizeof(BITMAP), &stBitmap);
    stRect.left = 0;
    stRect.right = FUN_0047baf0();
    stRect.top = 0;
    stRect.bottom = FUN_0047bb00();
    BitBlt(hDC, FUN_0047baf0() / 2 - 160, FUN_0047bb00() / 2 - 120, stBitmap.bmWidth, stBitmap.bmHeight, hMemDC, 0, 0, SRCCOPY);
    SetTextColor(hDC, RGB(255, 0, 0));
    DrawText(hDC, DAT_0077d5e0, -1, &stRect, DT_CENTER);
    SelectObject(hMemDC, hOldBitmap);
    DeleteDC(hMemDC);
    EndPaint(hWnd, &stPaint);
}

void FUN_00402560(void)
{
    MSG stMsg;
    BOOL bMessage;

    bMessage = PeekMessage(&stMsg, NULL, 0, 0, PM_REMOVE);
    while (bMessage)
    {
        TranslateMessage(&stMsg);
        DispatchMessage(&stMsg);
        bMessage = PeekMessage(&stMsg, NULL, 0, 0, PM_REMOVE);
        if (!DAT_0077d0b0 && !DAT_0077d0b4)
            Sleep(0);
    }
}
