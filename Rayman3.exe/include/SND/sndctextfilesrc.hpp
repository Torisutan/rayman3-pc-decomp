#ifndef SND_SNDCTEXTFILESRC_HPP
#define SND_SNDCTEXTFILESRC_HPP

#include <windows.h>
#include "SND/sstring.hpp"

#define M_MIN(a, b) ((a) < (b) ? (a) : (b))

class CTextFile
{
public:
    enum { E_INVALID_SIZE = 0xFFFFFFFF };

    CTextFile(const char *pch_FilePath) : mostringName(pch_FilePath), m_hFile(INVALID_HANDLE_VALUE)
    {
        if (mostringName.length())
            m_hFile = CreateFile(mostringName.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_ARCHIVE, NULL);
    }
    ~CTextFile()
    {
        if (m_hFile != INVALID_HANDLE_VALUE)
            CloseHandle(m_hFile);
    }
    unsigned int mfn_dwGetSize(void)
    {
        unsigned int dw_Size = (unsigned int)E_INVALID_SIZE;

        if (m_hFile != INVALID_HANDLE_VALUE)
            dw_Size = GetFileSize(m_hFile, NULL);
        return dw_Size;
    }
    usnd::sstring mostringName;
    HANDLE        m_hFile;
    int           eState;
};

class CTextFileSrc : public CTextFile
{
public:
    enum { E_BUFFER_SIZE = 1024 };

    CTextFileSrc(const char *pch_FilePath);
    bool mfn_bRead(void *p_Buffer);
    char *mfn_pchParseChar(void) const;
    void mfn_vAdvance(char *pch_StringNext, unsigned int dw_Size)
    {
        if (mpchCurrent < mpchBuffer2 && pch_StringNext >= mpchBuffer2)
            mfn_bRead(mpchBuffer1);

        if (pch_StringNext == mpchBufferEnd)
        {
            mfn_bRead(mpchBuffer2);
            pch_StringNext = mpchBuffer1;
        }

        mpchCurrent = pch_StringNext;
        mdwPosition += dw_Size;
    }
    bool mfn_bIsEndOfLine(void) const { return *mpchCurrent == '\n' || *mpchCurrent == '\r'; }
    bool mfn_bRead(usnd::sstring &ro_Sentence);
    int          eCTextFileSrc;
    char        *mpchBuffer1;
    char        *mpchBuffer2;
    char        *mpchBufferEnd;
    char         mchBuffer[2 * E_BUFFER_SIZE];
    char        *mpchCurrent;
    unsigned int mdwPosition;
};

#endif
