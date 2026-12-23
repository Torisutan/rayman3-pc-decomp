#ifndef __INO_SPECIF_PC_INO_H__
#define __INO_SPECIF_PC_INO_H__

#include "INO/inomain.h"

#define INO_C_wStringMaxLength 32

struct INO_tdstKeyboardCaps_ {
    unsigned char m_ucNbButtons;
    unsigned long m_ulCapsFlags;
    unsigned char m_ucForceFeedBack;
    unsigned short wIsAzerty;
};

struct INO_tdstKeyboardState_ {
    unsigned char m_ucStatus;
    unsigned char a_ucTabKey[2][256];
    short wCurrentTab;
    unsigned short wLastKey;
    unsigned short wLastASCII;
    unsigned short wStateHasChanged;
    char szCurrentString[INO_C_wStringMaxLength];
    short wCurrentStringLength;
};

struct INO_PC_tdstJoyState_ {
    unsigned char m_ucStatus;
    unsigned char aucPad1[3];
    unsigned long ulButtons;
    unsigned short uwDirection;
    unsigned char aucPadA[2];
    long a_lAxis[INO_C_wNbMaxAxis];
};

struct INO_PC_tdstMouseState_ {
    unsigned char m_ucStatus;
    unsigned char aucPad1[3];
    unsigned long ulButtons;
    long lRawX;
    long lRawY;
    long lRawZ;
    long a5_lUnknown_14[5];
    short hGLDDevice;
    unsigned char aucPad3[2];
    float fScale;
    float fPosX;
    float fPosY;
    short (__cdecl *p_fnInitMouseState)(struct stDevice *pDevice, short hDev);
    float fAxis;
};

#define INO_C_wMaxKeyDown 8

struct INO_tdstKeyboardRecord_ {
    unsigned short wNbKeyDown;
    unsigned short a_wKeyDown[INO_C_wMaxKeyDown];
    unsigned int ulDate;
};

struct INO_PC_tdstAxisDeviceCaps_ {
    unsigned char m_ucNbButtons;
    unsigned long m_ulCapsFlags;
    unsigned char m_ucForceFeedBack;
    unsigned char ucNbAxes;
    unsigned char ucNbPOVs;
    struct stAxisCaps a_stAxis[INO_C_wNbMaxAxis];
};

struct INO_PC_tdstJoyRecord_ {
    unsigned long ulButtons;
    unsigned short uwDirection;
    unsigned char aucPad6[2];
    unsigned long ulTimeCount;
};

struct INO_PC_tdstMouseRecord_ {
    unsigned long ulButtons;
    unsigned long ulTimeCount;
};

#define INO_PC_M_pKeyboardCaps(hDev)   ((struct INO_tdstKeyboardCaps_ *)(hDev)->m_p_stCaps)

#define INO_PC_M_pKeyboardState(hDev)  ((struct INO_tdstKeyboardState_ *)(hDev)->m_p_stState)

#define INO_PC_M_bKeyJustPressed(pKb, swKey) \
    ((pKb)->a_ucTabKey[(pKb)->wCurrentTab][swKey] \
     && !(pKb)->a_ucTabKey[1 - (pKb)->wCurrentTab][swKey])

#define INO_PC_M_bKeyJustReleased(pKb, swKey) \
    (!(pKb)->a_ucTabKey[(pKb)->wCurrentTab][swKey] \
     && (pKb)->a_ucTabKey[1 - (pKb)->wCurrentTab][swKey])

#define INO_PC_M_pJoyState(hDev)       ((struct INO_PC_tdstJoyState_ *)(hDev)->m_p_stState)

#define INO_PC_M_bJoystickButtonJustPressed(hDevice, ulFlag) \
    ((INO_PC_M_pJoyState(hDevice)->ulButtons & (ulFlag)) == (ulFlag) \
     && (INO_PC_ulGetHistoricRecordFirstDword((hDevice), 1) & (ulFlag)) != (ulFlag))

#define INO_PC_M_bJoystickButtonJustReleased(hDevice, ulFlag) \
    ((INO_PC_M_pJoyState(hDevice)->ulButtons & (ulFlag)) != (ulFlag) \
     && (INO_PC_ulGetHistoricRecordFirstDword((hDevice), 1) & (ulFlag)) == (ulFlag))

extern long DAT_005c67c8;
extern long DAT_005c67cc;

short INO_fn_wGetNbDevices(unsigned short uwType);
short INO_fn_wReleaseDevice(struct stDevice* hDevice);
struct stDevice* INO_PC_hCreateMouseDevice(unsigned short uwHistoricSize);
float FUN_005864a0(struct stDevice* _pDevice, long _lAxis);

#endif
