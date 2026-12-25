#ifndef __GAM_STRUCTUR_INPUT_S_H__
#define __GAM_STRUCTUR_INPUT_S_H__

struct IPT_tdstEntryElement_;

struct tdst_EntryActions_ {
    struct IPT_tdstEntryElement_* hScreenSnapShot;
    struct IPT_tdstEntryElement_* hDisplayModeToggle;
    struct IPT_tdstEntryElement_* hDisplayRaster;
    struct IPT_tdstEntryElement_* hDisplayRasterMode;
    struct IPT_tdstEntryElement_* hDisplayRasterPCU64;
    struct IPT_tdstEntryElement_* hReinitTheMap;
    struct IPT_tdstEntryElement_* hDisplayOnlyStatic;
    struct IPT_tdstEntryElement_* hDisplayLight;
    struct IPT_tdstEntryElement_* hDisplayZDC;
    struct IPT_tdstEntryElement_* hDisplaySectorInfos;
    struct IPT_tdstEntryElement_* hDisplayWaypoints;
    struct IPT_tdstEntryElement_* hDisplayBoundingVolumes;
    struct IPT_tdstEntryElement_* hDisplayRayTraceSegments;
    struct IPT_tdstEntryElement_* hDisplayActivatedGendoors;
    struct IPT_tdstEntryElement_* hClearOptionsDisplayed;
    struct IPT_tdstEntryElement_* hChooseLevel;
    struct IPT_tdstEntryElement_* hChooseLevelUp;
    struct IPT_tdstEntryElement_* hChooseLevelDown;
    struct IPT_tdstEntryElement_* hChooseLevelValidate;
    struct IPT_tdstEntryElement_* hChooseLevelInvalidate;
    struct IPT_tdstEntryElement_* hFlyingMode;
    struct IPT_tdstEntryElement_* hFlyingModeForward;
    struct IPT_tdstEntryElement_* hFlyingModeBackward;
    struct IPT_tdstEntryElement_* hFlyingModeUp;
    struct IPT_tdstEntryElement_* hFlyingModeDown;
    struct IPT_tdstEntryElement_* hFlyingModeLeft;
    struct IPT_tdstEntryElement_* hFlyingModeRight;
    struct IPT_tdstEntryElement_* hFlyingModeLookUp;
    struct IPT_tdstEntryElement_* hFlyingModeLookDown;
    struct IPT_tdstEntryElement_* hFlyingModeStrafeLeft;
    struct IPT_tdstEntryElement_* hFlyingModeStrafeRight;
    struct IPT_tdstEntryElement_* hFlyingModeDoubleSpeed;
    struct IPT_tdstEntryElement_* hFlyingModeHalfSpeed;
    struct IPT_tdstEntryElement_* hMemoryStackLog;
    struct IPT_tdstEntryElement_* hDisplayTextOverScanLimit;
    struct IPT_tdstEntryElement_* hAltDisplayTextOverScanLimit;
    struct IPT_tdstEntryElement_* hGliMenu_Activate;
    struct IPT_tdstEntryElement_* hGliMenu_Next;
    struct IPT_tdstEntryElement_* hGliMenu_Prev;
    struct IPT_tdstEntryElement_* hGliMenu_Select;
    struct IPT_tdstEntryElement_* hGliMenu_Zoom;
    struct IPT_tdstEntryElement_* hGliMenu_Goto;
    struct IPT_tdstEntryElement_* hEngineMenu_Display;
    struct IPT_tdstEntryElement_* hEngineMenu_Enter;
    struct IPT_tdstEntryElement_* hEngineMenu_Up;
    struct IPT_tdstEntryElement_* hEngineMenu_Down;
    struct IPT_tdstEntryElement_* hEngineMenu_Left;
    struct IPT_tdstEntryElement_* hEngineMenu_Right;
    struct IPT_tdstEntryElement_* hEngineMenu_NextPage;
    struct IPT_tdstEntryElement_* hEngineMenu_PrevPage;
    struct IPT_tdstEntryElement_* hEngineMenu_Shortcut1;
    struct IPT_tdstEntryElement_* hEngineMenu_Shortcut2;
    struct IPT_tdstEntryElement_* hEngineMenu_CloseSubMenu;
    struct IPT_tdstEntryElement_* hEngineMenu_Plus;
    struct IPT_tdstEntryElement_* hEngineMenu_Less;
    struct IPT_tdstEntryElement_* hEngineMenu_Help;
    struct IPT_tdstEntryElement_* hStartStopStep;
    struct IPT_tdstEntryElement_* hPulseStep;
    struct IPT_tdstEntryElement_* hDebugCamera;
    struct IPT_tdstEntryElement_* hPS2EnterSelectMode;
    struct IPT_tdstEntryElement_* hPS2ChangeMap;
    struct IPT_tdstEntryElement_* hPS2CaptureScreen;
    struct IPT_tdstEntryElement_* hDemoRecord;
    struct IPT_tdstEntryElement_* hDemoInitRecord;
    struct IPT_tdstEntryElement_* hDemoSave;
    struct IPT_tdstEntryElement_* hDemoLoad;
    struct IPT_tdstEntryElement_* hDemoLaunch;
};

extern char g_cChooseLevel;
extern struct tdst_EntryActions_ g_st_3DOS_EntryActions;
extern unsigned char g_ucSCTDisplaySectors;

#endif
