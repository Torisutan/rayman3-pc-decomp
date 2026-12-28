#include <windows.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "GMT.h"
#include "IPT.h"
#include "MMG.h"
#include "RM3.h"
#include "GLD.h"

int DAT_0077d0a8;
int DAT_0077d0b0;
int DAT_0077d0b4;
int DAT_0077d0b8;

BOOL GLD_bClearDevice(short hDev);
BOOL GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev,enum Synchro eSynchro);

void FUN_00401320(void);
void FUN_004013a0(void);
int FUN_00401420(int _iReason);
int FUN_00401490(int _iReason);
void FUN_00402560(void);
void *fn_hGetDrawSemaphore(void);

void fn_v_EngMain_ModuleInit(void)
{
    char szPath[256];
    char szDirectory[256];
    long i;

    if (g_ucErmModuleId == C_ucModuleNotInitialized)
        g_ucErmModuleId = Erm_fn_ucInitErrMsg();
    if (g_ucMmgModuleId == C_ucModuleNotInitialized)
        g_ucMmgModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_vFirstInitMmgModule(10);
    GetModuleFileName(NULL, szPath, 255);
    for (i = strlen(szPath); i >= 0 && szPath[i] != '\\'; i--)
        ;
    strncpy(szDirectory, szPath, i);
    szDirectory[i] = 0;
    SetCurrentDirectory(szDirectory);
    GMT_fn_vInitFor3DOS();
    fn_vInitEngineWhenInitApplication();
}

void FUN_004010b0(void)
{
    GLD_bClearDevice(g_h_AllCm_MainDisplayDevice);
    GLD_bFlipDevice(g_h_AllCm_MainDisplayDevice);
    GLD_bClearDevice(g_h_AllCm_MainDisplayDevice);
    GLD_bFlipDevice(g_h_AllCm_MainDisplayDevice);
    FUN_00401320();
}

void FUN_00401110(void)
{
    fn_vChooseTheGoodInit();
}

void FUN_00401120(void)
{
    fn_vChooseTheGoodDesInit();
}

int FUN_00401130(void)
{
    if (DAT_0077d0b8)
        return 1;
    return fn_bEndOfGame();
}

int FUN_00401150(void)
{
    if (DAT_0077d0b8)
    {
        fn_vChangeEngineMode(2);
        return 1;
    }
    return fn_bEndOfOneStep();
}

void FUN_00401180(void)
{
    if (!DAT_0077d0b0)
    {
        if (DAT_0077d0b4)
        {
            fn_vSetEngineInPaused();
            FUN_00401420(1);
            FUN_004013a0();
            DAT_0077d0b4 = 0;
        }
    }
    else if (!DAT_0077d0b4)
    {
        FUN_00401490(DAT_0077d0a8);
        fn_vResetEngineFromPaused();
        DAT_0077d0b4 = 1;
    }
}

void FUN_004011e0(void)
{
    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.hDrawSem = fn_hGetDrawSemaphore();
    FUN_00402560();
    FUN_00401180();
    if (!g_stEngineStructure.bEngineIsInPaused)
        fn_vOneTrame();
}

void fn_v_EngMain_MainLoop(void)
{
    fn_v_EngMain_EmptyFunction__Fv();
    while (!FUN_00401130())
    {
        FUN_00401110();
        fn_v_EngMain_EmptyFunction__Fv();
        while (!FUN_00401150())
            FUN_004011e0();
        fn_v_EngMain_EmptyFunction__Fv();
        FUN_00401120();
    }
}

void fn_v_EngMain_GlobalInitAfterCreateFrame(void)
{
}
