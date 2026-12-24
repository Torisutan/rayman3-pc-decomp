#include "SND/sndproginstrs.hpp"
#include "SND/sndcresobjstate.hpp"

using namespace usnd;

bool usnd::CProgramResObj::FUN_0042add0(CProgExecContext &ro_Context)
{
    while (true)
    {
        if (ro_Context.m_uiCodePos >= ro_Context.m_uiCodeSize)
            break;

        unsigned short uwInstr = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];
        tdpfn_vProgInstr pfn_vInstr = ro_Context.m_ro_pfnGetFn(uwInstr);

        pfn_vInstr(ro_Context);
    }
    return true;
}
