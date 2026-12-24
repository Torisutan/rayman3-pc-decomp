#ifndef SND_SNDFILECACHE_HPP
#define SND_SNDFILECACHE_HPP

#include "SND/sndflow.hpp"
#include "SND/sstring.hpp"

extern "C" int FUN_00424be0(FILE *p_File, const fpos_t *p_stPos);

namespace usnd
{
class CUnknownFile0
{
public:
    SND_M_UsndNewDelete
    CUnknownFile0(const char *czName, const char *czMode, FILE *p_File);
    ~CUnknownFile0();
    bool FUN_00426f00(const char *czName, const char *czMode);

    void f_vStart(int iFrom)
    {
        if (!m_bStarted)
        {
            if (iFrom != SEEK_CUR)
            {
                fpos_t stPos = 0;

                FUN_00424be0(m_pFile, &stPos);
            }
            m_bStarted = true;
        }
    }
    unsigned int f_uiSeek(long lOffset, int iFrom)
    {
        f_vStart(iFrom);
        return FUN_00424bf0(m_pFile, lOffset, iFrom);
    }
    unsigned int f_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount)
    {
        f_vStart(SEEK_SET);
        return FUN_00424c20(pv_Data, uiSize, uiCount, m_pFile);
    }
    CUnknownFile0 *m_poNext;
    sstring        m_strName;
    sstring        m_strMode;
    FILE          *m_pFile;
    bool           m_bStarted;
};

CUnknownFile0 *FUN_00426d60(const char *czName, const char *czMode);
int FUN_00426e20(CUnknownFile0 *po_File);

class CUnknownFile1 : public CSrcFlow
{
public:
    SND_M_UsndNewDelete
    CUnknownFile1(const char *czName, unsigned int uiBegin, unsigned int uiSize);
    virtual ~CUnknownFile1();
    virtual unsigned int fv_uiGetPos(void);
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode);
    virtual bool fv_bIsEnd(void);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount);
    CUnknownFile0 *m_poFile;
    unsigned int   m_uiBegin;
    unsigned int   m_uiSize;
    unsigned int   m_uiPos;
};
}

#endif
