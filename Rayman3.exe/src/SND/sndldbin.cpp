#undef _DLL
#include <stdio.h>
#include <string.h>
#include "SND/sndldbin.hpp"
#include "SND/sndcbankdesc.hpp"
#include "SND/sndctextfilesrc.hpp"
#include "SND/snddatadirectory.hpp"
#include "SND/sndclink.hpp"

using namespace usnd;

extern "C" void __stdcall SND_fn_vClearLastTheme(void);

class CLesser
{
public:
    bool operator()(const CUUID &ro_Left, const CUUID &ro_Right) const
    {
        if (ro_Left.m_uiLowWord == ro_Right.m_uiLowWord)
            return ro_Left.m_uiHighWord < ro_Right.m_uiHighWord;
        return ro_Left.m_uiLowWord < ro_Right.m_uiLowWord;
    }
};

typedef sset<CUUID, CLesser> tdoIdSet;
typedef sset<sstring>        tdoNameSet;

static tdoNameSet DAT_00755e50;
static tdoIdSet   gs_oListToLoad;
static bool       DAT_00755e60 = false;

SndBool SND_CALL SND_fn_bInitDataLoadSnd(char *szName)
{
    SndBool b_Answer = TRUE;
    char    ch_Name[1024];
    char    ch_Path[1024];

    fn_bSetLanguage();

    sprintf(ch_Name, "%s.def", szName);
    if (SND_fn_bResolveFileName(ch_Name, ch_Path))
    {
        CTextFileSrc o_File(ch_Path);

        DAT_00755e60 = false;
        sstring o_Sentence("");

        while (b_Answer)
            b_Answer = o_File.mfn_bRead(o_Sentence) && SND_fn_bResolveFileName(o_Sentence.c_str(), ch_Name)
                && DAT_005d0818.f_bLoadBank(ch_Name);
    }
    else
        DAT_00755e60 = true;
    return b_Answer;
}

SndBool SND_CALL SND_fn_bDesInitDataLoadSnd(void)
{
    DAT_005d0818.fv_FlushCache();
    DAT_005d0818.f_vClearIndex();
    return TRUE;
}

static inline unsigned char fn_s8Digit(unsigned char s8_Digit)
{
    unsigned char s8_Answer;

    if (s8_Digit >= '0' && s8_Digit <= '9')
        s8_Answer = s8_Digit - '0';
    else if (s8_Digit >= 'A' && s8_Digit <= 'F')
        s8_Answer = s8_Digit - 'A' + 10;
    else if (s8_Digit >= 'a' && s8_Digit <= 'f')
        s8_Answer = s8_Digit - 'a' + 10;
    else
        s8_Answer = 0;
    return s8_Answer;
}

unsigned int FUN_00552fd0(const char *pch)
{
    return (((((((((((((fn_s8Digit(pch[0]) << 4) | fn_s8Digit(pch[1])) << 4) | fn_s8Digit(pch[2])) << 4) | fn_s8Digit(pch[3])) << 4)
        | fn_s8Digit(pch[4])) << 4) | fn_s8Digit(pch[5])) << 4) | fn_s8Digit(pch[6])) << 4) | fn_s8Digit(pch[7]);
}

void FUN_005533f0(const char *sz_Format, const char *sz_Name)
{
    char ch_Text[1024];

    if (strlen(sz_Format) + strlen(sz_Name) < sizeof(ch_Text) - 1)
        sprintf(ch_Text, sz_Format, sz_Name);
}

SndBool SND_CALL SND_fn_bLoadBank(char *pch_NameWithoutExt)
{
    SndBool b_Answer = TRUE;
    char    ch_Name[1024];
    char    ch_Path[1024];

    if (DAT_00755e60)
    {
        sprintf(ch_Name, "%s.hxc", pch_NameWithoutExt);
        if (SND_fn_bResolveFileName(ch_Name, ch_Path))
            DAT_00755e50.insert(sstring(ch_Path));
        else
        {
            FUN_005533f0("Can't find the '%d' bank !", ch_Name);
            b_Answer = FALSE;
        }
    }
    else
    {
        sprintf(ch_Name, "%s.bnh", pch_NameWithoutExt);
        if (SND_fn_bResolveFileName(ch_Name, ch_Path))
        {
            CTextFileSrc o_File(ch_Path);
            sstring      o_Sentence("");

            while (true)
            {
                if (!o_File.mfn_bRead(o_Sentence))
                    break;
                const char *pch = o_Sentence.c_str();

                gs_oListToLoad.insert(CUUID(FUN_00552fd0(pch + 9), FUN_00552fd0(pch + 21)));
            }
        }
        else
            b_Answer = FALSE;
    }
    return b_Answer;
}

SndBool SND_CALL SND_fn_bUnloadBank(char *pIdStr)
{
    SndBool b_Answer = FALSE;

    if (CBankDescCont::mfn_roGetInstance().mfn_bRemoveBankDesc(pIdStr))
        b_Answer = TRUE;

    DAT_005d0818.fv_FlushCache();
    DAT_005d0818.f_vClearIndex();
    SND_fn_vClearLastTheme();
    return b_Answer;
}

void SND_CALL SND_fn_vFinishLoad(char *pIdStr)
{
    CBankDesc *po_BankDesc = CBankDescCont::mfn_roGetInstance().mfn_poAddBankDesc(pIdStr);

    if (po_BankDesc)
    {
        if (DAT_00755e60)
        {
            tdoNameSet::iterator it;

            for (it = DAT_00755e50.begin(); it != DAT_00755e50.end(); it++)
            {
                if (DAT_005d0818.f_bLoadBank((*it).c_str()) == true)
                {
                    CIdObjIndex::iterator o_It;

                    for (o_It = DAT_005d0818.m_oIndex.begin(); o_It != DAT_005d0818.m_oIndex.end(); o_It++)
                        if (!strcmp((*o_It).second.f_czGetClassName(), "CEventResData"))
                            po_BankDesc->mfn_poAddCResData((*o_It).first);
                    DAT_005d0818.fv_FlushCache();
                    DAT_005d0818.f_vClearIndex();
                }
                else
                    FUN_005533f0("Cannot load the '%s' file !", (*it).c_str());
            }
            DAT_00755e50.clear();
        }
        else
        {
            tdoIdSet::iterator it;

            for (it = gs_oListToLoad.begin(); it != gs_oListToLoad.end(); it++)
                po_BankDesc->mfn_poAddCResData(*it);
            gs_oListToLoad.clear();
        }
    }
}

SND_tdstBlockEvent *SND_CALL SND_fn_pstGetBlockEventFromId(unsigned int u32_EvtId)
{
    return (SND_tdstBlockEvent *)CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(CUUID(1, u32_EvtId));
}
