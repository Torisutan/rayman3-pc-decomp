#ifndef SND_SNDCWAVRESDATA_HPP
#define SND_SNDCWAVRESDATA_HPP

#include <string.h>
#include <windows.h>
#include <mmsystem.h>
#include "SND/sndcediwavefile.hpp"
#include "SND/smap.hpp"
#include "SND/sndcobjectvartypes.hpp"
#include "SND/sndthread.hpp"
#include "SND/sndcprogramresobj.hpp"
#include "SND/sndrestype.hpp"
#include "SND/sndsampledata.hpp"
#include "SND/snddsound.hpp"

namespace usnd
{

class CUnknownWav9 : public CEdiWaveFile
{
public:
    CUnknownWav9(void);
    virtual ~CUnknownWav9();
    virtual bool fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual bool fv_bReadData(CSrcFlow &ro_Flow);
    virtual void fv_vUnloadWaveData(void);
};

class CWaveFileIdObj : public CRefIdObj
{
public:
    CWaveFileIdObj(void);
    virtual ~CWaveFileIdObj();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    CEdiWaveFile *f_poGetEdiWaveFile(void);
    void f_vSetFlag(unsigned int uiFlag, bool bValue) { m_ucUnknown2C = (m_ucUnknown2C & ~uiFlag) | (bValue ? uiFlag : 0); }
    bool f_bGetFlag(unsigned int uiFlag) const { return (m_ucUnknown2C & uiFlag) != 0; }
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    float         m_fUnknown10;
    unsigned int  m_uiUnknown14;
    unsigned int  m_uiUnknown18;
    CEdiWaveFile *m_poEdiWaveFile;
    sstring       m_oUnknown20;
    sstring       m_oUnknown24;
    unsigned int  m_uiUnknown28;
    unsigned char m_ucUnknown2C;
};

class CWavResData : public CResData
{
public:
    CWavResData(void);
    virtual ~CWavResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds);
    virtual CResType &fv_roGetResType(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    bool f_bGetFlag(unsigned int uiFlag) const { return (m_ucUnknown3C & uiFlag) != 0; }
    void FUN_00427e10(unsigned int uiFlag, bool bValue);
    void f_vSetUnknownFlags(bool bValue) { FUN_00427e10(0x10, bValue); FUN_00427e10(8, bValue); }
    float         m_fUnknown18;
    float         m_fUnknown1C;
    CUUID         m_oWaveFileId;
    smap<unsigned int, CUUID, less<unsigned int> > m_oWaveFileIds;
    float         m_fUnknown38;
    unsigned char m_ucUnknown3C;
    CIdObjPtr<CWaveFileIdObj> m_oWaveFile;
};

template <class T> class CUnknownPool
{
public:
    struct sNode
    {
        SND_M_UsndNewDelete
        sNode(unsigned int uiSize) : m_poNext(NULL), m_poData((T *)usnd_malloc(uiSize)) {}
        ~sNode() { usnd_free(m_poData); }
        sNode *m_poNext;
        T     *m_poData;
    };
    CUnknownPool(void) : m_poFree(NULL), m_poUsed(NULL) {}
    ~CUnknownPool()
    {
        while (m_poUsed)
        {
            sNode *po_Next = m_poUsed->m_poNext;

            delete m_poUsed;
            m_poUsed = po_Next;
        }
        while (m_poFree)
        {
            sNode *po_Next = m_poFree->m_poNext;

            delete m_poFree;
            m_poFree = po_Next;
        }
    }
    void *f_pvAlloc(void)
    {
        sNode *po_Node;

        m_oMutex.f_vEnter();
        if (m_poFree)
        {
            po_Node = m_poFree;
            m_poFree = m_poFree->m_poNext;
        }
        else
            po_Node = new sNode(sizeof(T));
        po_Node->m_poNext = m_poUsed;
        m_poUsed = po_Node;
        m_oMutex.f_vLeave();
        return po_Node->m_poData;
    }
    void f_vFree(void *pv_Data)
    {
        sNode *po_Node;

        m_oMutex.f_vEnter();
        po_Node = m_poUsed;
        m_poUsed = m_poUsed->m_poNext;
        po_Node->m_poData = (T *)pv_Data;
        po_Node->m_poNext = m_poFree;
        m_poFree = po_Node;
        m_oMutex.f_vLeave();
    }
    sNode        *m_poFree;
    sNode        *m_poUsed;
    CUnknownMutex m_oMutex;
};

#define SND_M_PoolNewDelete(Class) \
    void *operator new(size_t ui_Size) { return ms_oPool.f_pvAlloc(); } \
    void operator delete(void *pv_Ptr) { ms_oPool.f_vFree(pv_Ptr); } \
    static CUnknownPool<Class> ms_oPool;

class CBaseRenderer : public CPullingBox
{
public:
    SND_M_UsndNewDelete
    virtual ~CBaseRenderer() {}
    virtual unsigned int fv_uiOpenChannel(void) = 0;
    virtual void fv_vCloseChannel(unsigned int uiChannel) = 0;
    virtual bool fv_bSetEopCB(unsigned int uiChannel, void (*pfn_vProc)(void *), void *pv_User) { return false; }
    virtual bool fv_bPlay(unsigned int uiChannel) = 0;
    virtual void fv_vStop(unsigned int uiChannel) = 0;
    virtual void fv_vPause(unsigned int uiChannel) = 0;
    virtual void fv_vResume(unsigned int uiChannel) = 0;
    virtual bool fv_bIsPlaying(unsigned int uiChannel) = 0;
    virtual void fv_vSetVol(float f_Volume, unsigned int uiChannel) = 0;
    virtual float fv_fGetVol(unsigned int uiChannel) = 0;
    virtual void fv_vSetPitch(float f_Pitch, unsigned int uiChannel) = 0;
    virtual float fv_fGetPitch(unsigned int uiChannel) = 0;
};

class C2DRenderer : public CBaseRenderer
{
public:
    virtual ~C2DRenderer() {}
    virtual void fv_vSetPan(float f_Pan, unsigned int uiChannel) = 0;
    virtual float fv_fGetPan(unsigned int uiChannel) = 0;
    virtual void fv_vSetSpace(float f_Unknown, unsigned int uiChannel) {}
    virtual float fv_fGetSpace(unsigned int uiChannel) { return 1.0f; }
};

struct sUnknownWav10
{
    SND_M_PoolNewDelete(sUnknownWav10)
    sUnknownWav10(IDirectSoundBuffer *p_stBuffer, unsigned int uiFlags) : m_poNext(NULL), m_poPrev(NULL), m_p_stBuffer(p_stBuffer), m_uiFlags(uiFlags) {}
    ~sUnknownWav10() {}
    sUnknownWav10      *m_poNext;
    sUnknownWav10      *m_poPrev;
    IDirectSoundBuffer *m_p_stBuffer;
    unsigned int        m_uiFlags;
};

class CUnknownWav11
{
public:
    SND_M_UsndNewDelete
    CUnknownWav11(unsigned int uiNbSamples, const sUnknownWav0 &ro_Format, bool bLoop)
        : m_lNbUsers(0), m_p_ucData(NULL), m_uiNbSamples(uiNbSamples), m_bLoop(bLoop), m_poBuffers(NULL)
    {
        memset(&m_stFormat, 0, sizeof(m_stFormat));
        m_stFormat.wFormatTag = WAVE_FORMAT_PCM;
        m_stFormat.nChannels = (WORD)ro_Format.m_uiNbChannels;
        m_stFormat.nSamplesPerSec = ro_Format.m_uiFrequency;
        m_stFormat.wBitsPerSample = ro_Format.m_ucNbBits;
        m_stFormat.nBlockAlign = ro_Format.m_uwNbBlockBytes;
        m_stFormat.nAvgBytesPerSec = m_stFormat.nSamplesPerSec * m_stFormat.nBlockAlign;
    }
    ~CUnknownWav11()
    {
        while (m_poBuffers)
        {
            sUnknownWav10 *po_Next = m_poBuffers->m_poNext;

            if (m_poBuffers->m_p_stBuffer)
            {
                m_poBuffers->m_p_stBuffer->Release();
                m_poBuffers->m_p_stBuffer = NULL;
            }
            delete m_poBuffers;
            m_poBuffers = po_Next;
        }
        if (m_p_ucData)
            usnd_free(m_p_ucData);
    }
    CUnknownWav11 *f_poAddUser(void)
    {
        InterlockedIncrement(&m_lNbUsers);
        return this;
    }
    void f_vRemoveUser(void) { if (InterlockedDecrement(&m_lNbUsers) < 0) delete this; }
    unsigned char *f_p_ucGetData(void)
    {
        if (!m_p_ucData)
            m_p_ucData = (unsigned char *)usnd_malloc(m_uiNbSamples * m_stFormat.nBlockAlign);
        return m_p_ucData;
    }
    void f_vAddBuffer(IDirectSoundBuffer *p_stBuffer, unsigned int uiFlags)
    {
        sUnknownWav10 *po_Buffer = new sUnknownWav10(p_stBuffer, uiFlags);

        if (m_poBuffers)
            m_poBuffers->m_poPrev = po_Buffer;
        po_Buffer->m_poNext = m_poBuffers;
        m_poBuffers = po_Buffer;
    }
    IDirectSoundBuffer *f_p_stGetBuffer(unsigned int uiFlags)
    {
        IDirectSoundBuffer *p_stBuffer = NULL;
        sUnknownWav10      *po_Buffer = m_poBuffers;

        while (po_Buffer && po_Buffer->m_uiFlags != uiFlags)
            po_Buffer = po_Buffer->m_poNext;
        if (po_Buffer)
        {
            sUnknownWav10 *po_Prev = po_Buffer->m_poPrev;
            sUnknownWav10 *po_Next;

            p_stBuffer = po_Buffer->m_p_stBuffer;
            po_Next = po_Buffer->m_poNext;
            if (!po_Prev)
                m_poBuffers = po_Next;
            else
                po_Prev->m_poNext = po_Next;
            if (po_Next)
                po_Next->m_poPrev = po_Prev;
            delete po_Buffer;
        }
        return p_stBuffer;
    }
    sUnknownWav0 f_oGetFormat(void)
    {
        sUnknownWav0 o_Format(sUnknownWav0::ms_iUnknown1, (unsigned char)m_stFormat.nChannels, m_stFormat.nSamplesPerSec, (unsigned char)m_stFormat.wBitsPerSample, m_stFormat.nBlockAlign);

        return o_Format;
    }
    unsigned int f_uiGetNbSamples(void) { return m_uiNbSamples; }
    unsigned int f_uiGetSize(void) { return m_uiNbSamples * m_stFormat.nBlockAlign; }
    void f_vSetLoop(bool bLoop) { m_bLoop = bLoop; }
    long           m_lNbUsers;
    unsigned char *m_p_ucData;
    unsigned int   m_uiNbSamples;
    bool           m_bLoop;
#pragma pack(push, 1)
    WAVEFORMATEX   m_stFormat;
#pragma pack(pop)
    sUnknownWav10 *m_poBuffers;
};

class CUnknownWav12
{
public:
    SND_M_PoolNewDelete(CUnknownWav12)
    CUnknownWav12(void (*pfn_vProc)(void *), void *pv_User) : m_poNext(NULL), m_pfn_vProc(pfn_vProc), m_pvUser(pv_User) {}
    ~CUnknownWav12() {}
    void f_vCall(void) { m_pfn_vProc(m_pvUser); }
    CUnknownWav12 *m_poNext;
    void         (*m_pfn_vProc)(void *);
    void          *m_pvUser;
};

class CUnknownWav13
{
public:
    static const int ms_iUnknown1;
    static const int ms_iUnknown2;
    static const int ms_iUnknown4;
    static const int ms_iUnknown8;
    static const int ms_iUnknown10;
    static const int ms_iUnknown20;
    CUnknownWav13(CUnknownWav11 *po_Samples)
        : m_lState(ms_iUnknown20), m_p_stBuffer(NULL), m_uiPos(0), m_bUnknown10(false), m_fVolume(1.0f), m_fPitch(1.0f), m_fUnknown1C(1.0f),
          m_poSamples(po_Samples->f_poAddUser()), m_poProc(NULL), m_poNextWork(NULL)
    {
        EnterCriticalSection(&ms_stCritSect);
        m_poNextSound = ms_poFirst;
        ms_poFirst = this;
        LeaveCriticalSection(&ms_stCritSect);
    }
    virtual ~CUnknownWav13()
    {
        if (m_poSamples)
            m_poSamples->f_vRemoveUser();
        if (m_poProc)
            delete m_poProc;
    }
    virtual void fv_vDelete(void) = 0;
    virtual bool fv_bUnknown8(void);
    virtual bool fv_bUnknownC(bool bUnknown);
    virtual unsigned int fv_uiGetFlags(void) { return DAT_005d2230 | (DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY); }
    bool f_bChangeState(int iFrom, int iTo)
    {
        return InterlockedCompareExchange((void **)&m_lState, (void *)iTo, (void *)iFrom) == (void *)iFrom ? true : false;
    }
    void f_vSetState(int iState) { InterlockedExchange(&m_lState, iState); }
    void f_vStop(void)
    {
        if (f_bChangeState(ms_iUnknown20, ms_iUnknown20) || f_bChangeState(ms_iUnknown2, ms_iUnknown10) || f_bChangeState(ms_iUnknown4, ms_iUnknown10))
            return;
        if (f_bChangeState(ms_iUnknown1, ms_iUnknown20) || f_bChangeState(ms_iUnknown8, ms_iUnknown20))
        {
            if (m_poProc)
                m_poProc->f_vCall();
        }
    }
    bool f_bStart(void)
    {
        if (f_bChangeState(ms_iUnknown20, ms_iUnknown1))
            return true;
        return false;
    }

