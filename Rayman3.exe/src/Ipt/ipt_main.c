
#define __ERROR_STRINGS__
#define D_IPT_Input_VariableDefine
#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "HMU.h"
#include "INO.h"
#include "INO/Keyboard.h"
#include "INO/Specif/dinput.h"
#include "IPT.h"
#include "IPT/ErrIPT.h"
#include "LDR/Specif/u_memory.h"
#include "cdapfn.h"

#include "RM3.h"
#include "ERM.h"

struct stDevice* __cdecl INO_PC_hCreateMouseDevice(unsigned short uwHistoricSize);
short __cdecl INO_PC_wInitMouseState(struct stDevice *pDevice, short hDev);
extern int IPT_PC_g_bMouseEnabled;

char *IPT_g_p_szValidKeyForChat = " ,.;:?/-+&!";
struct IPT_tdstConvertValue_ IPT_g_ConvertAZERTYtoQWERTY[] =
{
    { 16, 30 }, { 17, 44 }, { 30, 16 }, { 39, 51 }, { 44, 17 }, { 50, 39 }, { 51, 50 },
    { -1, -1 }
};
struct IPT_tdstScriptValue_ IPT_g_hScriptKeyValue[] =
{
    { "²", C_ucKey_SQUARE },
    { "1", C_ucKey_1 },
    { "2", C_ucKey_2 },
    { "3", C_ucKey_3 },
    { "4", C_ucKey_4 },
    { "5", C_ucKey_5 },
    { "6", C_ucKey_6 },
    { "7", C_ucKey_7 },
    { "8", C_ucKey_8 },
    { "9", C_ucKey_9 },
    { "0", C_ucKey_0 },
    { ")", C_ucKey_END_BRACET },
    { "=", C_ucKey_EQUAL },
    { "A", C_ucKey_A },
    { "Z", C_ucKey_Z },
    { "E", C_ucKey_E },
    { "R", C_ucKey_R },
    { "T", C_ucKey_T },
    { "Y", C_ucKey_Y },
    { "U", C_ucKey_U },
    { "I", C_ucKey_I },
    { "O", C_ucKey_O },
    { "P", C_ucKey_P },
    { "^", C_ucKey_EXP },
    { "$", C_ucKey_DOLLAR },
    { "Q", C_ucKey_Q },
    { "S", C_ucKey_S },
    { "D", C_ucKey_D },
    { "F", C_ucKey_F },
    { "G", C_ucKey_G },
    { "H", C_ucKey_H },
    { "J", C_ucKey_J },
    { "K", C_ucKey_K },
    { "L", C_ucKey_L },
    { "M", C_ucKey_M },
    { "%", C_ucKey_PERCENT },
    { "*", C_ucKey_MUL },
    { "<", C_ucKey_INF },
    { "W", C_ucKey_W },
    { "X", C_ucKey_X },
    { "C", C_ucKey_C },
    { "V", C_ucKey_V },
    { "B", C_ucKey_B },
    { "N", C_ucKey_N },
    { ",", C_ucKey_VIRG },
    { ";", C_ucKey_PVIRG },
    { ":", C_ucKey_PP },
    { "!", C_ucKey_NOT },
    { "F1", C_ucKey_F1 },
    { "F2", C_ucKey_F2 },
    { "F3", C_ucKey_F3 },
    { "F4", C_ucKey_F4 },
    { "F5", C_ucKey_F5 },
    { "F6", C_ucKey_F6 },
    { "F7", C_ucKey_F7 },
    { "F8", C_ucKey_F8 },
    { "F9", C_ucKey_F9 },
    { "F10", C_ucKey_F10 },
    { "F11", C_ucKey_F11 },
    { "F12", C_ucKey_F12 },
    { "PrintScreen", C_ucKey_SYSTEM },
    { "Scroll", C_ucKey_SCROLL },
    { "Pause", C_ucKey_PAUSE },
    { " ", C_ucKey_SPACE },
    { "Esc", C_ucKey_ESC },
    { "Tab", C_ucKey_TAB },
    { "Caps", C_ucKey_CAPSLOCK },
    { "LeftShift", C_ucKey_LSHIFT },
    { "RightShift", C_ucKey_RSHIFT },
    { "LeftCtrl", C_ucKey_LCTRL },
    { "RightCtrl", C_ucKey_RCTRL },
    { "LeftAlt", C_ucKey_LALT },
    { "RightAlt", C_ucKey_RALT },
    { "Enter", C_ucKey_ENTER },
    { "Back", C_ucKey_BACK },
    { "Ins", C_ucKey_INS },
    { "Del", C_ucKey_DEL },
    { "Home", C_ucKey_HOME },
    { "End", C_ucKey_END },
    { "Prior", C_ucKey_PRIOR },
    { "Next", C_ucKey_NEXT },
    { "Up", C_ucKey_UP },
    { "Down", C_ucKey_DOWN },
    { "Left", C_ucKey_LEFT },
    { "Right", C_ucKey_RIGHT },
    { "VerrNum", C_ucKey_NUMLOCK },
    { "Pad/", C_ucKey_PAD_DIV },
    { "Pad*", C_ucKey_PAD_MUL },
    { "Pad-", C_ucKey_PAD_SUB },
    { "Pad+", C_ucKey_PAD_ADD },
    { "Pad.", C_ucKey_PAD_POINT },
    { "Pad0", C_ucKey_PAD_0 },
    { "Pad1", C_ucKey_PAD_1 },
    { "Pad2", C_ucKey_PAD_2 },
    { "Pad3", C_ucKey_PAD_3 },
    { "Pad4", C_ucKey_PAD_4 },
    { "Pad5", C_ucKey_PAD_5 },
    { "Pad6", C_ucKey_PAD_6 },
    { "Pad7", C_ucKey_PAD_7 },
    { "Pad8", C_ucKey_PAD_8 },
    { "Pad9", C_ucKey_PAD_9 },
    { "PadEnter", C_ucKey_PAD_ENTER },
    { "--Last--", -1 },
};
struct IPT_tdstScriptValue_ IPT_g_hScriptPadValue[61] =
{
    { "PadUp", IPT_E_PadUp },
    { "PadDown", IPT_E_PadDown },
    { "PadLeft", IPT_E_PadLeft },
    { "PadRight", IPT_E_PadRight },
    { "PadXValue", IPT_E_JoyXValue },
    { "PadYValue", IPT_E_JoyYValue },
    { "PadZValue", IPT_E_JoyZValue },
    { "PadRValue", IPT_E_JoyRValue },
    { "PadUValue", IPT_E_JoyUValue },
    { "PadVValue", IPT_E_JoyVValue },
    { "PadS0Value", IPT_E_JoyS0Value },
    { "PadS1Value", IPT_E_JoyS1Value },
    { "PadButton0", IPT_E_PadButton0 },
    { "PadButton1", IPT_E_PadButton1 },
    { "PadButton2", IPT_E_PadButton2 },
    { "PadButton3", IPT_E_PadButton3 },
    { "PadButton4", IPT_E_PadButton4 },
    { "PadButton5", IPT_E_PadButton5 },
    { "PadButton6", IPT_E_PadButton6 },
    { "PadButton7", IPT_E_PadButton7 },
    { "PadButton8", IPT_E_PadButton8 },
    { "PadButton9", IPT_E_PadButton9 },
    { "PadButton10", IPT_E_PadButton10 },
    { "PadButton11", IPT_E_PadButton11 },
    { "PadButton12", IPT_E_PadButton12 },
    { "PadButton13", IPT_E_PadButton13 },
    { "PadButton14", IPT_E_PadButton14 },
    { "PadButton15", IPT_E_PadButton15 },
    { "PadButton16", IPT_E_PadButton16 },
    { "PadButton17", IPT_E_PadButton17 },
    { "PadButton18", IPT_E_PadButton18 },
    { "PadButton19", IPT_E_PadButton19 },
    { "PadButton20", IPT_E_PadButton20 },
    { "PadButton21", IPT_E_PadButton21 },
    { "PadButton22", IPT_E_PadButton22 },
    { "PadButton23", IPT_E_PadButton23 },
    { "PadButton24", IPT_E_PadButton24 },
    { "PadButton25", IPT_E_PadButton25 },
    { "PadButton26", IPT_E_PadButton26 },
    { "PadButton27", IPT_E_PadButton27 },
    { "PadButton28", IPT_E_PadButton28 },
    { "PadButton29", IPT_E_PadButton29 },
    { "PadButton30", IPT_E_PadButton30 },
    { "PadButton31", IPT_E_PadButton31 },
    { "JoyButton0", IPT_E_JoyButton0 },
    { "JoyButton1", IPT_E_JoyButton1 },
    { "JoyButton2", IPT_E_JoyButton2 },
    { "JoyButton3", IPT_E_JoyButton3 },
    { "JoyButton4", IPT_E_JoyButton4 },
    { "JoyButton5", IPT_E_JoyButton5 },
    { "JoyButton6", IPT_E_JoyButton6 },
    { "JoyButton7", IPT_E_JoyButton7 },
    { "JoyButton8", IPT_E_JoyButton8 },
    { "JoyButton9", IPT_E_JoyButton9 },
    { "JoyButton10", IPT_E_JoyButton10 },
    { "JoyButton11", IPT_E_JoyButton11 },
    { "JoyButton12", IPT_E_JoyButton12 },
    { "JoyButton13", IPT_E_JoyButton13 },
    { "JoyButton14", IPT_E_JoyButton14 },
    { "JoyButton15", IPT_E_JoyButton15 },
    { "JoyButton16", IPT_E_JoyButton16 },
};
unsigned int IPT_g_ulPadAndJoyButtonFlag[16] = { 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768 };
unsigned char (*IPT_p_fn_bIsKeyWordValid[IPT_E_NumberOfKeyWord & 0x00ff])(struct IPT_tdstKeyWordElement_*) =
{
    NULL,
    IPT_fn_bIsKeyWordValid_And,
    IPT_fn_bIsKeyWordValid_Or,
    IPT_fn_bIsKeyWordValid_Not,
    IPT_fn_bIsKeyWordValid_KeyJustPressed,
    IPT_fn_bIsKeyWordValid_KeyJustReleased,
    IPT_fn_bIsKeyWordValid_KeyPressed,
    IPT_fn_bIsKeyWordValid_KeyReleased,
    IPT_fn_bIsKeyWordValid_ActionJustValidated,
    IPT_fn_bIsKeyWordValid_ActionJustInvalidated,
    IPT_fn_bIsKeyWordValid_ActionValidated,
    IPT_fn_bIsKeyWordValid_ActionInvalidated,
    IPT_fn_bIsKeyWordValid_PadJustPressed,
    IPT_fn_bIsKeyWordValid_PadJustReleased,
    IPT_fn_bIsKeyWordValid_PadPressed,
    IPT_fn_bIsKeyWordValid_PadReleased,
    IPT_fn_bIsKeyWordValid_JoystickAxeValue,
    IPT_fn_bIsKeyWordValid_JoystickAngularValue,
    IPT_fn_bIsKeyWordValid_JoystickTrueNormValue,
    IPT_fn_bIsKeyWordValid_JoystickCorrectedNormValue,
    IPT_fn_bIsKeyWordValid_JoystickJustPressed,
    IPT_fn_bIsKeyWordValid_JoystickJustReleased,
    IPT_fn_bIsKeyWordValid_JoystickPressed,
    IPT_fn_bIsKeyWordValid_JoystickReleased,
    IPT_fn_bIsKeyWordValid_JoystickOrPadJustPressed,
    IPT_fn_bIsKeyWordValid_JoystickOrPadJustReleased,
    IPT_fn_bIsKeyWordValid_JoystickOrPadPressed,
    IPT_fn_bIsKeyWordValid_JoystickOrPadReleased,
    IPT_fn_bIsKeyWordValid_MouseAxeValue,
    IPT_fn_bIsKeyWordValid_MouseAxePosition,
    IPT_fn_bIsKeyWordValid_MouseJustPressed,
    IPT_fn_bIsKeyWordValid_MouseJustReleased,
    IPT_fn_bIsKeyWordValid_MousePressed,
    IPT_fn_bIsKeyWordValid_Sequence,
    IPT_fn_bIsKeyWordValid_SequenceKey,
    IPT_fn_bIsKeyWordValid_SequenceKeyEnd,
    IPT_fn_bIsKeyWordValid_SequencePad,
    IPT_fn_bIsKeyWordValid_SequencePadEnd
};
unsigned char IPT_g_bInputEnabled = 1;
char* IPT_g_p_szValidKey = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

