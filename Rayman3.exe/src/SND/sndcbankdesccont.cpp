#include "SND/sndcbankdesc.hpp"

using namespace usnd;

CBankDescCont::CBankDescCont()
{
}

CBankDescCont::~CBankDescCont()
{
    mfn_bDelete();
}

CBankDesc *CBankDescCont::mfn_poAddBankDesc(const char *pch_FileName)
{
    CBankDesc *po_BankDesc;
    sstring    o_Key(pch_FileName);
    iterator   it;

    it = find(o_Key);
    if (it == end())
    {
        po_BankDesc = new CBankDesc(pch_FileName);
        insert(spair<const sstring, CBankDesc *>(o_Key, po_BankDesc));
    }
    else
        po_BankDesc = (*it).second;
    return po_BankDesc;
}

bool CBankDescCont::mfn_bDelete(void)
{
    iterator it;

    for (it = begin(); it != end(); it++)
        delete (*it).second;
    clear();
    return true;
}
