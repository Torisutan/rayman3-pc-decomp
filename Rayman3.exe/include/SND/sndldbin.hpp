#ifndef SND_SNDLDBIN_HPP
#define SND_SNDLDBIN_HPP

#include "SND/sndtype.h"

unsigned char fn_bSetLanguage(void);

extern "C"
{
SndBool SND_CALL SND_fn_bInitDataLoadSnd(char *szName);
SndBool SND_CALL SND_fn_bDesInitDataLoadSnd(void);
SndBool SND_CALL SND_fn_bLoadBank(char *pch_NameWithoutExt);
SndBool SND_CALL SND_fn_bUnloadBank(char *pIdStr);
void SND_CALL SND_fn_vFinishLoad(char *pIdStr);
SND_tdstBlockEvent *SND_CALL SND_fn_pstGetBlockEventFromId(unsigned int u32_EvtId);
}

#endif
