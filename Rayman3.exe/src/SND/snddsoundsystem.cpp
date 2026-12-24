#include "SND/sndcwavresdata.hpp"
#include "SND/sndthread.hpp"

using namespace usnd;

extern "C" void FUN_00401100(void);

usnd::sUnknownDS2::sUnknownDS2(HWND hWnd)
    : m_hWnd(hWnd), m_iFormat(1), m_uiNbChannels(2), m_uiFrequency(44100), m_ucNbBits(16), m_uwNbBlockBytes(4)
{
}

bool usnd::FUN_00412470(sUnknownDS2 *p_stParams)
{
    usnd_uiInitTimers();
    FUN_00401100();
    CUnknownSmp8::FUN_0041a1a0();

    sUnknownDS0 st_Params;

    st_Params.m_hWnd = p_stParams->m_hWnd;
    st_Params.m_iFormat = p_stParams->m_iFormat;
    st_Params.m_uiNbChannels = p_stParams->m_uiNbChannels;
    st_Params.m_uiFrequency = p_stParams->m_uiFrequency;
    st_Params.m_ucNbBits = p_stParams->m_ucNbBits;
    st_Params.m_uwNbBlockBytes = p_stParams->m_uwNbBlockBytes;
    return FUN_00419c30(&st_Params);
}

void usnd::FUN_004124e0(void)
{
    FUN_00419cb0();
    CUnknownSmp8::FUN_0041a1b0();
    FUN_00401100();
    usnd_uiDesinitTimers();
}

void usnd::FUN_00412500(void)
{
    CUnknownSmp8::FUN_00419e30();
    FUN_00419cc0();
    usnd_vUpdateTimers();
}
