#include "SND/sndcwavresdata.hpp"
#include "SND/sndcclassinfo.hpp"
#include "SND/sndcflowcontext.hpp"
#include "SND/sndcprogramresobj.hpp"
#include "SND/sndcrandomresdata.hpp"
#include "SND/sndcswitchresdata.hpp"
#include "SND/sndclink.hpp"

using namespace usnd;

usnd::CUnknownReg0::CUnknownReg0(void)
    : m_bUnknown0(false)
{
}

CUnknownReg0 &usnd::CUnknownReg0::fs_roGetInst(void)
{
    static CUnknownReg0 sro_Inst;

    return sro_Inst;
}

bool usnd::CUnknownReg0::FUN_00413af0(void)
{
    if (m_bUnknown0)
    {
        new CProgramResData;
        new CActorResData;
        new CEventResData;
        new CRandomResData;
        new CSwitchResData;
        CFlowContextManager::fs_roGetInst();
        CMicroManager::fs_roGetInst();
        new CPCWaveFileIdObj;
        new CPCWavResData;
    }
    return true;
}