    void f_vReleaseBuffer(void)
    {
        m_p_stBuffer->Stop();
        m_uiPos = fn_uiGetPos(m_p_stBuffer);
        m_poSamples->f_vAddBuffer(m_p_stBuffer, fv_uiGetFlags());
        m_p_stBuffer = NULL;
    }
    void f_vFadeOut(void)
    {
        m_fUnknown1C -= 0.1f;
        if (m_fUnknown1C < 0.0f)
            m_fUnknown1C = 0.0f;
    }
    void f_vFadeIn(void)
    {
        if (m_fUnknown1C < 1.0f)
        {
            m_fUnknown1C = m_fUnknown1C + 0.1f <= 1.0f ? m_fUnknown1C + 0.1f : 1.0f;
        }
    }
    void f_vReleaseProc(void)
    {
        if (m_poProc)
        {
            m_poProc->m_poNext = ms_poOldProcs;
            ms_poOldProcs = m_poProc;
            m_poProc = NULL;
        }
    }
    float f_fGetVolume(void) { return m_fVolume; }
    float f_fGetPitch(void) { return m_fPitch; }
    long                m_lState;
    IDirectSoundBuffer *m_p_stBuffer;
    unsigned int        m_uiPos;
    bool                m_bUnknown10;
    float               m_fVolume;
    float               m_fPitch;
    float               m_fUnknown1C;
    CUnknownWav11      *m_poSamples;
    CUnknownWav12      *m_poProc;
    CUnknownWav13      *m_poNextSound;
    CUnknownWav13      *m_poNextWork;
    static CUnknownWav13   *ms_poFirst;
    static CUnknownWav13   *ms_poToDelete;
    static CUnknownWav12   *ms_poProcsToDelete;
    static CUnknownWav12   *ms_poOldProcs;
    static CRITICAL_SECTION ms_stCritSect;
    static unsigned int     DAT_005d2230;
};

inline void fn_vDeleteOldSounds(void)
{
    EnterCriticalSection(&CUnknownWav13::ms_stCritSect);

    CUnknownWav13 *po_Sound = CUnknownWav13::ms_poToDelete;
    CUnknownWav12 *po_Proc = CUnknownWav13::ms_poProcsToDelete;

    CUnknownWav13::ms_poToDelete = NULL;
    CUnknownWav13::ms_poProcsToDelete = NULL;
    LeaveCriticalSection(&CUnknownWav13::ms_stCritSect);
    while (po_Proc)
    {
        CUnknownWav12 *po_Old = po_Proc;

        po_Proc = po_Proc->m_poNext;
        delete po_Old;
    }
    while (po_Sound)
    {
        CUnknownWav13 *po_Old = po_Sound;

        po_Sound = po_Sound->m_poNextSound;
        po_Old->fv_vDelete();
    }
    Sleep(0);
}

class CUnknownWav3 : public CUnknownWav13
{
public:
    SND_M_PoolNewDelete(CUnknownWav3)
    CUnknownWav3(CUnknownWav11 *po_Samples) : CUnknownWav13(po_Samples), m_poNext(NULL), m_poPrev(NULL), m_fPan(0.5f) {}
    virtual ~CUnknownWav3() {}
    virtual void fv_vDelete(void) { delete this; }
    virtual bool fv_bUnknownC(bool bUnknown);
    virtual unsigned int fv_uiGetFlags(void) { return DAT_005d2230 | (DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY | DSBCAPS_STATIC); }
    float f_fGetPan(void) { return m_fPan; }
    CUnknownWav3 *m_poNext;
    CUnknownWav3 *m_poPrev;
    float         m_fPan;
};

class CUnknownWav15;

class CUnknownWav14 : public CUnknownWav13
{
public:
    SND_M_PoolNewDelete(CUnknownWav14)
    CUnknownWav14(CUnknownWav11 *po_Samples)
        : CUnknownWav13(po_Samples), m_fPan(0.5f), m_poStream(NULL), m_hEvent(NULL), m_iNbBytes(0), m_bSecondHalf(true), m_bSilent(false)
    {
        InitializeCriticalSection(&m_stCritSect);
        m_hEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
    }
    virtual ~CUnknownWav14()
    {
        DeleteCriticalSection(&m_stCritSect);
        CloseHandle(m_hEvent);
    }
    virtual void fv_vDelete(void) { delete this; }
    virtual bool fv_bUnknown8(void);
    virtual bool fv_bUnknownC(bool bUnknown);
    virtual unsigned int fv_uiGetFlags(void)
    {
        return DAT_005d2230 | (DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY | DSBCAPS_LOCSOFTWARE);
    }
    static bool fs_bSetNotify(IDirectSoundBuffer *p_stBuffer, DSBPOSITIONNOTIFY *a_stNotify, unsigned int uiNb)
    {
        bool bOk = true;
        IDirectSoundNotify *p_stNotify = NULL;

        if (p_stBuffer->QueryInterface(IID_IDirectSoundNotify, (void **)&p_stNotify) < 0 || p_stNotify->SetNotificationPositions(uiNb, a_stNotify) < 0)
            bOk = false;
        if (p_stNotify)
            p_stNotify->Release();
        return bOk;
    }
    bool f_bStart(CUnknownWav15 *po_Stream)
    {
        EnterCriticalSection(&m_stCritSect);
        m_poStream = po_Stream;
        m_bSecondHalf = true;
        LeaveCriticalSection(&m_stCritSect);
        return f_bChangeState(ms_iUnknown20, ms_iUnknown1);
    }
    void f_vSetStream(CUnknownWav15 *po_Stream)
    {
        EnterCriticalSection(&m_stCritSect);
        m_poStream = po_Stream;
        LeaveCriticalSection(&m_stCritSect);
    }
    void f_vStop(void)
    {
        if (f_bChangeState(ms_iUnknown1, ms_iUnknown20))
        {
            if (m_poProc)
                m_poProc->f_vCall();
        }
        else if (f_bChangeState(ms_iUnknown8, ms_iUnknown20))
        {
            if (m_poProc)
                m_poProc->f_vCall();
        }
    }
    void FUN_00427260(void);
    bool FUN_00427580(void);
    bool FUN_004275d0(void);
    bool FUN_00427640(void *pv_Data, unsigned int uiSize);
    CRITICAL_SECTION m_stCritSect;
    float            m_fPan;
    CUnknownWav15 *volatile m_poStream;
    HANDLE           m_hEvent;
    int              m_iNbBytes;
    bool             m_bSecondHalf;
    volatile bool    m_bSilent;
};

class CUnknownWav15 : public C2DRenderer
{
public:
    CUnknownWav15(const sUnknownWav0 &ro_Format, unsigned int uiMilliSeconds);
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2);
    virtual ~CUnknownWav15();
    virtual unsigned int fv_uiOpenChannel(void);
    virtual void fv_vCloseChannel(unsigned int uiChannel);
    virtual bool fv_bSetEopCB(unsigned int uiChannel, void (*pfn_vProc)(void *), void *pv_User);
    virtual bool fv_bPlay(unsigned int uiChannel);
    virtual void fv_vStop(unsigned int uiChannel);
    virtual void fv_vPause(unsigned int uiChannel);
    virtual void fv_vResume(unsigned int uiChannel);
    virtual bool fv_bIsPlaying(unsigned int uiChannel);
    virtual void fv_vSetVol(float f_Volume, unsigned int uiChannel);
    virtual float fv_fGetVol(unsigned int uiChannel);
    virtual void fv_vSetPitch(float f_Pitch, unsigned int uiChannel);
    virtual float fv_fGetPitch(unsigned int uiChannel);
    virtual void fv_vSetPan(float f_Pan, unsigned int uiChannel);
    virtual float fv_fGetPan(unsigned int uiChannel);
    unsigned int FUN_0041c940(void *pv_Data);
    sUnknownWav0   m_oFormat;
    unsigned int   m_uiUnknown14;
    unsigned int   m_uiNbSamples;
    CUnknownWav14 *m_poSound;
    CPulledBox  *m_poSource;
    CUnknownWav11 *m_poSamples;
};

