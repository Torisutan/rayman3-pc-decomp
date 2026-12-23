#ifndef __INO_INOMAIN_H__
#define __INO_INOMAIN_H__

struct stAxisCaps {
    long m_lCenter;
    long m_lRange;
    long m_lThreshold;
};

struct stDevCaps {
    unsigned char m_ucNbButtons;
    unsigned long m_ulCapsFlags;
    unsigned char m_ucForceFeedBack;
};

struct stDevState {
    unsigned char m_ucStatus;
};

struct stDevice {
    unsigned short m_uwType;
    unsigned short m_uwSubType;
    struct stDevCaps *m_p_stCaps;
    struct stDevState *m_p_stState;
    unsigned long m_ulLastTimeCount;
    short m_wHistoricSize;
    short m_wHistoricHead;
    short m_wRecordNumber;
    void *m_pvHistoric;
    short (*m_pfnRead)(struct stDevice*);
};

extern int INO_gs_a_tdhDevice[2];
extern unsigned char INO_gs_ucINOInitOK;
extern short INO_gs_xNbDevice;

extern short INOPS2_fn_wJoyGetJoystickCaps(int _unused, void* _p_stJoyCaps);
extern short INOPS2_fn_wReadJoystick(struct stDevice* _p_stDev);
extern short INOPS2_fn_wRegisterJoystick(short _wJoystickNum);
struct stDevice* INO_fn_hCreateDevice(unsigned short _uwType, short _wHistoricSize);
struct stDevice* INO_fn_hCreateJoystickDevice(short _wPort, short _wHistoricSize);
void INO_fn_vRelease(void);
short INO_fn_wActivateDevice(struct stDevice* _hDev);
short INO_fn_wDeactivateDevice(struct stDevice* _hDev);
short INO_fn_wInvalidateHandle(struct stDevice** hDev);
short INO_fn_wIsConnectedFast(struct stDevice* _hDev);
int INO_fn_wIsJoyConnected(int JoyNb);
short INO_fn_wReadAllDevices(unsigned short _uwType, short _wMode);

#define INO_C_ucAccessError         (1 << 2)
#define INO_C_ucAcquired            (1 << 1)
#define INO_C_ucActivated           (1 << 4)
#define INO_C_ucButtonDown          0x80
#define INO_C_ucConnected           1
#define INO_C_ucGLDLink             (1 << 3)
#define INO_C_ucKeyDown             INO_C_ucButtonDown
#define INO_C_uwJoystick            DI8DEVTYPE_JOYSTICK
#define INO_C_uwKeyboard	         DI8DEVTYPE_KEYBOARD
#define INO_C_uwMouse		         DI8DEVTYPE_MOUSE
#define INO_C_wAllDevices           1
#define INO_C_wConnectedDevices     2
#define INO_C_wNbMaxAxis            8
#define INO_C_wNbMaxDevice          20
#define INO_M_bIsConnected(hDev) (((hDev)->m_p_stState->m_ucStatus & INO_C_ucConnected) != 0)
#define INO_M_ucNbButtons(hDev)  ((hDev)->m_p_stCaps->m_ucNbButtons)
#define INO_M_wReadDevice(hDev)  ((hDev)->m_pfnRead(hDev))

#endif
