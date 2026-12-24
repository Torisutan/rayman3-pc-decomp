#include "SND/sndclink.hpp"

extern "C" long SND_fn_lCreateMicroSound(void)
{
    return CLinkMicroCont::mfn_roGetInstance().mfn_s32AddMicroInstance();
}

extern "C" void SND_fn_vDestroyMicroSound(long s32_MicroId)
{
    CLinkMicroCont::mfn_roGetInstance().mfn_bRemoveMicroInstance(s32_MicroId);
}

extern "C" void SND_fn_vSetRetMicroSound(tdstAllRetMicroSound *pst_IMicro)
{
    CLinkMicroCont::mfn_roGetInstance().mfn_bSetMicroInterface(pst_IMicro);
}
