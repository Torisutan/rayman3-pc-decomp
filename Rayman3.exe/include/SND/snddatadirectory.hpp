#ifndef SND_SNDDATADIRECTORY_HPP
#define SND_SNDDATADIRECTORY_HPP

#include "SND/slist.hpp"
#include "SND/sstring.hpp"
#include "SND/sndcflowcontext.hpp"
#include "SND/sndtype.h"

extern "C"
{
SndBool SND_CALL SND_fn_bAddDataDirectory(const char *czDir);
SndBool SND_CALL SND_fn_bRemoveDataDirectory(const char *czDir);
SndBool SND_CALL SND_fn_bResolveFileName(const char *czName, char *czPath);
void SND_CALL SND_fn_vResolveFileName(const char *czName, char *czPath);
void SND_CALL SND_fn_vPurgeDataDirectory(void);
int SND_CALL SND_fn_iGetNumberOfDataDirectory(void);
int SND_CALL SND_fn_iGetIdDataDirectory(const char *czDir);
SndBool SND_CALL SND_fn_bIsDataDirectory(const char *czDir);
SndBool SND_CALL SND_fn_bGetCurrentDirectory(char *czDir, int iMaxChar);
}

class CUnknownDirectory : public usnd::sstring
{
public:
    SND_M_UsndNewDelete
    CUnknownDirectory(const usnd::sstring &ro_Name) : usnd::sstring(ro_Name) {}

    bool FUN_00410d40(const CUnknownDirectory &ro_Name, CUnknownDirectory &ro_Path) const;
};

bool FUN_00419430(const CUnknownDirectory *po_Directory, const CUnknownDirectory &ro_Name, CUnknownDirectory &ro_Path);
bool FUN_004194a0(const CUnknownDirectory *po_Directory, const CUnknownDirectory &ro_Name, CUnknownDirectory &ro_Path);

class CUnknownDirectories
{
public:

    typedef bool (*tdpfnTest)(const CUnknownDirectory *po_Directory, const CUnknownDirectory &ro_Name,
                              CUnknownDirectory &ro_Path);
    typedef usnd::slist<CUnknownDirectory *> tdoList;

    CUnknownDirectories(void);
    ~CUnknownDirectories() { FUN_004199a0(); }
    bool FUN_00419670(CUnknownDirectory &ro_Path, const CUnknownDirectory &ro_Name, tdpfnTest pfn_Test);
    bool FUN_004196c0(CUnknownDirectory &ro_Name);
    void FUN_004199a0(void);
    bool FUN_00419a10(CUnknownDirectory &ro_Name);

    bool f_bFindFile(const CUnknownDirectory &ro_Name, CUnknownDirectory &ro_Path)
    {
        return FUN_00419670(ro_Path, ro_Name, FUN_004194a0) || m_oCurrent.FUN_00410d40(ro_Name, ro_Path);
    }
    bool f_bIsDirectory(const CUnknownDirectory &ro_Name)
    {
        return FUN_00419670(CUnknownDirectory(""), ro_Name, FUN_00419430);
    }
    void f_vAddCurrentDirectory(void)
    {
        char a256_cDir[256];

        if (SND_fn_bGetCurrentDirectory(a256_cDir, sizeof(a256_cDir)))
            FUN_004110e0(a256_cDir);
    }

    bool FUN_004110e0(const char *czName) { return FUN_004196c0(CUnknownDirectory(czName)); }
    bool FUN_00411200(const char *czName);
    bool FUN_00411320(char *czPath, const char *czName);
    bool FUN_00411580(const char *czName);

    tdoList           m_o_poDirectories;
    CUnknownDirectory m_oCurrent;
};

#endif
