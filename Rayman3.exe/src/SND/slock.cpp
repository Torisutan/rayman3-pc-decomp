#include "SND/sndflow.hpp"
#include "SND/sndthread.hpp"
#include "SND/slock.hpp"

using namespace usnd;

unsigned int usnd::CLockitMgr::FUN_00412000(void)
{
    if (!m_uiCritSect)
        m_uiCritSect = usnd_uiCreateCritSect();
    return m_uiCritSect;
}

static CLockitMgr oLockitMgr;

usnd::_Lockit::_Lockit(void)
{
    usnd_vEnterCritSect(oLockitMgr.FUN_00412000());
}

usnd::_Lockit::~_Lockit()
{
    usnd_vLeaveCritSect(oLockitMgr.FUN_00412000());
}