class CUnknownWav4 : public C2DRenderer
{
public:
    CUnknownWav4(unsigned int uiNbSamples, const sUnknownWav0 &ro_Format, bool bLoop);
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2);
    virtual ~CUnknownWav4();
    virtual unsigned int fv_uiOpenChannel(void);
    virtual void fv_vCloseChannel(unsigned int uiChannel);
    virtual bool fv_bSetEopCB(unsigned int uiChannel, void (*pfn_vProc)(void *), void *pv_User);
    virtual bool fv_bPlay(unsigned int uiChannel);
    virtual void fv_vStop(unsigned int uiChannel);
    virtual void fv_vPause(unsigned int uiChannel);
    virtual void fv_vResume(unsigned int uiChannel);
    virtual bool fv_bIsPlaying(unsigned int uiChannel);
    virtual void fv_vSetVol(float f_Volume, unsigned int uiChannel);
    virtual float fv_fGetVol(unsigned int uiChannel);
    virtual void fv_vSetPitch(float f_Pitch, unsigned int uiChannel);
    virtual float fv_fGetPitch(unsigned int uiChannel);
    virtual void fv_vSetPan(float f_Pan, unsigned int uiChannel);
    virtual float fv_fGetPan(unsigned int uiChannel);
    virtual bool fv_bUnknown48(void);

    void f_vUnknownStopAll(void)
    {
        while (m_poSounds)
        {
            CUnknownWav3 *poSound = m_poSounds;

            m_poSounds = m_poSounds->m_poNext;
            poSound->f_vStop();
            poSound->m_bUnknown10 = true;
        }
    }
    bool FUN_00428afc(unsigned int uiChannel);
    void FUN_00429458(bool bLoop);
    unsigned int   m_uiUnknown4;
    CPulledBox  *m_poSource;
    CUnknownWav11 *m_poSamples;
    CUnknownWav3  *m_poSounds;
};

