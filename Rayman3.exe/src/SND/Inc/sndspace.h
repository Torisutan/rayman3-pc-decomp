#ifndef __SND_INC_SNDSPACE_H__
#define __SND_INC_SNDSPACE_H__

struct _RollOffParam;

void __stdcall SND_fn_vSetDefaultRollOff(struct _RollOffParam* pst_RollOff);
void __stdcall SND_fn_vGetDefaultRollOff(struct _RollOffParam* pst_RollOff);

#endif
