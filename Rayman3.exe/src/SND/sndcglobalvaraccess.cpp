#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CGlobalVarAccess::CGlobalVarAccess(void)
{
}

CGlobalVarAccess &usnd::CGlobalVarAccess::fs_roGetInst(void)
{
    static CGlobalVarAccess o_Inst;
    return o_Inst;
}
