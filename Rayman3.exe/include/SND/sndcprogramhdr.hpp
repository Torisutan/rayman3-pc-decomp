#ifndef SND_SNDCPROGRAMHDR_HPP
#define SND_SNDCPROGRAMHDR_HPP

#include "SND/smap.hpp"
#include "SND/sstring.hpp"
#include "SND/sndvar.hpp"

namespace usnd
{

typedef smap<const char *, unsigned int, CStringIsLess> CHandlerMap;

class CProgramHdr
{
public:
    CProgramHdr(void);
    void f_vSetDefaultValues(void);
    void f_vInitHandlers(unsigned char *p_ucProgram);
    unsigned int f_uiGetNbHandlers(void) { return m_oHandlerIds.size(); }
    unsigned int f_uiGetHandlerId(const char *pcName)
    {
        CHandlerMap::iterator it;

        it = m_oHandlerIds.find(pcName);

        if (it == m_oHandlerIds.end())
            return f_uiGetNbHandlers();
        else
            return (*it).second;
    }
    unsigned int m_uiConstHdrSize;
    unsigned int m_uiSectionNb;
    unsigned int m_uiMainStackSize;
    unsigned int m_uiInitStackSize;
    unsigned int m_uiDestrStackSize;
    unsigned int m_uiHdlrNb;
    unsigned int m_uiLocalFnNb;
    unsigned int m_uiProgVarSize;
    unsigned int m_uiConstVarPos;
    unsigned int m_uiConstVarSize;
    unsigned int m_uiDestrCodePos;
    unsigned int m_uiDestrCodeSize;
    unsigned int m_uiInitCodePos;
    unsigned int m_uiInitCodeSize;
    unsigned int m_uiMainPos;
    unsigned int m_uiMainSize;
    unsigned int m_uiFnDescrPos;
    unsigned int m_uiFnDescrSize;
    unsigned int m_uiPrivCodePos;
    unsigned int m_uiPrivCodeSize;
    unsigned int m_uiVarDescrPos;
    unsigned int m_uiVarDescrSize;
    unsigned int m_uiPreDestrCodePos;
    unsigned int m_uiPreDestrCodeSize;
    unsigned int m_uiObjectVarNb;
    CHandlerMap  m_oHandlerIds;
    int          m_aiStdHandlerIds[33];
};
}

#endif