CDAPFN_DECLARE_GLOBAL(IPT_fn_vResetInputEntry);
void IPT_fn_vResetInputEntry(void);
CDAPFN_DEFINE_RECORDS(IPT_fn_vResetInputEntry);

void __cdecl IPT_fn_vCreateMouseDevice(long _lParam);

struct IPT_tdstKeyAndPadDefine_* IPT_gd_hKeyAndPadDefine;

void __cdecl IPT_fn_vFirstInitInput(void)
{
#line 42 ".\\IPT_Main.c"
    Erm_M_InitErrMsg(IPT);
}

void __cdecl IPT_fn_vInitInput(short sHistoricSize, HINSTANCE hInstance, HWND hWindow, long lParam)
{
    struct stDevice* hDevice;
    long          i;
    long          j;

    IPT_fn_vInitCommandLines();


    IPT_g_hInputStructure.sEventHistoricSize = sHistoricSize;
    IPT_g_hInputStructure.hEventHistoric = (struct IPT_tdstHistoricElement_*)HMU_fn_p_vMalloc(sHistoricSize * sizeof(struct IPT_tdstHistoricElement_), 0);
    memset(IPT_g_hInputStructure.hEventHistoric, 0, sHistoricSize * sizeof(struct IPT_tdstHistoricElement_));

    memset(IPT_g_hInputStructure.p_ucKeyboardCounter, 0, sizeof(IPT_g_hInputStructure.p_ucKeyboardCounter));
    memset(IPT_g_hInputStructure.a_stDevice, 0, sizeof(IPT_g_hInputStructure.a_stDevice));
    memset(IPT_g_hInputStructure.p_ucMouseButtonsCounter, 0, sizeof(IPT_g_hInputStructure.p_ucMouseButtonsCounter));
    IPT_g_hInputStructure.ucOnePadActivate = 0;

    if (INO_fn_wInit(hInstance, hWindow))
    {
        hDevice = INO_fn_hCreateDevice(INO_C_uwKeyboard, 2);
        if (hDevice != NULL)
        {
            IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle = hDevice;
            IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].ucValideAndActiveDevice = IPT_C_ValideDevice;
            IPT_g_hInputStructure.ucKeyboardType = (unsigned char)(INO_PC_M_pKeyboardCaps(hDevice)->wIsAzerty ? 1 : 2);
        }
        IPT_g_hInputStructure.ucOnePadActivate = IPT_C_ValideDevice;
        for (i = 0; i < INO_fn_wGetNbDevices(INO_C_uwJoystick); i++)
        {
            hDevice = INO_fn_hCreateDevice(INO_C_uwJoystick, 2);
            if (hDevice != NULL)
            {
                if (INO_M_bIsConnected(hDevice))
                {
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hDeviceHandle = hDevice;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].ucValideAndActiveDevice = IPT_C_ValideDevice;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXmin = -50;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXmax = 50;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYmin = -50;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYmax = 50;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXcenter = 0;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYcenter = 0;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickAxeX = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickAxeY = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyUp = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyDown = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyLeft = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyRight = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeySpeedUp = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].bCancelKeyboardInertia = 0;
                    for (j = 0; j < 16; j++)
                    {
                        IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickButtons[j] = 0;
                        IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyButtons[j] = 0;
                    }
                }
                else
                    INO_fn_wReleaseDevice(hDevice);
            }
        }
        IPT_fn_vCreateMouseDevice(lParam);
    }
}

