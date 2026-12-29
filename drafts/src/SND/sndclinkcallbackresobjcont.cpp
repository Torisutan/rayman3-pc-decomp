#include "SND/sndclink.hpp"

CLinkCallbackResObj *CLinkCallbackResObjCont::FUN_0046D910(CActorResObj &ro_ActorObj, CResObj &ro_ResObj, int s32_Param, void (__stdcall *pfn_Proc)(int))
{
    CLinkCallbackResObj *po_LinkCallback = NULL;

    if (pfn_Proc)
    {
        po_LinkCallback = new CLinkCallbackResObj(ro_ActorObj, ro_ResObj, s32_Param, pfn_Proc);
        if (po_LinkCallback)
            push_back(po_LinkCallback);
    }
    return po_LinkCallback;
}

unsigned char CLinkCallbackResObjCont::mfn_bSynchroCallbackInstance(void)
{
    CLinkCallbackResObj *ro_LinkCallback;
    iterator it;

    for (it = begin(); it != end(); it++)
    {
        ro_LinkCallback = *it;
        if (!ro_LinkCallback->mfn_bSynchroCallbackResObj())
        {
            it = erase(it);
            delete ro_LinkCallback;
        }
    }
    return 1;
}
