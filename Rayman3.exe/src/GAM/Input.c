#include "AI.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"
#include "PLD.h"

#include "TMR.h"

#include "SND.h"
#include "SPO.h"

extern unsigned char DAT_00754e51;
extern char DAT_007d9e80[150][30];
extern unsigned char DAT_007db014;
void FUN_00444720(void);
void FUN_00464a20(void);
extern unsigned char g_ucDisplayWaypoints;

unsigned char g_ucDebugCamera = 0;
#define PRF_C_lMaxNbCheatCodeVariable 4
int a_lCheatCodeVariable[PRF_C_lMaxNbCheatCodeVariable] = { FALSE, FALSE, FALSE, FALSE };

void fnIncDeltaTime(void);
void __cdecl fnInvertPad(void);
void __cdecl fnRandomPad(void);
void (*a_p_fnCheatCodeFonction[PRF_C_lMaxNbCheatCodeVariable])(void) = { NULL, fnIncDeltaTime, fnInvertPad, fnRandomPad };

unsigned char DAT_005d2b30 = 0;
unsigned char g_ucDisplayCenters;
unsigned char g_ucControlFrom2ndViewport;
unsigned char g_ucDisplayActivatedGendoors;

extern long AI_PAD_lCurXValue;
extern long AI_PAD_lCurYValue;

void fn_vLastDesinitEngine(void)
{
    GAM_fn_vSetEngineInFixMode();

    GAM_fn_vDestroyGameDeviceAndViewPorts();

    IPT_fn_vDesinitInput();

    VIG_fn_vCloseBigFileVignette();
    SND_fn_bDesInitDataLoadSnd();
    SND_fn_iDesInitSound();

    fn_vLastDesinitFamilyStructure();

    FUN_0044e900();

    FUN_00449710();
}

void __cdecl fnInvertPad(void)
{
    AI_PAD_lCurXValue = -AI_PAD_lCurXValue;
    AI_PAD_lCurYValue = -AI_PAD_lCurYValue;
}

void __cdecl fnRandomPad(void)
{
    float Test;

    Test = (float) (rand() *2);
    Test /= (float) RAND_MAX;
    AI_PAD_lCurXValue *= Test;
    AI_PAD_lCurYValue *= Test;
}

void fnIncDeltaTime(void)
{
	struct _stTimerCount stRealTimeCountTmp;
	unsigned long ulDeltaTime;

		TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle,&stRealTimeCountTmp);

		if ( stRealTimeCountTmp.m_ulHighPart == g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart )
		{
			ulDeltaTime = stRealTimeCountTmp.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
		}
		else
		{
			if ( stRealTimeCountTmp.m_ulLowPart >= g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart )
				ulDeltaTime = stRealTimeCountTmp.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
			else
			{
				ulDeltaTime = stRealTimeCountTmp.m_ulLowPart + (0xffffffff - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart + 1);
			}
		}

		if ( g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart >= ulDeltaTime )
				g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart -= ulDeltaTime;
		else
		{
				g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart -= ulDeltaTime;

				g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart--;
		}
}