struct stDevice* __cdecl FUN_005050c0(long i, long bKeepMapping)
{
    struct stDevice* hDevice;
    long          j;

    hDevice = INO_fn_hCreateDevice(INO_C_uwJoystick, 2);
    if (hDevice != NULL)
    {
        if (INO_M_bIsConnected(hDevice))
        {
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hDeviceHandle = hDevice;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].ucValideAndActiveDevice = IPT_C_ActivateDevice;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXmin = -50;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXmax = 50;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYmin = -50;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYmax = 50;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXcenter = 0;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYcenter = 0;
            if (!bKeepMapping)
            {
                IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickAxeX = NULL;
                IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickAxeY = NULL;
            }
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyUp = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyDown = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyLeft = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyRight = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeySpeedUp = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].bCancelKeyboardInertia = 0;
            if (!bKeepMapping)
            {
                for (j = 0; j < 16; j++)
                {
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickButtons[j] = 0;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyButtons[j] = 0;
                }
            }
            IPT_g_hInputStructure.ucOnePadActivate = IPT_C_ActivateDevice;
        }
        else
            INO_fn_wReleaseDevice(hDevice);
    }
    return hDevice;
}

void __cdecl FUN_005051a0(HINSTANCE hInstance, HWND hWindow, long lParam)
{
    struct stDevice* hDevice;
    long          i;

    if (INO_fn_wInit(hInstance, hWindow))
    {
        hDevice = INO_fn_hCreateDevice(INO_C_uwKeyboard, 2);
        if (hDevice != NULL)
        {
            IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle = hDevice;
            IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].ucValideAndActiveDevice = IPT_C_ActivateDevice;
            IPT_g_hInputStructure.ucKeyboardType = (unsigned char)(INO_PC_M_pKeyboardCaps(hDevice)->wIsAzerty ? 1 : 2);
        }
        IPT_g_hInputStructure.ucOnePadActivate = IPT_C_ValideDevice;
        for (i = 0; i < IPT_E_MouseDeviceEvent; i++)
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].ucValideAndActiveDevice = 0;
        for (i = 0; i < INO_fn_wGetNbDevices(INO_C_uwJoystick); i++)
            FUN_005050c0(i, FALSE);
        IPT_PC_g_bMouseEnabled = 1;
        IPT_fn_vCreateMouseDevice(lParam);
    }
}

