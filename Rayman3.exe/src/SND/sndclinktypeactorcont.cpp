#undef _DLL
#include <string.h>
#include "SND/sndclink.hpp"

extern "C" long __stdcall SND_fn_s32AddVolumeLineSound(void);

CLinkTypeActorCont::CLinkTypeActorCont()
{
    m_poStandardActorResData = NULL;
    m_poMusicActorResData = NULL;
    m_poMusicProgramResData = NULL;
}

CLinkTypeActor *CLinkTypeActorCont::mfn_poGetActorTypeFromId(int s32_TypeId)
{
    CLinkTypeActor *po_Answer = NULL;
    iterator oIt;

    oIt = find(s32_TypeId);
    if (oIt != end())
        po_Answer = (*oIt).second;
    return po_Answer;
}

unsigned char CLinkTypeActorCont::mfn_bExecuteActorType(int s32_Cmd, int s32_TypeId)
{
    unsigned char b_Answer = 0;

    if (s32_TypeId != -2)
    {
        iterator it = find(s32_TypeId);
        if (it != end())
            b_Answer = (*it).second->mfn_bExecuteActorInTypeActorInstance(s32_Cmd, -2);
    }
    else
    {
        usnd::slist<int> o_Types;
        iterator it;

        for (it = begin(); it != end(); it++)
            o_Types.push_back((*it).first);
        b_Answer = FUN_0040a8e0(s32_Cmd, o_Types);
    }
    return b_Answer;
}

unsigned char CLinkTypeActorCont::FUN_0040a8e0(int s32_Cmd, usnd::slist<int> &ro_Types)
{
    unsigned char b_Answer = 0;

    if (!ro_Types.empty())
    {
        usnd::slist<int>::iterator it;

        b_Answer = 1;
        for (it = ro_Types.begin(); it != ro_Types.end(); it++)
        {
            b_Answer = mfn_bExecuteActorType(s32_Cmd, *it) && b_Answer;
            if (*it == -2)
                break;
        }
    }
    return b_Answer;
}

void CLinkTypeActorCont::mfn_vSynchroActorInstance(void)
{
    iterator it;

    for (it = begin(); it != end(); it++)
        (*it).second->mfn_vSynchronizeActorInTypeActorInstance();
}

void CLinkTypeActorCont::mfn_vSetDefaultRolloff(const RollOffParam *pst_RollOff)
{
    moACPRolloff.rDistSatur = pst_RollOff->rDistSatur;
    moACPRolloff.rDistBackGround = pst_RollOff->rDistBackGround;
    moACPRolloff.ucBackgroundVol = 0;
    moRolloff.m_fSaturationDistance = (float)pst_RollOff->rDistSatur / 65536.0f;
    moRolloff.m_fStabilisationDistance = (float)pst_RollOff->rDistBackGround / 65536.0f;
    moRolloff.m_fStabilisationVolume = int2dB(0);
}

CLinkTypeActorCont &CLinkTypeActorCont::mfn_roGetInstance(void)
{
    static CLinkTypeActorCont o_LinkTypeActorCont;

    return o_LinkTypeActorCont;
}

CLinkTypeActorCont::~CLinkTypeActorCont()
{
}
