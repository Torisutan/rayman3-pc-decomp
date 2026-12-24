#include <math.h>
#include "SND/sndcwavresdata.hpp"
#include "SND/sndclink.hpp"

using namespace usnd;

usnd::CWavResObj::~CWavResObj()
{
    if (m_pvHandle)
    {
        m_poSample->fv_vUnknownC(m_pvHandle);
        m_pvHandle = NULL;
    }
}

void usnd::CWavResObj::fv_vPlay(void)
{
    if (m_pvHandle)
        m_poSample->fv_bUnknown14(m_pvHandle);
}

bool usnd::CWavResObj::fv_bIsPlaying(void)
{
    if (!m_pvHandle)
        return false;
    return m_poSample->fv_bUnknown24(m_pvHandle);
}