void __cdecl IPT_fn_vCreateMouseDevice(long _lParam)
{
    struct stDevice* hDevice;

    if (IPT_PC_g_bMouseEnabled != 0 && IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle == (void *)0)
    {
        hDevice = INO_PC_hCreateMouseDevice(2);
        if (hDevice != (struct stDevice*)0 && INO_M_bIsConnected(hDevice))
        {
            IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle = hDevice;
            IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice = IPT_C_ActivateDevice;
            ((struct INO_PC_tdstMouseState_ *)hDevice->m_p_stState)->p_fnInitMouseState = INO_PC_wInitMouseState;
            ((struct INO_PC_tdstMouseState_ *)hDevice->m_p_stState)->p_fnInitMouseState(hDevice, (short)_lParam);
        }
    }
}

void IPT_fn_vDesinitInput(void)
{
    int i;
    IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices();
    for (i = 0; i < IPT_E_NumberOfDeviceEvent; i++)
        INO_fn_wInvalidateHandle(&IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
    INO_fn_vRelease();
}

void IPT_fn_vDesinitInputWhenLoadSnapshot()
{
    IPT_fn_vDesinitInput();
}

void FUN_005052e0(struct IPT_tdstPadReadingOutput_* p_stPadReadingOutput)
{
    p_stPadReadingOutput->wHorizontalAxis = 0;
    p_stPadReadingOutput->wVerticalAxis = 0;
    p_stPadReadingOutput->xAnalogForce = 0.0f;
    p_stPadReadingOutput->xRotationAngle = 0.0f;
    p_stPadReadingOutput->xTrueAnalogForce = 0.0f;
    p_stPadReadingOutput->lSector = 0;
}

void CDAPFN0506_X_IPT_fn_vResetInputEntry(void)
{
    CDAPFN_ENDMARK_X(IPT_fn_vResetInputEntry);
}

void IPT_fn_vResetInputEntry(void)
{
    unsigned int i;

    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
    {
        IPT_g_hInputStructure.d_stEntryElementArray[i].lState = -2;
        IPT_g_hInputStructure.d_stEntryElementArray[i].xAnalogicValue = 0.0f;
    }
    for (i = 0; i < IPT_E_NumberOfDeviceEvent; i++)
        FUN_005052e0(&IPT_g_hInputStructure.a_stDevice[i].stPadReadingOutput);
    CDAPFN_ENDMARK(IPT_fn_vResetInputEntry);
}

void IPT_fn_vEnableInput(unsigned char bEnable)
{
    if (bEnable != IPT_g_bInputEnabled)
    {
        if (!bEnable)
            IPT_fn_vResetInputEntry();
        IPT_g_bInputEnabled = bEnable;
    }
}

unsigned char IPT_fn_bIsEnabled(void)
{
    return IPT_g_bInputEnabled;
}

struct IPT_tdstEntryElement_ *__cdecl IPT_fn_hGetEntryActionHandleForOptions(char *szName)
{
    struct IPT_tdstEntryElement_ *hFound;
    unsigned long         ulI;

    hFound = NULL;
    for (ulI = 0; ulI < IPT_g_hInputStructure.ulNumberOfEntryElement; ulI++)
    {
        if (IPT_g_hInputStructure.d_stEntryElementArray[ulI].p_szEntryName != NULL
            && _stricmp(IPT_g_hInputStructure.d_stEntryElementArray[ulI].p_szEntryName, szName) == 0)
        {
            hFound = &IPT_g_hInputStructure.d_stEntryElementArray[ulI];
        }
    }
    return hFound;
}

char *IPT_fn_szGetEntryActionName(struct IPT_tdstEntryElement_* hKeyActionHandle)
{
    if (hKeyActionHandle != NULL)
        return hKeyActionHandle->p_szActionName;
    return NULL;
}

unsigned char IPT_fn_bIsAValidEntryActionHandle(struct IPT_tdstEntryElement_* hKeyActionHandle)
{
    unsigned char bReturn = IPT_C_FALSE;
    unsigned long i;

    if (hKeyActionHandle != NULL)
        for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
            if (hKeyActionHandle == &IPT_g_hInputStructure.d_stEntryElementArray[i])
                bReturn = IPT_C_TRUE;
    return bReturn;
}

unsigned long IPT_fn_ulNumberOfEntryAction(void)
{
    return IPT_g_hInputStructure.ulNumberOfEntryElement;
}

char *IPT_fn_szEntryActionNumber(unsigned long _ulEntryAction)
{
    char *szName = NULL;

    if (_ulEntryAction < IPT_fn_ulNumberOfEntryAction())
        szName = IPT_fn_szGetEntryActionName(&IPT_g_hInputStructure.d_stEntryElementArray[_ulEntryAction]);
    return szName;
}

void IPT_fn_vActivateAllEntryElements(void)
{
    struct IPT_tdstEntryElement_* hEntryElement;
    unsigned int ulI;

    for (ulI = 0, hEntryElement = IPT_g_hInputStructure.d_stEntryElementArray;
         ulI < IPT_g_hInputStructure.ulNumberOfEntryElement;
         ulI++, hEntryElement++)
        IPT_fn_vActivateEntryElement(hEntryElement);
}

void __cdecl IPT_fn_vDesactivateAllEntryElements(void)
{
    struct IPT_tdstEntryElement_ *hEntryElement;
    unsigned long         ulI;

    for (ulI = 0, hEntryElement = IPT_g_hInputStructure.d_stEntryElementArray;
         ulI < IPT_g_hInputStructure.ulNumberOfEntryElement;
         ulI++, hEntryElement++)
    {
        IPT_fn_vDesactivateEntryElement(hEntryElement);
    }
}

void IPT_fn_vActivateEntryElement(struct IPT_tdstEntryElement_* _hEntryElement)
{
    if (_hEntryElement != NULL)
    {
        _hEntryElement->bIsActivate = 1;
        _hEntryElement->lState = -2;
    }
}

void IPT_fn_vDesactivateEntryElement(struct IPT_tdstEntryElement_* _hEntryElement)
{
    if (_hEntryElement != NULL)
    {
        _hEntryElement->bIsActivate = 0;
        _hEntryElement->lState = -2;
    }
}

unsigned char IPT_fn_bGetActivationFlagOfEntryElement(struct IPT_tdstEntryElement_* _hEntryElement)
{
    if (_hEntryElement != NULL)
        return _hEntryElement->bIsActivate;
    return IPT_C_FALSE;
}

struct IPT_tdstCommandElement_ *IPT_fn_hGetCommandHandle(char *_szCommandName)
{
    struct IPT_tdstCommandElement_ *hCommand = NULL;
    unsigned long i;

    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfCommandElement; i++)
        if (_stricmp(IPT_g_hInputStructure.d_stCommandElementArray[i].p_szCommandName, _szCommandName) == 0)
            hCommand = &IPT_g_hInputStructure.d_stCommandElementArray[i];
    return hCommand;
}

