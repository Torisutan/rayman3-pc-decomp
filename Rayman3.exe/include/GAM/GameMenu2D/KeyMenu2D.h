#ifndef __GAM_GAMEMENU2D_KEYMENU2D_H__
#define __GAM_GAMEMENU2D_KEYMENU2D_H__

extern unsigned int g_aSoundEventID[11];
extern unsigned int g_uiInitialised;

void SND_fn_vPauseSound(void);
int fn_iAppendKey(unsigned char* _LastKey, int _LastKeyLength, unsigned char* _NewValues, int _NewValuesLength);
void fn_vEncodeKey(unsigned char* _Key, unsigned int _Score, unsigned int _Cages, unsigned int _Id);
void fn_vEncrypt(unsigned char* _LastKey, int length);
void fn_vInitSoundInGameMenu2D(unsigned int uiPause);
void fn_vXorEncrypt(unsigned char* _LastKey, int length, int direction);

#endif
