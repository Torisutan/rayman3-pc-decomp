#include "SND/sndclink.hpp"

using namespace usnd;

bool usnd::CMicroManager::ms_bPanOn = true;

CMicroManager &usnd::CMicroManager::fs_roGetInst(void)
{
    static CMicroManager o_Inst;

    return o_Inst;
}