char IPT_fn_cGetValidAsciiKey(char *p_szValideKey)
{
    char cKey = (char)INO_PC_M_pKeyboardState(IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle)->wLastASCII;

    if (strchr(p_szValideKey, cKey) == NULL)
        cKey = 0;
    return cKey;
}

unsigned char IPT_fn_bIsMouseControlAvailable(void)
{
    unsigned char bReturn = IPT_C_FALSE;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
        bReturn = IPT_C_TRUE;
    return bReturn;
}

unsigned char IPT_fn_bIsKeyboardControlAvailable(void)
{
    unsigned char bReturn = IPT_C_FALSE;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
        bReturn = IPT_C_TRUE;
    return bReturn;
}

unsigned char IPT_fn_bIsPaddleControlAvailable(void)
{
    unsigned char bReturn = IPT_C_FALSE;
    unsigned long i;

    for (i = IPT_E_Pad00DeviceEvent; i <= IPT_E_Pad15DeviceEvent; i++)
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == IPT_C_ActivateDevice)
            bReturn = IPT_C_TRUE;
    return bReturn;
}

unsigned char IPT_fn_bIsJoystickControlAvailable(void)
{
    unsigned char bReturn = IPT_C_FALSE;
    unsigned long i;

    for (i = IPT_E_Pad00DeviceEvent; i <= IPT_E_Pad15DeviceEvent; i++)
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == IPT_C_ValideDevice
            || IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == IPT_C_ActivateDevice)
            bReturn = IPT_C_TRUE;
    return bReturn;
}

