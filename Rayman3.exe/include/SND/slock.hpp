#ifndef SND_SLOCK_HPP
#define SND_SLOCK_HPP

extern "C" void usnd_vDeleteCritSect(unsigned int uiCritSect);

namespace usnd
{
class CLockitMgr
{
public:
    CLockitMgr(void) : m_uiCritSect(0) {}
    ~CLockitMgr()
    {
        if (m_uiCritSect)
            usnd_vDeleteCritSect(m_uiCritSect);
    }
    unsigned int FUN_00412000(void);
    unsigned int m_uiCritSect;
};

class _Lockit
{
public:
    _Lockit(void);
    ~_Lockit();
};
}

#endif
