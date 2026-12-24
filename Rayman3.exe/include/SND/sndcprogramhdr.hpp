#ifndef SND_SNDCPROGRAMHDR_HPP
#define SND_SNDCPROGRAMHDR_HPP

#include "SND/smap.hpp"
#include "SND/sstring.hpp"

namespace usnd
{

typedef smap<sstring, unsigned int, less<sstring> > CHandlerMap;

class CProgramHdr
{
public:
    CProgramHdr(void);
    void f_vSetDefaultValues(void);
    unsigned int m_uiUnknown00;
    unsigned int m_uiUnknown04;
    unsigned int m_uiMainStackSize;
    unsigned int m_uiConstrStackSize;
    unsigned int m_uiDestrStackSize;
    unsigned int m_uiNbHandlers;
    unsigned int m_uiNbFns;
    unsigned int m_uiGlobalsSize;
    unsigned int m_uiStringsPos;
    unsigned int m_uiStringsSize;
    unsigned int m_uiDestrPos;
    unsigned int m_uiDestrSize;
    unsigned int m_uiConstrPos;
    unsigned int m_uiConstrSize;
    unsigned int m_uiMainPos;
    unsigned int m_uiMainSize;
    unsigned int m_uiHandlersPos;
    unsigned int m_uiHandlersSize;
    unsigned int m_uiUnknown48;
    unsigned int m_uiUnknown4C;
    unsigned int m_uiUnknown50;
    unsigned int m_uiUnknown54;
    unsigned int m_uiUnknown58;
    unsigned int m_uiUnknown5C;
    CHandlerMap  m_oHandlerIds;
    int          m_a24_iCmdHandlers[24];
};
}

#endif