class CPCWaveFileIdObj : public CWaveFileIdObj
{
public:
    CPCWaveFileIdObj(void);
    virtual ~CPCWaveFileIdObj();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    void FUN_0041d590(void);
    C2DRenderer *FUN_0041d790(void);
    C2DRenderer *m_poSample;
};

class CPCWavResData : public CWavResData
{
public:
    CPCWavResData(void);
    virtual ~CPCWavResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual CResObj *fv_poCreateResObj(void);
    void FUN_0041d340(CResObj *po_Obj);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    int  m_iUnknown44;
    int  m_iUnknown48;
};

class C2DParams
{
public:
    C2DParams(void) : m_fPan(0.5f), m_fPitch(1.0f), m_fVol(0.0f), m_fSpace(0.5f) {}
    float m_fPan;
    float m_fPitch;
    float m_fVol;
    float m_fSpace;
};

struct sUnknownWav1
{
    unsigned int m_uiSlot;
    float        m_fValue;
};

class CWavResObj : public CResObj
{
public:
    CWavResObj(CWavResData &ro_ResData);
    virtual ~CWavResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vPlay(void);
    virtual bool fv_bIsPlaying(void);
    void fv_vSetVol(float f_Volume);
    void f_vSet2DParams(const C2DParams &ro_Params);
    void FUN_0041c090(unsigned int uiSlot, float f_Volume);
    float FUN_0041c0b0(unsigned int uiSlot);
    void FUN_0041c0c0(unsigned int uiSlot, float f_Pitch);
    float FUN_0041c0f0(unsigned int uiSlot);
    unsigned int FUN_0041c100(void);
    void FUN_0041c150(unsigned int uiSlot);
    unsigned int FUN_0041c1a0(void);
    void FUN_0041c1f0(unsigned int uiSlot);
    void f_vUpdateVolume(void);
    void f_vUpdatePitch(void);
    void FUN_0041c2f0(unsigned int uiSlot, bool bUsed);
    bool FUN_0041c330(unsigned int uiSlot);
    void FUN_0041c350(unsigned int uiSlot, bool bUsed);
    bool FUN_0041c390(unsigned int uiSlot);
    C2DParams      m_o2DParams;
    unsigned int           m_uiChannel;
    C2DRenderer  *m_poSample;

