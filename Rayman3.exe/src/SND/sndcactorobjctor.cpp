#include "SND/sndclink.hpp"

CActorResObj::CActorResObj(CActorResData &ro_ResData)
    : CResObj(ro_ResData, CActorResType::fs_roGetInst()), m_oPitchModifier(this), m_oRolloff(ro_ResData.m_oRolloff), m_b3DParamsChanged(false),
      m_b3DRes(ro_ResData.m_b3D), m_b2DParamsComputed(false), m_oVolModifier(this), m_oProgramContext(this)
{
    for (CVarDataMap::iterator it = ro_ResData.m_oVars.begin(); it != ro_ResData.m_oVars.end(); it++)
    {
        const sstring &ro_Name = (*it).first;
        CVarData *po_Data = (*it).second;
        const CSndVarType *po_Type = po_Data->m_poType;

        m_oProgramContext.m_poOwnerVarAcc->fv_poCreateVar(ro_Name.c_str(), *po_Type, po_Data);
    }
}

CActorResObj::~CActorResObj()
{
}