void IPT_fn_vDesactiveJoystickAndPadControl(void)
{
    unsigned int i;
    for (i = 2; i <= 17; i++) {
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == 2) {
            IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice = 1;
            INO_fn_wDeactivateDevice(IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
        }
    }
}

void IPT_fn_vActiveJoystickControl(void)
{
    unsigned int i;

    for (i = 2; i <= 17; i++) {
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == 1) {
            IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice = 2;
            INO_fn_wActivateDevice(IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
        }
    }
}

struct IPT_tdstEntryElement_* IPT_fn_hSearchElementInOptionWithKeyWord(short _swEntryType, short swPadNumber, short _swKeyValue)
{
    unsigned int i;
    struct IPT_tdstEntryElement_* hEntryElement;
    struct IPT_tdstEntryElement_* hAction = NULL;
    struct IPT_tdstKeyWordElement_* hNextElement;

    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
    {
        hEntryElement = &IPT_g_hInputStructure.d_stEntryElementArray[i];
        if (hEntryElement->p_szEntryName != NULL)
        {
            if (_swEntryType == IPT_E_KeyWord_KeyPressed)
            {
                hNextElement = &(hEntryElement->d_stKeyWordElementArray)[0];
                if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed)
                {
                    hNextElement = &(hEntryElement->d_stKeyWordElementArray)[1];
                    if (hNextElement->u_ElementUnion.swKey == _swKeyValue)
                        hAction = hEntryElement;
                }
            }
            else if (_swEntryType == IPT_E_KeyWord_JoystickOrPadPressed)
            {
                hNextElement = &(hEntryElement->d_stKeyWordElementArray)[0];
                if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed)
                {
                    hNextElement = &(hEntryElement->d_stKeyWordElementArray)[1];
                    if (hNextElement->u_ElementUnion.swPadNumber == swPadNumber)
                    {
                        hNextElement = &(hEntryElement->d_stKeyWordElementArray)[2];
                        if (hNextElement->u_ElementUnion.swKey == _swKeyValue)
                            hAction = hEntryElement;
                    }
                }
            }
        }
    }
    return hAction;
}

unsigned char IPT_fn_bModifyIPTAction(struct IPT_tdstEntryElement_* _hElementToChange, struct IPT_tdstEntryElement_* _hReplacingElement)
{
    int lI;

    for (lI = 0; lI < (int)_hElementToChange->ulNumberOfKeyWordElement; lI++) {
        if (_hElementToChange->d_stKeyWordElementArray[lI].u_ElementUnion.swKeyWord == IPT_E_KeyWord_ActionValidated) {
            _hElementToChange->d_stKeyWordElementArray[lI + 1].u_ElementUnion.hEntryElement = _hReplacingElement;
            return 1;
        }
    }
    return 0;
}

short FUN_00505770(struct IPT_tdstEntryElement_* _hElement)
{
    short swValue = 0;

    if (_hElement->d_stKeyWordElementArray[0].u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed)
        swValue = _hElement->d_stKeyWordElementArray[1].u_ElementUnion.swKey;
    else if (_hElement->d_stKeyWordElementArray[0].u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed)
        swValue = _hElement->d_stKeyWordElementArray[2].u_ElementUnion.swPadAction;
    return swValue;
}

void FUN_005057a0(struct IPT_tdstEntryElement_* _hElement, short _swValue)
{
    if (_hElement->d_stKeyWordElementArray[0].u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed)
        _hElement->d_stKeyWordElementArray[1].u_ElementUnion.swKey = _swValue;
    else if (_hElement->d_stKeyWordElementArray[0].u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed)
        _hElement->d_stKeyWordElementArray[2].u_ElementUnion.swPadAction = _swValue;
}