    float          m_a3_fVolume[3];
    unsigned short m_uwNbVolumes;
    float          m_a3_fPitch[3];
    unsigned short m_uwNbPitches;
    unsigned short m_uwUsedSlots;
};

class CUnknownWav5 : public CWavResObj
{
public:
    CUnknownWav5(CPCWavResData &ro_ResData);
    virtual ~CUnknownWav5();
};

class CConvertNotifToCB
{
public:
    typedef void (*tdfnProc)(void *);
    static void *fs_pvGetParam(CNotifTarget *po_Target);
    static tdfnProc fs_pfnGetCallback(void);
    static void fs_vCallback(void *pv_This);
};

class CUnknownWav7 : public CUnknownWav5
{
public:
    CUnknownWav7(CPCWavResData &ro_ResData);
    virtual ~CUnknownWav7();
};

class CUnknownWav8 : public CUnknownWav5, public CNotifTarget
{
public:
    CUnknownWav8(CPCWavResData &ro_ResData);
    virtual ~CUnknownWav8();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    CNotifTarget *m_poUnknown48;
};

struct tdstWaitMarkerName
{
    sstring      *m_poName;
    CNotifTarget *m_poTarget;
};

struct sUnknownWav17
{
    void *operator new(size_t ui_Size) { return fs_pvAlloc(ui_Size); }
    void operator delete(void *pv_Ptr) { fs_vFree(pv_Ptr); }
    sUnknownWav17(int iPos, CNotifTarget *po_Target, sstring *po_Name, unsigned char ucFlags)
        : m_poPrev(NULL), m_poNext(NULL), m_ucFlags(ucFlags), m_iPos(iPos), m_poName(po_Name), m_poTarget(po_Target) {}
    static void *fs_pvAlloc(size_t ui_Size);
    static void fs_vFree(void *pv_Ptr);
    sUnknownWav17 *m_poPrev;
    sUnknownWav17 *m_poNext;
    unsigned char  m_ucFlags;
    int            m_iPos;
    sstring       *m_poName;
    CNotifTarget  *m_poTarget;
    static CUnknownMutex  ms_oMutex;
    static sUnknownWav17 *ms_poFree;
};

