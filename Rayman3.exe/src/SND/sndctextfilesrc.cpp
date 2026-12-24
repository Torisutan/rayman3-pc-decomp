#undef _DLL
#include <string.h>
#include "SND/sndctextfilesrc.hpp"

using namespace usnd;

CTextFileSrc::CTextFileSrc(const char *pch_FilePath) : CTextFile(pch_FilePath)
{
    mpchBuffer1 = &mchBuffer[0];
    mpchBuffer2 = &mchBuffer[E_BUFFER_SIZE];
    mpchBufferEnd = &mchBuffer[2 * E_BUFFER_SIZE];
    mdwPosition = 0;
    mpchCurrent = mpchBuffer1;
    if (mfn_bRead(mpchBuffer1))
        mfn_bRead(mpchBuffer2);
}

bool CTextFileSrc::mfn_bRead(void *p_Buffer)
{
    bool b_Answer = false;

    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        DWORD dw_Read;

        ReadFile(m_hFile, p_Buffer, E_BUFFER_SIZE, &dw_Read, NULL);
        b_Answer = dw_Read == E_BUFFER_SIZE;
    }
    return b_Answer;
}

char *CTextFileSrc::mfn_pchParseChar(void) const
{
    char *pch_SlashR;
    char *pch_SlashN;
    char *pch_Answer;

    pch_SlashN = strchr(mpchCurrent, '\n');
    pch_SlashR = strchr(mpchCurrent, '\r');

    pch_Answer = NULL;
    if (pch_SlashN != mpchCurrent && pch_SlashR != mpchCurrent)
    {
        if (!pch_SlashN && !pch_SlashR)
            pch_Answer = mpchBufferEnd;
        else if (!pch_SlashN)
            pch_Answer = pch_SlashR;
        else if (!pch_SlashR)
            pch_Answer = pch_SlashN;
        else
            pch_Answer = M_MIN(pch_SlashN, pch_SlashR);

        pch_Answer = M_MIN(pch_Answer, mpchBufferEnd);
    }
    return pch_Answer;
}

bool CTextFileSrc::mfn_bRead(sstring &ro_Sentence)
{
    char        *pch_StringNext;
    unsigned int dw_Size;
    bool         b_Answer = false;

    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        ro_Sentence = "";
        while (!b_Answer && mdwPosition < mfn_dwGetSize())
        {
            pch_StringNext = mfn_pchParseChar();
            if (pch_StringNext)
            {
                dw_Size = pch_StringNext - mpchCurrent;
                sstring o_String(mpchCurrent, dw_Size);

                ro_Sentence += o_String;
            }
            else
            {
                dw_Size = 1;
                pch_StringNext = mpchCurrent + 1;
            }

            mfn_vAdvance(pch_StringNext, dw_Size);
            b_Answer = !ro_Sentence.empty() && mfn_bIsEndOfLine();
        }
    }
    return b_Answer;
}
