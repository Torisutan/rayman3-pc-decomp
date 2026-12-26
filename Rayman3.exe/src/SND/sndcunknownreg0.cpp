#include "SND/sndcwavresdata.hpp"
#include "SND/sndcclassinfo.hpp"
#include "SND/sndcflowcontext.hpp"
#include "SND/sndcprogramresobj.hpp"
#include "SND/sndcrandomresdata.hpp"
#include "SND/sndcswitchresdata.hpp"
#include "SND/sndclink.hpp"

using namespace usnd;

usnd::CResInitMgr::CResInitMgr(void)
    : m_bUnknown0(false)
{
}

CResInitMgr &usnd::CResInitMgr::fs_roGetInst(void)
{
    static CResInitMgr sro_Inst;

    return sro_Inst;
}

bool usnd::CResInitMgr::f_bInit(void)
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
