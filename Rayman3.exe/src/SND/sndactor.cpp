#include <stdio.h>
#include <string.h>
#include "SND/sndclink.hpp"

#include "SND/sndpostponedplay.hpp"

#include "SND/sndcclassinfo.hpp"
#include "SND/sndsystem.hpp"

struct SND_tdstInitStruct
{
    HINSTANCE hProcessInstance;
    HWND      hMainWindow;
    HANDLE    hMutexDX;
};

usnd::streebase::sTreeLink usnd::streebase::_NilElmt = { NULL, NULL, NULL, usnd::streebase::_Black };

extern "C" int __stdcall SND_fn_bResolveFileName(const char *czName, char *czPath);
extern "C" long SND_fn_iTestInitSound(void);
#include "SND/sndcwavresdata.hpp"
extern "C" void SND_fn_vSynchroSound(void);
extern "C" void __stdcall SND_fn_vClearLastTheme(void);

static char gs_czIni[] = "dll\\SND_CPA.INI";
static char gs_czNone[] = "None";
static char gs_czOptions[] = "Options";
static char gs_czSatur[] = "SXD_DIST_SATUR";
static char gs_czBack[] = "SXD_DIST_BACK";
int g_pauseCnt;
bool DAT_005cfd08;

extern "C" int SND_fn_iInitSound(SND_tdstInitStruct *pInitStruct)
{
    usnd::CResInitMgr::fs_roGetInst().f_bInit();
    if (!DAT_005cfd08)
    {
        sUnknownDS1 st_Params(pInitStruct->hMainWindow);

        st_Params.m_iFormat = usnd::sUnknownWav0::ms_iUnknown1;
        st_Params.m_uiNbChannels = 2;
        st_Params.m_uiFrequency = 44100;
        st_Params.m_ucNbBits = 16;
        st_Params.m_uwNbBlockBytes = 4;
        st_Params.m_uiBufferTime = 150;
        st_Params.m_uiReadAheadTime = 600;
        FUN_0040b430(&st_Params);

        RollOffParam st_RollOff = { 8 << 16, 64 << 16, 0 };
        char cz_Path[1024];

        if (SND_fn_bResolveFileName(gs_czIni, cz_Path))
        {
            char  cz_Value[1024];
            float f_Value;

            GetPrivateProfileString(gs_czOptions, gs_czSatur, gs_czNone, cz_Value, sizeof(cz_Value) - 1, cz_Path);
            if (strcmp(cz_Value, gs_czNone))
            {
                sscanf(cz_Value, "%f", &f_Value);
                st_RollOff.rDistSatur = (SndReal)(f_Value * 65536.0f);
            }
            GetPrivateProfileString(gs_czOptions, gs_czBack, gs_czNone, cz_Value, sizeof(cz_Value) - 1, cz_Path);
            if (strcmp(cz_Value, gs_czNone))
            {
                sscanf(cz_Value, "%f", &f_Value);
                st_RollOff.rDistBackGround = (SndReal)(f_Value * 65536.0f);
            }
        }

        CLinkTypeActorCont &ro_Cont = CLinkTypeActorCont::mfn_roGetInstance();

        ro_Cont.mfn_vSetDefaultRolloff(&st_RollOff);
        CLinkTypeActorCont::mfn_roGetInstance().mfn_bInitActorResData();
        DAT_005cfd08 = true;
    }
    return 3;
}

extern "C" long SND_fn_iTestInitSound(void)
{
    return DAT_005cfd08 ? 3 : -1;
}

extern "C" long SND_fn_iDesInitSound(void)
{
    FUN_0040b4a0();
    return 3;
}

extern "C" void __stdcall SND_fn_vGetDefaultRollOff(RollOffParam *rolloff)
{
    CLinkTypeActorCont::mfn_roGetInstance();
    rolloff->rDistSatur = CLinkTypeActorCont::moACPRolloff.rDistSatur;
    rolloff->rDistBackGround = CLinkTypeActorCont::moACPRolloff.rDistBackGround;
    rolloff->ucBackgroundVol = CLinkTypeActorCont::moACPRolloff.ucBackgroundVol;
}

extern "C" void __stdcall SND_fn_vSetDefaultRollOff(RollOffParam *rolloff)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_vSetDefaultRolloff(rolloff);
}

extern "C" long SND_fn_lAddObjectTypeSound2(tdstAllRetObjectSound *pst_IActor, long s32_VolId)
{
    return CLinkTypeActorCont::mfn_roGetInstance().mfn_s32AddActorType(s32_VolId, pst_IActor);
}

void SND_fn_vScanActor(void)
{
    CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
    CLinkTypeActorCont::iterator it_Type;

    for (it_Type = ro_TypeActorCont.begin(); it_Type != ro_TypeActorCont.end(); it_Type++)
    {
        for (CLinkActor *poActor = (*it_Type).second->m_oActors.m_poNext; poActor; poActor = poActor->m_poNext)
        {
            for (CExtraEventActor *poEEActor = poActor->m_oExtraActors.m_poNext; poEEActor; poEEActor = poEEActor->m_poNext)
                poEEActor->mpoActorObj->fv_vExecCmd(1101, NULL);
        }
    }
}

extern "C" void SND_fn_vKillObjectSound2(long s32_ObjectId, long s32_TypeId)
{
    CLinkTypeActor *poType;

    poType = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
    if (poType)
        poType->mfn_bExecuteActorInTypeActorInstance(1, s32_ObjectId);
}

extern "C" void SND_fn_vKillAllObjectTypeSound(long s32_TypeId)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(2, s32_TypeId);
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(1, s32_TypeId);
}

extern "C" void SND_fn_vPauseAllObjectTypeSound(long s32_TypeId)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(2, s32_TypeId);
}

extern "C" void SND_fn_vResumeAllObjectTypeSound(long s32_TypeId)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(3, s32_TypeId);
}

extern "C" void SND_fn_vPauseSound(void)
{
    if (g_pauseCnt == 0)
    {
        SND_fn_vPauseAllObjectTypeSound(-2);
        if (SND_fn_iTestInitSound() == 3)
            FUN_0040b4b0();
    }
    g_pauseCnt++;
}

extern "C" void SND_fn_vResumeSound(void)
{
    g_pauseCnt--;
    if (g_pauseCnt <= 0)
    {
        g_pauseCnt = 0;
        SND_fn_vResumeAllObjectTypeSound(-2);
        if (SND_fn_iTestInitSound() == 3)
            FUN_0040b4b0();
    }
}

extern "C" void __stdcall SND_fn_vKillAllObjectSound(void)
{
    PostponedPlay::fs_vEmpty();
    SND_fn_vSynchroSound();
    SND_fn_vPauseSound();
    SND_fn_vKillAllObjectTypeSound(-2);
    for (CExtraEventActor::ss32CurrentRefreshChannel = 0; CExtraEventActor::ss32CurrentRefreshChannel < 5; CExtraEventActor::ss32CurrentRefreshChannel++)
    {
        SND_fn_vSynchroSound();
        SND_fn_vSynchroSound();
    }
    CSoundSemaphoreCont::mfn_roGetInstance().mfn_vDelete();
    SND_fn_vScanActor();
    SND_fn_vClearLastTheme();
    g_pauseCnt = 0;
}
