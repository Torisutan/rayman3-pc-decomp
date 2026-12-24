#include "SND/sndsampledata.hpp"
#include "SND/sndthread.hpp"
#include <windows.h>

using namespace usnd;

unsigned int  usnd::CUnknownSmp9::ms_uiCritSect = usnd_uiCreateCritSect();
CUnknownSmp9 *usnd::CUnknownSmp9::ms_poNew = NULL;
CUnknownSmp9 *usnd::CUnknownSmp9::ms_poFirst = NULL;
bool          usnd::CUnknownSmp9::ms_bThread = false;

DWORD WINAPI FUN_0041a460(void *pv_Param);

usnd::CUnknownSmp9::CUnknownSmp9(const sUnknownWav0 &ro_Format, unsigned int uiNbSamples, CUnknownSmp4 *po_Source)
    : m_uiCritSect(usnd_uiCreateCritSect()), m_p_ucBuffer((unsigned char *)usnd_malloc(ro_Format.m_uwNbBlockBytes * uiNbSamples)),
      m_p_ucEnd(m_p_ucBuffer + ro_Format.m_uwNbBlockBytes * uiNbSamples), m_p_ucRead(m_p_ucBuffer), m_p_ucWrite(m_p_ucBuffer), m_uiNbBytes(0),
      m_bEnd(false), m_bToDelete(false), m_uiPos(0xFFFFFFFF), m_poSource(po_Source), m_oFormat(ro_Format), m_poNext(NULL)
{
    if (!ms_bThread)
    {
        DWORD ulId;
        HANDLE hThread = CreateThread(NULL, 4000, FUN_0041a460, NULL, CREATE_SUSPENDED, &ulId);

        SetThreadPriority(hThread, THREAD_PRIORITY_ABOVE_NORMAL);
        ResumeThread(hThread);
        ms_bThread = true;
    }
    usnd_vEnterCritSect(ms_uiCritSect);
    if (ms_poNew)
        m_poNext = ms_poNew;
    ms_poNew = this;
    usnd_vLeaveCritSect(ms_uiCritSect);
}

usnd::CUnknownSmp9::~CUnknownSmp9()
{
    if (m_poSource)
        delete m_poSource;
    usnd_free(m_p_ucBuffer);
    usnd_vDeleteCritSect(m_uiCritSect);
}

void usnd::CUnknownSmp9::FUN_0041a350(void)
{
    m_bToDelete = true;
}

void usnd::CUnknownSmp9::fv_vGetData(sUnknownSmp0 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    unsigned int uiPart = m_uiNbBytes;
    unsigned int uiSize = ro_Data.m_p_stFormat->m_uwNbBlockBytes * ro_Data.m_uiNbSamples;

    if (uiSize < uiPart)
        uiPart = uiSize;
    FUN_0041a550((unsigned char *)ro_Data.m_pvData, uiPart);
    ro_Data.m_uiNbSamples = uiPart / m_oFormat.m_uwNbBlockBytes;
    usnd_vEnterCritSect(m_uiCritSect);
    m_uiNbBytes -= uiPart;
    if (pi_End)
    {
        if (m_bEnd && !m_uiNbBytes)
            *pi_End = 1;
        else if (!m_uiNbBytes)
            *pi_End = 2;
        else
            *pi_End = 0;
    }
    usnd_vLeaveCritSect(m_uiCritSect);
}

unsigned int usnd::CUnknownSmp9::fv_uiSetPos(unsigned int uiPos)
{
    usnd_vEnterCritSect(ms_uiCritSect);
    m_p_ucRead = m_p_ucBuffer;
    m_p_ucWrite = m_p_ucBuffer;
    m_uiPos = uiPos;
    m_uiNbBytes = 0;
    m_bEnd = false;
    usnd_vLeaveCritSect(ms_uiCritSect);
    return uiPos;
}

const sUnknownWav0 &usnd::CUnknownSmp9::FUN_0041a450(void)
{
    return m_oFormat;
}

