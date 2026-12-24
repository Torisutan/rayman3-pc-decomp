#ifndef SND_SNDCBANKDESC_HPP
#define SND_SNDCBANKDESC_HPP

#include "SND/sndresdata.hpp"
#include "SND/sndcidobjloader.hpp"

class CBankDesc : public usnd::sset<usnd::CUUID>
{
public:
    SND_M_UsndNewDelete
    CBankDesc(const char *pch_Name) : mostringName(pch_Name) {}
    ~CBankDesc();
    bool mfn_bIsKnown(const usnd::CUUID &ro_cuuid) { return find(ro_cuuid) != end(); }
    usnd::CIdObj *mfn_poAddCResData(const usnd::CUUID &ro_cuuid);
    usnd::sstring mostringName;
};

class CBankDescCont : public usnd::smap<usnd::sstring, CBankDesc *>
{
public:
    CBankDescCont();
    ~CBankDescCont();
    bool mfn_bDelete(void);
    CBankDesc *mfn_poAddBankDesc(const char *pch_FileName);
    bool mfn_bRemoveBankDesc(const char *pch_FileName);
    static CBankDescCont &mfn_roGetInstance(void)
    {
        static CBankDescCont o_Singleton;

        return o_Singleton;
    }
};

#endif
