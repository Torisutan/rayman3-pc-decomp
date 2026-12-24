#include "SND/sndcbankdesc.hpp"
#include "SND/sndcactorprogramcontext.hpp"
#include "SND/sndpostponedplay.hpp"

extern "C" void SND_fn_vSynchroSound(void);
unsigned char fn_bLockSound(unsigned char bIgnoreIfCantAccess);
void fn_vUnlockSound(void);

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

bool CBankDescCont::mfn_bRemoveBankDesc(const char *pch_FileName)
{
    bool     b_Answer = false;
    iterator it;

    it = find(sstring(pch_FileName));
    if (it != end())
    {
        CBankDesc *po_BankDesc = (*it).second;
        iterator   o_Other;

        for (o_Other = begin(); o_Other != end(); ++o_Other)
        {
            CBankDesc *po_Other = (*o_Other).second;

            if (po_Other != po_BankDesc)
            {
                CBankDesc::iterator o_It;

                for (o_It = po_Other->begin(); o_It != po_Other->end(); ++o_It)
                {
                    CBankDesc::iterator o_Mine;

                    o_Mine = po_BankDesc->find(*o_It);
                    if (o_Mine != po_BankDesc->end())
                        po_BankDesc->erase(o_Mine);
                }
            }
        }

        fn_bLockSound(0);

        PostponedPlay *e = PostponedPlay::ms_pFirst;

        while (e)
        {
            PostponedPlay *p = e;

            e = PostponedPlay::fs_pGetNext(e);
            if (po_BankDesc->mfn_bIsKnown(p->m_pData->m_oId))
                PostponedPlay::fs_vRemove(p);
        }

        CLinkTypeActorCont          &ro_Types = CLinkTypeActorCont::mfn_roGetInstance();
        CLinkTypeActorCont::iterator o_Type;

        for (o_Type = ro_Types.begin(); o_Type != ro_Types.end(); ++o_Type)
        {
            for (CLinkActor *po_Actor = (*o_Type).second->m_oActors.m_poNext; po_Actor; po_Actor = po_Actor->m_poNext)
            {
                for (CExtraEventActor *po_Extra = po_Actor->m_oExtraActors.m_poNext; po_Extra; po_Extra = po_Extra->m_poNext)
                {
                    if (&po_Extra->mpoActorObj->f_roGetResData() == CLinkTypeActorCont::mfn_roGetInstance().m_poMusicActorResData)
                    {
                        po_Extra->mpoActorObj->fv_vCallHandler("ReInit", NULL);
                        po_Extra->mpoActorObj->f_vRefresh();
                    }

                    CActorProgramContext &ro_Context = po_Extra->mpoActorObj->m_oProgramContext;

                    if (ro_Context.fv_bAreThereRunningObjs())
                    {
                        CExtraEventActor::CResObjParams *po_Params;

                        for (po_Params = po_Extra->m_oResObjParams.m_poNext; po_Params; po_Params = po_Params->m_poNext)
                        {
                            if (po_BankDesc->find(po_Params->m_poResData->m_oId) != po_BankDesc->end())
                            {
                                ro_Context.f_vExecCmdOnObjsWithUserData(2, po_Params, -1);
                                ro_Context.f_vExecCmdOnObjsWithUserData(1, po_Params, -1);
                            }
                        }
                    }
                }
            }
        }

        for (CExtraEventActor::ss32CurrentRefreshChannel = 0; CExtraEventActor::ss32CurrentRefreshChannel < 5; CExtraEventActor::ss32CurrentRefreshChannel++)
        {
            SND_fn_vSynchroSound();
            SND_fn_vSynchroSound();
        }
        CSoundSemaphoreCont::mfn_roGetInstance().mfn_vDelete();

        erase(it);
        delete po_BankDesc;
        fn_vUnlockSound();
        b_Answer = true;
    }
    return b_Answer;
}