unsigned char IPT_fn_bChangeIPTValue(struct IPT_tdstEntryElement_ *_hElement, unsigned char ucWhichTest)
{
    short                 swPadNumber;
    unsigned char         ucReturn = IPT_C_FALSE;
    unsigned long         i;
    unsigned char         bFlag = IPT_C_FALSE;
    struct stDevice *hPad;
    struct stDevice *hKeyboard = IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;
    struct IPT_tdstEntryElement_ *hExchangeEntry;
    struct IPT_tdstKeyWordElement_ *hNextElement;

    if (_hElement == NULL)
        return IPT_C_FALSE;

    hNextElement = &_hElement->d_stKeyWordElementArray[0];
    if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hKeyboard), 1))
        ucReturn = IPT_C_TRUE;
    else if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed)
    {
        hNextElement++;
        for (i = 0; IPT_g_hScriptKeyValue[i].swKeyValue != -1 && !INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hKeyboard), IPT_g_hScriptKeyValue[i].swKeyValue); i++);
        if (IPT_g_hScriptKeyValue[i].swKeyValue != -1 && IPT_fn_p_szGetNameOfKeyName(IPT_g_hScriptKeyValue[i].swKeyValue, 0) != NULL)
        {
            hExchangeEntry = IPT_fn_hSearchElementInOptionWithKeyWord(IPT_E_KeyWord_KeyPressed, 0, IPT_g_hScriptKeyValue[i].swKeyValue);
            if (ucWhichTest == IPT_C_Duplicate)
                bFlag = IPT_C_TRUE;
            else if (ucWhichTest == IPT_C_NoDuplicate)
            {
                if (hExchangeEntry == NULL || hExchangeEntry == _hElement)
                    bFlag = IPT_C_TRUE;
            }
            else if (ucWhichTest == IPT_C_Exchange)
            {
                bFlag = IPT_C_TRUE;
                if (hExchangeEntry != NULL && hExchangeEntry != _hElement)
                    hExchangeEntry->d_stKeyWordElementArray[1].u_ElementUnion.swKey = hNextElement->u_ElementUnion.swKey;
            }
            else if (ucWhichTest == 3)
            {
                bFlag = IPT_C_TRUE;
                if (hExchangeEntry != NULL && hExchangeEntry != _hElement)
                    hExchangeEntry->d_stKeyWordElementArray[1].u_ElementUnion.swKey = 0xFF;
            }
            if (bFlag)
            {
                hNextElement->u_ElementUnion.swKey = IPT_g_hScriptKeyValue[i].swKeyValue;
                ucReturn = IPT_C_TRUE;
            }
        }
    }
    else if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed)
    {
        hNextElement++;
        swPadNumber = hNextElement->u_ElementUnion.swPadNumber;
        hPad = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + swPadNumber].hDeviceHandle;
        if (hPad)
        {
            hNextElement++;
            for (i = IPT_E_PadFirstButton; i <= IPT_E_PadLastButton && !INO_PC_M_bJoystickButtonJustPressed(hPad, IPT_g_ulPadAndJoyButtonFlag[i - IPT_E_PadFirstButton]); i++);
            if (i <= IPT_E_PadLastButton)
            {
                hExchangeEntry = IPT_fn_hSearchElementInOptionWithKeyWord(IPT_E_KeyWord_JoystickOrPadPressed, swPadNumber, IPT_g_hScriptPadValue[i].swKeyValue);
                if (ucWhichTest == IPT_C_Duplicate)
                    bFlag = IPT_C_TRUE;
                else if (ucWhichTest == IPT_C_NoDuplicate)
                {
                    if (hExchangeEntry == NULL || hExchangeEntry == _hElement)
                        bFlag = IPT_C_TRUE;
                }
                else if (ucWhichTest == IPT_C_Exchange)
                {
                    bFlag = IPT_C_TRUE;
                    if (hExchangeEntry != NULL && hExchangeEntry != _hElement)
                        hExchangeEntry->d_stKeyWordElementArray[2].u_ElementUnion.swKey = hNextElement->u_ElementUnion.swKey;
                }
                else if (ucWhichTest == 3)
                {
                    bFlag = IPT_C_TRUE;
                    if (hExchangeEntry != NULL && hExchangeEntry != _hElement)
                        hExchangeEntry->d_stKeyWordElementArray[2].u_ElementUnion.swKey = 0xFF;
                }
                if (bFlag)
                {
                    hNextElement->u_ElementUnion.swKey = IPT_g_hScriptPadValue[i].swKeyValue;
                    ucReturn = IPT_C_TRUE;
                }
            }
        }
        else
            ucReturn = IPT_C_FALSE;
    }
    return ucReturn;
}

void IPT_fn_vResetIPTValueToDefault(struct IPT_tdstEntryElement_* _hElement)
{
    unsigned long i;

    for (i = 0; i < _hElement->ulNumberOfKeyWordElement; i++)
    {
        *(float *)&_hElement->d_stKeyWordElementArray[i].u_ElementUnion =
            *(float *)&_hElement->d_stKeyWordElementArray[i].u_ElementUnionDefault;
    }
}

char* IPT_fn_szGetStringOf(struct IPT_tdstEntryElement_* _hElement)
{
    struct IPT_tdstKeyWordElement_* hNextElement;

    hNextElement = &(_hElement->d_stKeyWordElementArray)[0];
    if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed)
    {
        hNextElement++;
        if (IPT_g_hInputStructure.ucKeyboardType == 1)
            return IPT_fn_p_szGetNameOfKeyName(hNextElement->u_ElementUnion.swKey, 0);
        return IPT_fn_p_szGetNameOfKeyName(hNextElement->u_ElementUnion.swKey, 1);
    }
    if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed)
    {
        hNextElement = &(_hElement->d_stKeyWordElementArray)[2];
        return IPT_fn_p_szGetNameOfKeyName((unsigned short)(hNextElement->u_ElementUnion.swKey | 0x8000), 0);
    }
    return NULL;
}

unsigned long IPT_fn_ulGetUniqueValueForHandle(struct IPT_tdstEntryElement_* _hElement)
{
    unsigned long                 ulReturn;
    struct IPT_tdstKeyWordElement_* hNextElement;

    if (_hElement == NULL)
        return -1;
    hNextElement = _hElement->d_stKeyWordElementArray;
    if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MouseJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MouseJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MousePressed)
    {
        ulReturn = (hNextElement->u_ElementUnion.swKeyWord - 1) << 24;
        hNextElement++;
        if (_hElement->ulNumberOfKeyWordElement == 3)
        {
            ulReturn |= hNextElement->u_ElementUnion.swPadNumber << 16;
            hNextElement++;
        }
        ulReturn |= hNextElement->u_ElementUnion.swKey;
        return ulReturn;
    }
    return -1;
}

