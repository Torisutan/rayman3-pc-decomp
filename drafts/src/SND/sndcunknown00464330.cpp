#include "SND/sndcunknown00464330.hpp"
#include "SND/sndclink.hpp"

CUnknownActor &CUnknownActor::FUN_00464340(void)
{
    static CUnknownActor o_Inst;
    return o_Inst;
}

bool CUnknownActor::FUN_00464390(void)
{
    if (m_bUnknown00)
    {
        new CProgramResData;
        new CActorResData;
        new CEventResData;
        CFlowContextManager::fs_roGetInst();
        CMicroManager::fs_roGetInst();
        new CPCWaveFileIdObj;
        new CPCWavResData;
    }
    return true;
}
