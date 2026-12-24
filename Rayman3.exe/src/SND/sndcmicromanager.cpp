#include "SND/sndclink.hpp"

bool CMicroManager::ms_bPanOn = true;

CMicroManager &CMicroManager::fs_roGetInst(void)
{
    static CMicroManager o_Inst;

    return o_Inst;
}
