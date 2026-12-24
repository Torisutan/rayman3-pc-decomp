#ifndef SND_SNDSYSTEM_HPP
#define SND_SNDSYSTEM_HPP

#include <windows.h>

struct sUnknownDS1
{
    sUnknownDS1(HWND hWnd);
    HWND           m_hWnd;
    int            m_iFormat;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
    unsigned int   m_uiBufferTime;
    unsigned int   m_uiReadAheadTime;
};

void FUN_0040b430(const sUnknownDS1 *p_stParams);
void FUN_0040b4a0(void);
extern "C" void FUN_0040b4b0(void);

#endif
