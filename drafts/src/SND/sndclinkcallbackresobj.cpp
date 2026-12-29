#include "SND/sndclink.hpp"

CLinkCallbackResObj::CLinkCallbackResObj(CActorResObj &ro_ActorObj, CResObj &ro_ResObj, int s32_Param, void (__stdcall *pfn_Proc)(int))
    : mroActorObj(ro_ActorObj), mroResObj(ro_ResObj), mpfnProc(pfn_Proc), ms32Param(s32_Param)
{
    mroActorObj.m_oProgramContext.fv_vAddRunningObjRef(mroResObj);
}

CLinkCallbackResObj::~CLinkCallbackResObj()
{
    mroActorObj.m_oProgramContext.fv_vReleaseRunningObjRef(mroResObj);
}

unsigned char CLinkCallbackResObj::mfn_bSynchroCallbackResObj(void)
{
    int i;
    int nb;
    CResObj *aResObj[100];
    unsigned char b_Answer = 0;

    nb = mroActorObj.m_oProgramContext.fv_uiGetAllRunningObjs(aResObj, 100);
    for (i = 0; i < nb; i++)
    {
        if (&mroResObj == aResObj[i])
        {
            b_Answer = 1;
            break;
        }
    }
    if (!b_Answer && mpfnProc)
        mpfnProc(ms32Param);
    return b_Answer;
}
