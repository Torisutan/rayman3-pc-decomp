#include "SND/sndcbankdesc.hpp"

using namespace usnd;

CIdObjLoader usnd::DAT_005d0818;

CIdObj *CBankDesc::mfn_poAddCResData(const CUUID &ro_cuuid)
{
    CIdObj *po_Answer;

    if (!mfn_bIsKnown(ro_cuuid))
        insert(ro_cuuid);

    po_Answer = CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(ro_cuuid);
    if (po_Answer)
        return po_Answer;

    po_Answer = DAT_005d0818.f_poLoadIdObj(ro_cuuid);
    if (po_Answer)
    {
        CUUID aId[20];
        int   nb;

        while ((nb = CIdObjPtrMgr::fs_roGetInst().f_uiGetPendingReferences(aId, 20)) != 0)
        {
            if (nb > 20)
                nb = 20;
            DAT_005d0818.f_vPreloadObjects(aId, nb);
            for (int i = 0; i < nb; i++)
            {
                CIdObj *po_Obj = CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(ro_cuuid);

                if (po_Obj && find(aId[i]) == end() && po_Obj->fv_roGetClassInfo().f_bIsKindOf("CResData"))
                    insert(aId[i]);
            }
        }
    }
    return po_Answer;
}

CBankDesc::~CBankDesc()
{
    iterator it;

    for (it = begin(); it != end(); it++)
    {
        CIdObj *po_Obj = CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(*it);

        if (po_Obj)
            delete po_Obj;
    }
}
