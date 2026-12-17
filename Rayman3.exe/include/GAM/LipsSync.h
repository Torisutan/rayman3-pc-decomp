#ifndef __GAM_LIPSSYNC_H__
#define __GAM_LIPSSYNC_H__

struct tdstAChannel_;
struct tdstFamilyList_;

extern unsigned char g_ucDebugCamera;
extern unsigned char g_ucControlFrom2ndViewport;

int SND_fn_s32GetLastMarker(void);
void fn_vPlayNewLipsSynchro(struct tdstAChannel_* p_stChannel, struct tdstFamilyList_* p_stFamily);

#endif
