#ifndef SND_SNDTHREAD_HPP
#define SND_SNDTHREAD_HPP

extern "C"
{

unsigned int usnd_uiCreateCritSect(void);
void usnd_vDeleteCritSect(unsigned int uiCritSect);
void usnd_vEnterCritSect(unsigned int uiCritSect);
unsigned int usnd_uiTryToEnterCritSect(unsigned int uiCritSect);
void usnd_vLeaveCritSect(unsigned int uiCritSect);

unsigned int usnd_uiRand(unsigned int uiMax);

typedef void (*tdpfn_vTimer)(unsigned int uiId, void *pv_Param);
struct tdstTimer;
}

namespace usnd
{
class CCritSect
{
public:
    CCritSect(void);
    ~CCritSect();
    void f_vEnter(void);
    void f_vLeave(void);
    unsigned int m_uiCritSect;
};

class CCritSectUser
{
public:
    CCritSectUser(CCritSect &ro_CritSect) : m_roCritSect(ro_CritSect) { m_roCritSect.f_vEnter(); }
    ~CCritSectUser() { m_roCritSect.f_vLeave(); }
    CCritSect &m_roCritSect;
};
}

#endif
