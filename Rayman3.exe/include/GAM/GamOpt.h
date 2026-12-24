#ifndef __GAM_GAMOPT_H__
#define __GAM_GAMOPT_H__

struct tdstGameOptions_ {
    unsigned int ulDetails;
    unsigned int ulScreenSize;
    unsigned int ulPal60;
    unsigned int ulScreenSizeLoad;
    int s32VolumeSound;
    int s32VolumeVoice;
    int s32VolumeMusic;
    int s32VolumeAmbiance;
    int s32VolumeMenu;
};

extern struct tdstGameOptions_ g_stGameOptions;

void fn_vChangeDetailsValue(unsigned int);
void fn_vValidateAllOption(void);

#endif
