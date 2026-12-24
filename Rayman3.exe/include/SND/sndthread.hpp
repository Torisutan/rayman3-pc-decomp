#ifndef SND_SNDTHREAD_HPP
#define SND_SNDTHREAD_HPP

extern "C"
{

struct tdstLock;
tdstLock *FUN_00414200(void);
void FUN_00414240(tdstLock *p_stLock);
void FUN_00414390(tdstLock *p_stLock);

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
    tdstLock *m_p_stLock;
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