class CPCStreamWavResObj : public CWavResObj, public CNotifTarget
{
public:
    CPCStreamWavResObj(CPCWavResData &ro_ResData);
    virtual ~CPCStreamWavResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vPlay(void);
    virtual bool fv_bIsPlaying(void);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    static void FUN_00412af0(unsigned int uiTime);
    static void FUN_00412b00(unsigned int uiTime);
    void FUN_00413100(CPCStreamWavResObj *po_Other);
    void f_vNotifyTargets(void);
    void FUN_004135a0(unsigned int uiPos);
    void FUN_004135d0(int iPos);
    void FUN_00413630(int iPos, CNotifTarget *po_Target, sstring *po_Name, unsigned char ucFlags);
    void FUN_00413680(sUnknownWav17 *po_Wait);
    sUnknownWav17 *f_pGetNextNotif(int iPos);
    void f_vInsertNotif(sUnknownWav17 *po_Wait);
    void FUN_00413760(void);
    typedef smultimap<unsigned int, sstring, less<unsigned int> > tdoMarkers;
    typedef sset<CTimer *, less<CTimer *> > tdoTimers;
    tdoTimers      m_oTimers;
    tdoMarkers    *m_poMarkers;
    unsigned int   m_uiPos;
    CNotifTarget  *m_poEndTarget;
    sUnknownWav17 *m_poFirstWait;
    CSimpleTriggerBox *m_poMarkerSource;
    CUnknownSmp11 *m_poAhead;
    CUnknownMutex  m_oMutex;
    CUnknownSmp12 *m_poSource;
};
}

#endif
