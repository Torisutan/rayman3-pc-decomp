#ifndef SND_SSTRING_HPP
#define SND_SSTRING_HPP

#include <string.h>
#include "SND/smap.hpp"

namespace usnd
{
struct sstring
{
    static char *ms_szEmpty;

    sstring(void) { m_pcData = ms_szEmpty; }
    sstring(const char *czData) { _Init(czData, strlen(czData)); }
    sstring(const char *czData, unsigned int uiSize)
    {
        _Init(czData, uiSize);
        if (uiSize > 0)
            m_pcData[uiSize] = 0;
    }
    sstring(const sstring &roString) { _Init(roString.c_str(), roString.length()); }
    ~sstring()
    {
        if (m_pcData != ms_szEmpty)
            usnd_free(m_pcData);
    }
    const char *c_str(void) const { return m_pcData; }
    unsigned short length(void) const
    {
        if (m_pcData)
            return strlen(m_pcData);
        else
            return 0;
    }
    unsigned int size(void) const { return (unsigned short)(m_pcData ? strlen(m_pcData) : 0); }

    sstring f_oUnknownSubString(unsigned int uiPos, unsigned int uiNb) const { return sstring(m_pcData + uiPos, uiNb); }

    void AttachBuffer(char *szBuffer)
    {
        if (m_pcData != ms_szEmpty)
            usnd_free(m_pcData);
        if (!szBuffer)
            m_pcData = ms_szEmpty;
        else
            m_pcData = szBuffer;
    }
    sstring &operator=(const sstring &roString)
    {
        assign(roString.m_pcData, roString.size());
        return *this;
    }
    sstring &operator=(const char *czData)
    {
        assign(czData, strlen(czData));
        return *this;
    }
    bool empty(void) const { return m_pcData == ms_szEmpty; }
    sstring &operator+=(const sstring &roString) { return *this += roString.c_str(); }
    sstring &operator+=(const char *czData)
    {
        unsigned int uiSize = strlen(czData);

        if (uiSize)
        {
            unsigned int uiLength = length();
            char        *szBuffer = (char *)usnd_malloc(uiLength + uiSize + 1);

            usnd_memcpy(szBuffer, m_pcData, uiLength);
            usnd_memcpy(szBuffer + uiLength, czData, uiSize + 1);
            AttachBuffer(szBuffer);
        }
        return *this;
    }
    void assign(const char *czData, unsigned int uiSize)
    {
        char *pcOld = m_pcData;

        _Init(czData, uiSize);
        if (pcOld != ms_szEmpty)
            usnd_free(pcOld);
    }
    bool FUN_00413000(const sstring &roString) const;
    bool operator<(const sstring &roString) const
    {
        if (roString.m_pcData == ms_szEmpty)
            return false;
        if (m_pcData == ms_szEmpty)
            return true;
        return strcmp(m_pcData, roString.m_pcData) < 0;
    }
    void _Init(const char *czData, unsigned int uiSize)
    {
        if (uiSize == 0)
            m_pcData = ms_szEmpty;
        else
        {
            m_pcData = (char *)usnd_malloc(uiSize + 1);
            usnd_memcpy(m_pcData, czData, uiSize + 1);
        }
    }

    char *m_pcData;
};

inline bool operator==(const sstring &roLeft, const sstring &roRight)
{
    if (roLeft.c_str() == sstring::ms_szEmpty)
        return roRight.c_str() == sstring::ms_szEmpty;
    if (roRight.c_str() == sstring::ms_szEmpty)
        return false;
    return strcmp(roLeft.c_str(), roRight.c_str()) == 0;
}

inline bool operator!=(const sstring &roLeft, const sstring &roRight)
{
    return !(roLeft == roRight);
}

inline bool operator>(const sstring &roLeft, const sstring &roRight)
{
    return roRight < roLeft;
}

inline bool operator<=(const sstring &roLeft, const sstring &roRight)
{
    return !(roRight < roLeft);
}

inline bool operator>=(const sstring &roLeft, const sstring &roRight)
{
    return !(roLeft < roRight);
}

inline sstring operator+(const sstring &roLeft, const sstring &roRight)
{
    unsigned int uiLeft = roLeft.length();
    unsigned int uiRight = roRight.length();
    char        *szBuffer = (char *)usnd_malloc(uiLeft + uiRight + 1);
    sstring      oResult;

    usnd_memcpy(szBuffer, roLeft.c_str(), uiLeft);
    usnd_memcpy(szBuffer + uiLeft, roRight.c_str(), uiRight + 1);
    oResult.AttachBuffer(szBuffer);
    return oResult;
}
}

#endif
