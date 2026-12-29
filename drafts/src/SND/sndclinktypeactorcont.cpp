#undef _DLL
#include <string.h>
#include "SND/sndclink.hpp"
#include "SND/sndcidobjloader.hpp"
#include "SND/snddatadirectory.hpp"

using namespace usnd;

RollOffParam CLinkTypeActorCont::moACPRolloff;
CRolloffParam CLinkTypeActorCont::moRolloff(10.0f, 100.0f, -100.0f);

static int DAT_005cfd04;

SndReal fn_s32GhostObjectCoordinate(long l_Object);
unsigned char fn_u8GhostObjectReverb(long l_Object);
void fn_vGhostObjectExtraCoef(long l_Object, SND_tduRefEvt u_Event, SndReal *pr_Pitch, SndReal *pr_Pan, SndReal *pr_Vol);
long fn_s32GhostObjectSwitch(long l_Object, long l_TypeSwitch);
SndBool fn_bGhostObjectLink(long l_Object, long l_Micro);
int fn_bObjectPosition(int s32_Unused0, int s32_Unused1, struct _stVector *pst_Vector);
int fn_bGhostObjectLinkBis(int s32_Unused0, int s32_Unused1, int s32_Unused2);
int fn_bGhostObjectRollOff(int s32_Unused0, int s32_Unused1, struct _RollOffParam *pst_RollOff);
int fn_bGhostObjectInfo(int s32_Unused0, int s32_Unused1, char *pch_String, int s32_Size);

SndReal fn_s32GhostObjectCoordinate(long l_Object)
{
    return 0;
}

unsigned char fn_u8GhostObjectReverb(long l_Object)
{
    return 0;
}

void fn_vGhostObjectExtraCoef(long l_Object, SND_tduRefEvt u_Event, SndReal *pr_Pitch, SndReal *pr_Pan, SndReal *pr_Vol)
{
}

long fn_s32GhostObjectSwitch(long l_Object, long l_TypeSwitch)
{
    return 0;
}

SndBool fn_bGhostObjectLink(long l_Object, long l_Micro)
{
    return 1;
}

int fn_bObjectPosition(int s32_Unused0, int s32_Unused1, struct _stVector *pst_Vector)
{
    int b_Answer = 0;

    if (pst_Vector)
    {
        pst_Vector->f32x = 0.0f;
        pst_Vector->f32y = 0.0f;
        pst_Vector->f32z = 0.0f;
        b_Answer = 1;
    }
    return b_Answer;
}

int fn_bGhostObjectLinkBis(int s32_Unused0, int s32_Unused1, int s32_Unused2)
{
    return 1;
}

int fn_bGhostObjectRollOff(int s32_Unused0, int s32_Unused1, struct _RollOffParam *pst_RollOff)
{
    int b_Answer = 0;

    if (pst_RollOff)
    {
        pst_RollOff->rDistBackGround = 0;
        pst_RollOff->rDistSatur = 0;
        pst_RollOff->ucBackgroundVol = 0;
        b_Answer = 1;
    }
    return b_Answer;
}

int fn_bGhostObjectInfo(int s32_Unused0, int s32_Unused1, char *pch_String, int s32_Size)
{
    return strncpy(pch_String, "Nul string", s32_Size) != NULL;
}

static const tdstAllRetObjectSound gst_IGhostActor =
{
    fn_s32GhostObjectCoordinate, fn_s32GhostObjectCoordinate, fn_s32GhostObjectCoordinate,
    fn_s32GhostObjectCoordinate, fn_s32GhostObjectCoordinate, fn_s32GhostObjectCoordinate,
    fn_u8GhostObjectReverb,
    fn_vGhostObjectExtraCoef,
    fn_s32GhostObjectSwitch,
    fn_bGhostObjectLink,
    fn_bObjectPosition,
    fn_bObjectPosition,
    fn_bGhostObjectLinkBis,
    fn_bGhostObjectRollOff,
    fn_bGhostObjectInfo
};

extern "C" long __stdcall SND_fn_s32AddVolumeLineSound(void);

CLinkTypeActorCont::CLinkTypeActorCont()
{
    m_poStandardActorResData = NULL;
    m_poMusicActorResData = NULL;
    m_poMusicProgramResData = NULL;
}

unsigned char CLinkTypeActorCont::mfn_bInitActorResData(void)
{
    char szDataPath[1024];

    if (m_poMusicActorResData != NULL)
        return 1;

    if (!SND_fn_bResolveFileName("themeprog.hxc", szDataPath))
        if (!SND_fn_bResolveFileName("themeprog.hxb", szDataPath))
            if (!SND_fn_bResolveFileName("drivers\\themeprog.hxb", szDataPath))
                SND_fn_bResolveFileName("drivers\\themeprog.hxc", szDataPath);

    if (!DAT_005d0818.f_bLoadBank(szDataPath))
        return 0;

    usnd::CUUID oId2Load[2];

    oId2Load[0] = usnd::CUUID("2ACB4039-11EC-579D");
    oId2Load[1] = usnd::CUUID("2ACA41B9-C913-8EA1");
    DAT_005d0818.f_vPreloadObjects(&oId2Load[0], 2);

    m_poMusicActorResData = (CActorResData *)DAT_005d0818.f_poLoadIdObj(oId2Load[0]);
    m_poMusicProgramResData = (CResData *)DAT_005d0818.f_poLoadIdObj(oId2Load[1]);
    if (m_poMusicActorResData == NULL || m_poMusicProgramResData == NULL)
        return 0;

    m_poStandardActorResData = (CActorResData *)CClassFactory::fs_roGetInst().f_poCreateObj("CActorResData");
    mfn_s32AddActorType(SND_fn_s32AddVolumeLineSound(), NULL);

    DAT_005d0818.f_vClearIndex();
    DAT_005d0818.fv_FlushCache();
    return 1;
}

static inline int fn_bUnknownInlinedIsComplete(const tdstAllRetObjectSound *pst_IActor)
{
    return pst_IActor
        && pst_IActor->X && pst_IActor->Y && pst_IActor->Z
        && pst_IActor->VX && pst_IActor->VY && pst_IActor->VZ
        && pst_IActor->REVERB && pst_IActor->ExtraCoef && pst_IActor->Switch && pst_IActor->MicroLink
        && pst_IActor->pfnPosition && pst_IActor->pfnVelocity && pst_IActor->pfnMicroLink
        && pst_IActor->pfnRollOff && pst_IActor->pfnInfo;
}

int CLinkTypeActorCont::mfn_s32AddActorType(int s32_VolId, const tdstAllRetObjectSound *pst_IActor)
{
    char  szVolume[256];
    int   s32_Answer = -1;
    CVar *po_Volume;
    const tdstAllRetObjectSound *pst_Interface = &gst_IGhostActor;

    if (fn_bUnknownInlinedIsComplete(pst_IActor))
        pst_Interface = pst_IActor;

    fn_bGetVolumeLineModifierString(s32_VolId, szVolume, sizeof(szVolume));
    po_Volume = CGlobalVarAccess::fs_roGetInst().fv_poGetVar(szVolume);
    if (po_Volume)
    {
        CLinkTypeActor *po_Type = new CLinkTypeActor(*(TTypedVar<float> *)po_Volume, DAT_005cfd04, s32_VolId, pst_Interface);

        if (po_Type)
        {
            insert(spair<const int, CLinkTypeActor *>(DAT_005cfd04, po_Type));
            s32_Answer = DAT_005cfd04;
        }
        DAT_005cfd04++;
    }
    return s32_Answer;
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

        for (iterator it = begin(); it != end(); it++)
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
