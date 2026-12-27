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

struct tdstTimer;
typedef void (*tdpfn_vTimer)(tdstTimer *p_stTimer, void *pv_Param);
tdstTimer *usnd_uiSetTimer(unsigned int uiDelay, unsigned int uiResolution, tdpfn_vTimer pfn_vTimer, void *pv_Param);
void usnd_vKillTimer(tdstTimer *p_stTimer);
int usnd_uiInitTimers(void);
int usnd_uiDesinitTimers(void);
void usnd_vUpdateTimers(void);
unsigned int usnd_uiGetTime(void);

void *FUN_00414260(void);
void FUN_004142a0(void);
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

class CUnknownMutex
{
public:
    CUnknownMutex(void);
    ~CUnknownMutex();
    void f_vEnter(void);
    void f_vLeave(void);
};

class CUnknownMutexUser
{
public:
    CUnknownMutexUser(CUnknownMutex &ro_Mutex) : m_roMutex(ro_Mutex) { m_roMutex.f_vEnter(); }
    ~CUnknownMutexUser() { m_roMutex.f_vLeave(); }
    CUnknownMutex &m_roMutex;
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
