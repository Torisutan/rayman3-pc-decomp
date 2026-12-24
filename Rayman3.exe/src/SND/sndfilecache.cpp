#include "SND/sndfilecache.hpp"
#include "SND/sndthread.hpp"

using namespace usnd;

unsigned int          DAT_005d2254 = usnd_uiCreateCritSect();
CUnknownFile0        *DAT_005d2258 = NULL;
unsigned int          DAT_005d225c = 0;
unsigned int          DAT_005ba404 = 6;

usnd::CUnknownFile0::CUnknownFile0(const char *czName, const char *czMode, FILE *p_File)
    : m_poNext(NULL), m_strName(czName), m_strMode(czMode), m_pFile(p_File), m_bStarted(true)
{
}

usnd::CUnknownFile0::~CUnknownFile0()
{
    FUN_00424bd0(m_pFile);
}

CUnknownFile0 *usnd::FUN_00426d60(const char *czName, const char *czMode)
{
    usnd_vEnterCritSect(DAT_005d2254);

    CUnknownFile0 *po_File = DAT_005d2258;

    if (po_File)
    {
        if (po_File->FUN_00426f00(czName, czMode))
            DAT_005d2258 = po_File->m_poNext;
        else
        {
            CUnknownFile0 *po_Prev = po_File;

            po_File = po_File->m_poNext;
            while (po_File && !po_File->FUN_00426f00(czName, czMode))
            {
                po_Prev = po_File;
                po_File = po_File->m_poNext;
            }
            if (po_File)
                po_Prev->m_poNext = po_File->m_poNext;
        }
    }
    if (po_File)
    {
        DAT_005d225c--;
        po_File->m_poNext = NULL;
    }
    else
    {
        FILE *p_File = FUN_00424aa0(czName, czMode);

        po_File = p_File ? new CUnknownFile0(czName, czMode, p_File) : NULL;
    }
    usnd_vLeaveCritSect(DAT_005d2254);
    return po_File;
}

int usnd::FUN_00426e20(CUnknownFile0 *po_File)
{
    usnd_vEnterCritSect(DAT_005d2254);
    if (!DAT_005ba404)
    {
        if (po_File)
            delete po_File;
    }
    else
    {
        po_File->m_bStarted = false;
        if (DAT_005d225c == DAT_005ba404)
        {
            CUnknownFile0 *po_Last = DAT_005d2258;

            if (!po_Last->m_poNext)
            {
                delete po_Last;
                DAT_005d2258 = NULL;
            }
            else
            {
                while (po_Last->m_poNext->m_poNext)
                    po_Last = po_Last->m_poNext;
                delete po_Last->m_poNext;
                po_Last->m_poNext = NULL;
            }
        }
        else
            DAT_005d225c++;
        po_File->m_poNext = DAT_005d2258;
        DAT_005d2258 = po_File;
    }
    usnd_vLeaveCritSect(DAT_005d2254);
    return 0;
}

bool usnd::CUnknownFile0::FUN_00426f00(const char *czName, const char *czMode)
{
    if (m_strMode == czMode && m_strName == czName)
        return true;
    return false;
}
