#ifndef __GLD_GLD_PUB_H__
#define __GLD_GLD_PUB_H__

struct GLI_tdstSpecificAttributesFor3D_;

struct stPOINT {
    int x;
    int y;
};

struct stRECT {
    int left;
    int top;
    int right;
    int bottom;
};

struct GLD_tdstDeviceAttributes_ {
    unsigned int dwHeight;
    unsigned int dwWidth;
    float xPixelDimensionX;
    float xPixelDimensionY;
    int p_cVirtualScreen;
    int lPitch;
    int p_sZBuffer;
    unsigned int dwFullScreenModeX;
    unsigned int dwFullScreenModeY;
    unsigned int dwFullScreenModeBpp;
    int hFullScreenModeWnd;
    int hNormalModeWnd;
    int bFullScreen;
    unsigned int uiTypeDriver;
    struct stPOINT pClientOnPrimary;
    struct stRECT rtClientRect;
    struct stRECT rtWindowRect;
};

struct GLD_tdstViewportAttributes_ {
    unsigned int dwInitialHeight;
    unsigned int dwInitialWidth;
    unsigned int dwHeight;
    unsigned int dwWidth;
    unsigned int dwTopInPix;
    unsigned int dwBottomInPix;
    unsigned int dwLeftInPix;
    unsigned int dwRightInPix;
    unsigned int dwTopInPixForClip;
    unsigned int dwBottomInPixForClip;
    unsigned int dwLeftInPixForClip;
    unsigned int dwRightInPixForClip;
    unsigned int dwWidthInPercent;
    unsigned int dwHeightInPercent;
    unsigned int dwClipTopInPix;
    unsigned int dwClipBottomInPix;
    unsigned int dwClipLeftInPix;
    unsigned int dwClipRightInPix;
    unsigned int dwClipTopInPerMille;
    unsigned int dwClipBottomInPerMille;
    unsigned int dwClipLeftInPerMille;
    unsigned int dwClipRightInPerMille;
    int iOffsetPosX;
    int iOffsetPosY;
    int p_cVirtualScreen;
    int lPitch;
    int* p_vSpecificToXD;
    short hDevice;
    short hViewport;
};

int GLD_bWriteToViewportFinished(short hDevice, short hVP);
int GLD_bCreateViewport(short, struct GLD_tdstViewportAttributes_*, short*);
int GLD_bGetDeviceAttributes(short hDev, struct GLD_tdstDeviceAttributes_* p_stAttrib);
int GLD_bGiveSpecificAttributesToViewport(short hDev, short hVP, struct GLI_tdstSpecificAttributesFor3D_* p_stAttrib);
int GLD_bSetViewportPosition(short hDev, short hVP, struct GLD_tdstViewportAttributes_* p_stAttrib);
int GLD_bEndWriteToDevice(short hDevice, struct GLD_tdstViewportAttributes_* p_stAttr);

typedef short GLD_tdhDevice;
typedef short GLD_tdhViewport;

int GLD_bDeleteDevice(short hDev);

#endif
