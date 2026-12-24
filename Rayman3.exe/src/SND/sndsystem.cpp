#include "SND/sndcwavresdata.hpp"
#include "SND/sndcclassinfo.hpp"
#include "SND/sndsystem.hpp"

using namespace usnd;

sUnknownDS1::sUnknownDS1(HWND hWnd)
    : m_hWnd(hWnd), m_iFormat(1), m_uiNbChannels(2), m_uiFrequency(44100), m_ucNbBits(16), m_uwNbBlockBytes(4), m_uiBufferTime(100), m_uiReadAheadTime(600)
{
}

void FUN_0040b430(const sUnknownDS1 *p_stParams)
{
    CUnknownReg0::fs_roGetInst().FUN_00413af0();
    CPCStreamWavResObj::FUN_00412af0(p_stParams->m_uiBufferTime);
    CPCStreamWavResObj::FUN_00412b00(p_stParams->m_uiReadAheadTime);

    sUnknownDS2 st_Params(p_stParams->m_hWnd);

    st_Params.m_iFormat = p_stParams->m_iFormat;
    st_Params.m_uiNbChannels = p_stParams->m_uiNbChannels;
    st_Params.m_uiFrequency = p_stParams->m_uiFrequency;
    st_Params.m_ucNbBits = p_stParams->m_ucNbBits;
    st_Params.m_uwNbBlockBytes = p_stParams->m_uwNbBlockBytes;
    FUN_00412470(&st_Params);
}

void FUN_0040b4a0(void)
{
    FUN_004124e0();
}

extern "C" void FUN_0040b4b0(void)
{
    FUN_00412500();
}
