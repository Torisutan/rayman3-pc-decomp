#include "SND/sndclink.hpp"

#include "SND/sndpostponedplay.hpp"

extern void FUN_0040b4a0(void);
extern "C" long SND_fn_iTestInitSound(void);
extern "C" void FUN_0040b4b0(void);
extern "C" void SND_fn_vSynchroSound(void);
extern "C" void __stdcall SND_fn_vClearLastTheme(void);

int g_pauseCnt;

extern "C" long SND_fn_lAddObjectTypeSound2(tdstAllRetObjectSound *pst_IActor, long s32_VolId)
{
    return CLinkTypeActorCont::mfn_roGetInstance().mfn_s32AddActorType(s32_VolId, pst_IActor);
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
