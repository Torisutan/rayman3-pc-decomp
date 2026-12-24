#include "SND/sndclink.hpp"

CMicroManager &CMicroManager::fs_roGetInst(void)
{
    static CMicroManager o_Inst;

    return o_Inst;
}