void fn_vAnalyse3DOSSpecialInputActions(void)
{
    static char s_szLastKeys[256];
    struct HIE_tdstSuperObject_* hCamera;
    struct tdstNodeCamera_* p_stNodeCamera;
    unsigned char ucKey;

    ucKey = IPT_fn_ucScanForAnASCIIKey();
    if (ucKey)
    {
        memmove(s_szLastKeys + 1, s_szLastKeys, sizeof(s_szLastKeys) - 1);
        s_szLastKeys[0] = ucKey;
        if (!strncmp(s_szLastKeys, "esrever", strlen("esrever")))
        {
            struct tdstCineinfo_* hCineinfo = M_GetMSHandle(g_stEngineStructure.hCameraList.hFirstElementDyn->p_stSuperObjectCamera, Cineinfo);
            if (CAM_fn_bGetMirrorFlag(hCineinfo))
            {
                for (p_stNodeCamera = g_stEngineStructure.hCameraList.hFirstElementDyn; p_stNodeCamera; p_stNodeCamera = p_stNodeCamera->hNextBrotherDyn)
                    CAM_fn_vSetMirrorFlag(M_GetMSHandle(p_stNodeCamera->p_stSuperObjectCamera, Cineinfo), 0);
            }
            else
            {
                for (p_stNodeCamera = g_stEngineStructure.hCameraList.hFirstElementDyn; p_stNodeCamera; p_stNodeCamera = p_stNodeCamera->hNextBrotherDyn)
                    CAM_fn_vSetMirrorFlag(M_GetMSHandle(p_stNodeCamera->p_stSuperObjectCamera, Cineinfo), 1);
            }
        }
    }

    if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hScreenSnapShot) == 1)
    {
        fn_vSaveEngineClock();
        FUN_00464a20();
        fn_vLoadEngineClock();
    }

    if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hChooseLevel) == 1)
    {
        FUN_00444720();
        if (g_cChooseLevel >= 0)
            g_cChooseLevel = -1;
        else if (g_stEngineStructure.ucNumberOfLevels > 1)
            g_cChooseLevel = 0;
    }

    if (g_cChooseLevel > -1)
    {
        if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hChooseLevelUp) == 1)
            g_cChooseLevel = (char)((g_cChooseLevel + 1) % DAT_007db014);
        if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hChooseLevelDown) == 1)
            g_cChooseLevel = (char)((g_cChooseLevel + DAT_007db014 - 1) % DAT_007db014);
        if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hChooseLevelValidate) == 1)
        {
            DAT_005d2b30 = 0;
            DAT_00754e51 = 0;
            if (g_stEngineStructure.a_szLevelName[g_cChooseLevel][0])
            {
                SND_fn_vKillAllObjectSound();
                g_ucDisplayActivatedGendoors = 0;
                g_ucDisplayCenters = 0;
                g_ucDisplayWaypoints = 0;
                GAM_fn_vAskToChangeLevel(DAT_007d9e80[g_cChooseLevel], 1);
            }
        }
        if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hChooseLevelInvalidate) == 1)
            g_cChooseLevel = -1;
    }

    if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hDebugCamera) == 1 && g_stEngineStructure.h_DbgCamCharacter)
    {
        if (g_ucDebugCamera && !g_ucControlFrom2ndViewport)
        {
            g_ucControlFrom2ndViewport = 1;
            g_stEngineStructure.h_StdCamCaracter = g_stEngineStructure.h_DbgCamCharacter;
        }
        else if (++g_ucDebugCamera < g_stEngineStructure.hCameraList.lNumberOfElementsDyn)
        {
            g_ucControlFrom2ndViewport = 0;
            hCamera = fn_hGetDebugCamera(g_ucDebugCamera);
            if (hCamera)
            {
                CAM_fn_vAssignCameraToAViewport(0, hCamera);
                if (g_ucDebugCamera == 1)
                {
                    CAM_fn_vAssignCameraToAViewport(1, g_stEngineStructure.h_StdCamCaracter);
                    g_stEngineStructure.h_DbgCamCharacter = g_stEngineStructure.h_StdCamCaracter;
                }
                g_stEngineStructure.h_StdCamCaracter = fn_hGetDebugCamera(g_ucDebugCamera);
            }
            else
                g_ucDebugCamera = 0;
        }
        else
        {
            g_stEngineStructure.h_StdCamCaracter = g_stEngineStructure.h_DbgCamCharacter;
            CAM_fn_vAssignCameraToAViewport(0, g_stEngineStructure.h_StdCamCaracter);
            g_ucDebugCamera = 0;
        }
    }
}

void fn_vEngineReadInput(void)
{

    if (g_stEngineStructure.eInputMode == 0)
    {
        IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        fn_vAnalyse3DOSSpecialInputActions();
    }
}
