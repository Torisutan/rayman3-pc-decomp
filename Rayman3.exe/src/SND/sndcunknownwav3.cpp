#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CUnknownPool<CUnknownWav3> usnd::CUnknownWav3::ms_oPool;

bool usnd::CUnknownWav3::fv_bUnknownC(bool bUnknown)
{
    if (!fn_bIsPlaying(m_p_stBuffer) && !bUnknown)
        return false;
    if (fn_bSetPan(m_p_stBuffer, m_fPan) && CUnknownWav13::fv_bUnknownC(bUnknown))
        return true;
    return false;
}