DWORD WINAPI FUN_0041a460(void *pv_Param)
{
    for (;;)
    {
        usnd_vEnterCritSect(CUnknownSmp9::ms_uiCritSect);
        if (CUnknownSmp9::ms_poNew)
        {
            CUnknownSmp9 *po_Last = CUnknownSmp9::ms_poNew;

            while (po_Last->m_poNext)
                po_Last = po_Last->m_poNext;
            po_Last->m_poNext = CUnknownSmp9::ms_poFirst;
            CUnknownSmp9::ms_poFirst = CUnknownSmp9::ms_poNew;
            CUnknownSmp9::ms_poNew = NULL;
        }
        usnd_vLeaveCritSect(CUnknownSmp9::ms_uiCritSect);

        CUnknownSmp9 *po_Prev = NULL;
        CUnknownSmp9 *po_Buffer = CUnknownSmp9::ms_poFirst;

        while (po_Buffer)
        {
            if (po_Buffer->FUN_0041a520())
            {
                po_Prev = po_Buffer;
                po_Buffer = po_Buffer->m_poNext;
            }
            else
            {
                if (po_Prev)
                    po_Prev->m_poNext = po_Buffer->m_poNext;
                else
                    CUnknownSmp9::ms_poFirst = po_Buffer->m_poNext;
                delete po_Buffer;
                if (po_Prev)
                    po_Buffer = po_Prev->m_poNext;
                else
                    po_Buffer = CUnknownSmp9::ms_poFirst;
            }
        }
        Sleep(16);
    }
}

bool usnd::CUnknownSmp9::FUN_0041a520(void)
{
    if (m_bToDelete)
        return false;

    unsigned int uiNbBytes = m_uiNbBytes;

    if (!m_bEnd && uiNbBytes < (unsigned int)(m_p_ucEnd - m_p_ucBuffer))
        FUN_0041a5b0(m_p_ucEnd - m_p_ucBuffer - uiNbBytes);
    return true;
}

void usnd::CUnknownSmp9::FUN_0041a550(unsigned char *p_ucDest, unsigned int uiSize)
{
    unsigned int uiRest = m_p_ucEnd - m_p_ucRead;

    while (uiRest <= uiSize)
    {
        usnd_memcpy(p_ucDest, m_p_ucRead, uiRest);
        uiSize -= uiRest;
        p_ucDest += uiRest;
        m_p_ucRead = m_p_ucBuffer;
        uiRest = m_p_ucEnd - m_p_ucBuffer;
    }
    usnd_memcpy(p_ucDest, m_p_ucRead, uiSize);
    m_p_ucRead += uiSize;
}

void usnd::CUnknownSmp9::FUN_0041a5b0(unsigned int uiSize)
{
    if (!uiSize)
        return;

    int iEnd = 0;
    unsigned int uiPart = uiSize;
    unsigned int uiRest = m_p_ucEnd - m_p_ucWrite;

    if (uiSize > uiRest)
        uiPart = uiRest;

    sUnknownSmp0 st_Data(m_p_ucWrite, m_oFormat, uiPart / m_oFormat.m_uwNbBlockBytes);

    if (m_uiPos != 0xFFFFFFFF)
    {
        m_poSource->fv_uiSetPos(m_uiPos);
        m_uiPos = 0xFFFFFFFF;
    }
    m_poSource->fv_vGetData(st_Data, 0, &iEnd);

    unsigned int uiDone = st_Data.m_p_stFormat->m_uwNbBlockBytes * st_Data.m_uiNbSamples;

    m_p_ucWrite += uiDone;
    usnd_vEnterCritSect(m_uiCritSect);
    m_bEnd = iEnd == 1;
    m_uiNbBytes += uiDone;
    usnd_vLeaveCritSect(m_uiCritSect);
    if (!m_bEnd && uiRest <= uiSize)
    {
        m_p_ucWrite = m_p_ucBuffer;
        FUN_0041a5b0(uiSize - uiDone);
    }
}