void IPT_fn_vSetUniqueValueForHandle(struct IPT_tdstEntryElement_* _hElement, unsigned long _ulValue)
{
    struct IPT_tdstKeyWordElement_* hNextElement;

    if (_hElement == NULL || _ulValue == 0 || _ulValue == -1)
        return;
    hNextElement = _hElement->d_stKeyWordElementArray;
    if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MouseJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MouseJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MousePressed)
    {
        hNextElement->u_ElementUnion.swKeyWord = (short)(((_ulValue & 0xff000000) >> 24) - 4095);
        hNextElement++;
        if (_hElement->ulNumberOfKeyWordElement == 3)
        {
            hNextElement->u_ElementUnion.swPadNumber = (short)((_ulValue & 0x00ff0000) >> 16);
            hNextElement++;
        }
        hNextElement->u_ElementUnion.swKey = (short)_ulValue;
    }
}

struct IPT_tdstKeyWordElement_* IPT_fn_hAllocKeyWord(void)
{
    return (struct IPT_tdstKeyWordElement_*)HMU_fn_p_vMalloc(sizeof(struct IPT_tdstKeyWordElement_), 1);
}

unsigned int IPT_fn_ulGetNumberOfKeyAndPadDefine(void)
{
    unsigned int i;

    for (i = 0; IPT_gd_hKeyAndPadDefine[i].uwBasedKey != 0xffff; i++);

    return i;
}

char* IPT_fn_p_szGetNameOfKeyName(unsigned short uwKeyCode, unsigned char ucFrenchOrAmerican)
{
    int i;
    char* szReturn = NULL;

    for (i = 0; IPT_gd_hKeyAndPadDefine[i].uwBasedKey != 0xffff && uwKeyCode != IPT_gd_hKeyAndPadDefine[i].uwBasedKey; i++);

    if (IPT_gd_hKeyAndPadDefine[i].uwBasedKey != 0xffff)
    {
        if (ucFrenchOrAmerican == 0)
            szReturn = IPT_gd_hKeyAndPadDefine[i].p_szFrenchKey;
        else if (ucFrenchOrAmerican == 1)
            szReturn = IPT_gd_hKeyAndPadDefine[i].p_szAmericanKey;
    }

    return szReturn;
}

unsigned char IPT_fn_ucScanForAnASCIIKey(void)
{
    signed char cKey;

    cKey = INO_PC_M_pKeyboardState(IPT_g_hInputStructure.a_stDevice[1].hDeviceHandle)->wLastASCII;
    if (cKey == 27 || cKey == 13 || cKey == 8)
        return (unsigned char)cKey;
    if (Strchr(IPT_g_p_szValidKey, cKey) == NULL)
        cKey = 0;
    return (unsigned char)cKey;
}

unsigned char IPT_fn_ucGetLastKeyPressedForChat(void)
{
    unsigned char ucKey;

    ucKey = INO_PC_M_pKeyboardState(IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle)->wLastASCII;
    if (ucKey == 27 || ucKey == 13 || ucKey == 8 || (ucKey >= 'a' && ucKey <= 'z') || ucKey <= 9 || (ucKey >= 'A' && ucKey <= 'Z'))
        return ucKey;
    if (strchr(IPT_g_p_szValidKeyForChat, ucKey) == NULL)
        return -1;
    return ucKey;
}

signed char IPT_fn_cPreCreateConstantFFBEffect(unsigned char ucPadNumber, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime)
{
    return INO_fn_cPreCreateConstantFFBEffect(IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, xFadeInStartValue, xFadeInTime, xConstantValue, xConstantTime, xFadeOutStopValue, xFadeOutTime);
}

void IPT_fn_vDeletePreCreatedConstantFFBEffect(unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vDeletePreCreatedConstantFFBEffect(IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}

void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(unsigned char ucPadNumber)
{
    INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle);
}

void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void)
{
    INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices();
}

void IPT_fn_vStartPreCreatedFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vStartPreCreatedFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}

void IPT_fn_vStopPreCreatedFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vStopPreCreatedFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}

signed char IPT_fn_cCreateAndLaunchConstantFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime)
{
    return INO_fn_cCreateAndLaunchConstantFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, xFadeInStartValue, xFadeInTime, xConstantValue, xConstantTime, xFadeOutStopValue, xFadeOutTime);
}

void IPT_fn_vStopFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vStopFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}

void IPT_fn_vStopAllConstantFFBEffectForDevice(unsigned int ulCurrentTime, unsigned char ucPadNumber)
{
    INO_fn_vStopAllFFBEffectForDevice(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle);
}

void IPT_fn_vStopAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime)
{
    INO_fn_vStopAllFFBEffectForAllDevice();
}

signed char IPT_fn_cStopFFBEffectWithFade(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber, float xFadeOutStopValue, float xFadeOutTime)
{
    return INO_fn_cStopFFBEffectWithFade(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber, xFadeOutStopValue, xFadeOutTime);
}

void IPT_fn_vPauseAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime)
{
    INO_fn_vPauseAllFFBEffectForAllDevice();
}

void IPT_fn_vResumeAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime)
{
    INO_fn_vResumeAllFFBEffectForAllDevice();
}

void IPT_fn_vForceFeedBackRunTime(unsigned int ulCurrentTime)
{
    unsigned int i;
    if (ulCurrentTime != 0) {
        for (i = 1; i < IPT_E_NumberOfDeviceEvent; i++)
            INO_fn_vForceFeedBackRunTime(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
    }
}
