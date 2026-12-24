#include "SND/sndclink.hpp"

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
