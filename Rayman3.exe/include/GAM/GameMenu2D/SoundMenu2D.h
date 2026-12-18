#ifndef __GAM_GAMEMENU2D_SOUNDMENU2D_H__
#define __GAM_GAMEMENU2D_SOUNDMENU2D_H__

union _SND_tduRefEvt {
    unsigned int Id;
    struct _SND_tdstBlockEvent* pstPtr;
};

extern struct _SND_tdstBlockEvent* g_aSoundEvent[11];

void SND_fn_vResumeSound(void);
int __stdcall SND_fn_s32SendRequestSound(int s32_ObjectId, int s32_ChannelId, int s32_TypeId,
                               union _SND_tduRefEvt u_RefEvt, void* pData, void* pData2);
void SND_fn_vSetStereoSound(int iStereo);
int M2D_fn_iNbTexturesNeededForMenu(void);
void fn_vDeinitSoundInGameMenu2D(unsigned int uiResume);
void fn_vPlaySoundInGameMenu2D(unsigned int uiGameMenuSoundID);
void fn_vSetStereoGameMenu2D(unsigned int uiSet);
void fn_vUpdateVolumeLineGameMenu2D(unsigned int uiLine, unsigned int uiValue, unsigned int uiMax);

#endif
