#ifndef SND_SNDDSOUND_HPP
#define SND_SNDDSOUND_HPP

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

struct tdstBufferDesc
{
    DWORD          dwSize;
    DWORD          dwFlags;
    DWORD          dwBufferBytes;
    DWORD          dwReserved;
    LPWAVEFORMATEX lpwfxFormat;
    GUID           guid3DAlgorithm;
};

extern "C" const GUID IID_IDirectSoundBuffer8;
extern "C" const GUID DS3DALG_NO_VIRTUALIZATION;
extern "C" HRESULT WINAPI DirectSoundCreate8(const GUID *p_stGuidDevice, IDirectSound **ppDS8, LPUNKNOWN pUnkOuter);

namespace usnd
{

void fn_vDSoundError(const char *cz_Function, long lResult);

long FUN_00424c80(float f_Volume);
long FUN_00424ca0(float f_Pan);

struct sUnknownDS0
{
    sUnknownDS0(void);
    ~sUnknownDS0(void);
    HWND           m_hWnd;
    int            m_iFormat;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
    unsigned int   m_uiBufferFlags;
};
bool FUN_00419c30(sUnknownDS0 *p_stParams);

struct sUnknownDS2
{
    sUnknownDS2(HWND hWnd);
    HWND           m_hWnd;
    int            m_iFormat;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
};

bool FUN_00412470(sUnknownDS2 *p_stParams);
void FUN_004124e0(void);
void FUN_00412500(void);
void FUN_00419cb0(void);

void FUN_00425040(unsigned int uiBufferFlags);
void FUN_004250a0(void);
void FUN_00419cc0(void);
bool FUN_00424cc0(HWND hWnd, WAVEFORMATEX *p_stFormat);
void FUN_00424d70(void);
IDirectSoundBuffer *FUN_00424d90(WAVEFORMATEX *p_stFormat, unsigned int uiFlags);
IDirectSoundBuffer *FUN_00424e30(WAVEFORMATEX *p_stFormat, unsigned int uiFlags, unsigned int uiSize);
bool FUN_00424f40(IDirectSoundBuffer *p_stBuffer, unsigned int uiPos, void *pv_Data, unsigned int uiSize);

inline bool fn_bIsPlaying(IDirectSoundBuffer *p_stBuffer)
{
    DWORD ulStatus;

    p_stBuffer->GetStatus(&ulStatus);
    return (ulStatus & DSBSTATUS_PLAYING) != 0;
}
inline bool fn_bSetVolume(IDirectSoundBuffer *p_stBuffer, float f_Volume)
{
    long lVolume = FUN_00424c80(f_Volume);
    long lResult = p_stBuffer->SetVolume(lVolume);

    if (lResult < 0)
    {
        fn_vDSoundError("SetVol", lResult);
        return false;
    }
    return true;
}
inline bool fn_bSetPan(IDirectSoundBuffer *p_stBuffer, float f_Pan)
{
    long lResult = p_stBuffer->SetPan(FUN_00424ca0(f_Pan));

    if (lResult < 0)
    {
        fn_vDSoundError("SetPan", lResult);
        return false;
    }
    return true;
}
inline bool fn_bSetFrequency(IDirectSoundBuffer *p_stBuffer, float f_Frequency)
{
    unsigned int uiFrequency = (unsigned int)f_Frequency;

    if (uiFrequency < DSBFREQUENCY_MIN)
        uiFrequency = DSBFREQUENCY_MIN;
    else if (uiFrequency > DSBFREQUENCY_MAX)
        uiFrequency = DSBFREQUENCY_MAX;
    return p_stBuffer->SetFrequency(uiFrequency) >= 0;
}
inline bool fn_bSetPos(IDirectSoundBuffer *p_stBuffer, unsigned int uiPos)
{
    return p_stBuffer->SetCurrentPosition(uiPos) >= 0;
}
inline unsigned int fn_uiGetPos(IDirectSoundBuffer *p_stBuffer)
{
    DWORD ulWrite = 0;
    DWORD ulPlay = 0;

    if (p_stBuffer->GetCurrentPosition(&ulPlay, &ulWrite) < 0)
        return 0;
    return ulPlay;
}
inline bool fn_bPlay(IDirectSoundBuffer *p_stBuffer, bool bLoop)
{
    return p_stBuffer->Play(0, 0, bLoop ? DSBPLAY_LOOPING : 0) >= 0;
}
}

#endif
