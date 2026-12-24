#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::sUnknownDS0::sUnknownDS0(void)
    : m_iFormat(sUnknownWav0::ms_iUnknown1), m_uiNbChannels(2), m_uiFrequency(44100), m_ucNbBits(16), m_uwNbBlockBytes(4), m_uiBufferFlags(DSBCAPS_GLOBALFOCUS)
{
}

usnd::sUnknownDS0::~sUnknownDS0(void)
{
}

bool usnd::FUN_00419c30(sUnknownDS0 *p_stParams)
{
    WAVEFORMATEX st_Format;

    memset(&st_Format, 0, sizeof(st_Format));
    st_Format.wFormatTag = WAVE_FORMAT_PCM;
    st_Format.nChannels = (WORD)p_stParams->m_uiNbChannels;
    st_Format.nSamplesPerSec = p_stParams->m_uiFrequency;
    st_Format.wBitsPerSample = p_stParams->m_ucNbBits;
    st_Format.nBlockAlign = st_Format.wBitsPerSample / 8 * st_Format.nChannels;
    st_Format.nAvgBytesPerSec = st_Format.nBlockAlign * st_Format.nSamplesPerSec;
    FUN_00425040(p_stParams->m_uiBufferFlags);
    return FUN_00424cc0(p_stParams->m_hWnd, &st_Format);
}

void usnd::FUN_00419cb0(void)
{
    FUN_004250a0();
    FUN_00424d70();
}

void usnd::FUN_00419cc0(void)
{
    fn_vDeleteOldSounds();
}
