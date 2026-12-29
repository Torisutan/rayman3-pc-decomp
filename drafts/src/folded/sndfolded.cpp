#include "SND/sndthread.hpp"
#include "SND/sndresdata.hpp"
#include "SND/sndcresobjstate.hpp"
#include "SND/sndproginstrs.hpp"
#include "SND/sndcwavresdata.hpp"
#include "SND/sndcactormodifiers.hpp"
#include "SND/sndsampledata.hpp"
#include "SND/snddsound.hpp"
#include "SND/sndclink.hpp"
#include "SND/maplay.hpp"

using namespace usnd;

usnd::CCritSect::CCritSect(void) {}
usnd::CCritSect::~CCritSect() {}
void usnd::CCritSect::f_vEnter(void) {}
void usnd::CCritSect::f_vLeave(void) {}

usnd::CUnknownMutex::CUnknownMutex(void) {}
usnd::CUnknownMutex::~CUnknownMutex() {}
void usnd::CUnknownMutex::f_vEnter(void) {}
void usnd::CUnknownMutex::f_vLeave(void) {}

usnd::CUnknownAdpcm0::~CUnknownAdpcm0() {}
Ibitstream::~Ibitstream() {}
void Obuffer::write_buffer(int fd) {}

usnd::CResObjStatePool::CResObjStatePool(void)
{
    m_poFirst = NULL;
}

void usnd::fn_vDSoundError(const char *cz_Function, long lResult) {}
void usnd::CProgExecLib::fs_viSetTimer(CProgExecContext &ro_Context, unsigned char *p_ucParams) {}
void usnd::CProgExecLib::fs_vKillTimer(CProgExecContext &ro_Context, unsigned char *p_ucParams) {}
void usnd::CActorModifiers::fv_vVarAccessed(CVar &ro_Var) {}
void usnd::CResData::fv_vUpdateData(unsigned int uiUnknown, CSrcFlow &ro_Flow) {}
void usnd::CSndVarType::fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const {}

void *usnd::CConvertNotifToCB::fs_pvGetParam(CNotifTarget *po_Target)
{
    return po_Target;
}

void usnd::CBoolPtr::f_vWrite(bool bValue)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            m_poVar->f_vSetValue(bValue);
    }
    else if (m_p_bValue)
        *m_p_bValue = bValue;
}

void usnd::CFloatPtr::f_vWrite(float fValue)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            m_poVar->f_vSetValue(fValue);
    }
    else if (m_p_fValue)
        *m_p_fValue = fValue;
}

CSoundSemaphore *CSoundSemaphoreCont::mfn_poFindSoundSemaphore(int s32_ChannelId)
{
    CSoundSemaphore *po_Answer = NULL;
    iterator oIt;

    oIt = find(s32_ChannelId);
    if (oIt != end())
        po_Answer = (*oIt).second;
    return po_Answer;
}

CLinkMicro *CLinkMicroCont::mfn_poGetLinkMicro(int s32_MicroId)
{
    CLinkMicro *po_Answer = NULL;
    iterator oIt;

    oIt = find(s32_MicroId);
    if (oIt != end())
        po_Answer = (*oIt).second;
    return po_Answer;
}
