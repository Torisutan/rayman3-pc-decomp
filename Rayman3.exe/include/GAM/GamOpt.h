#ifndef __GAM_GAMOPT_H__
#define __GAM_GAMOPT_H__

struct tdstSaveGameSlot_ {
    unsigned int ulDate;
    char szNewSlotName[2];
    char szOldSlotName[2];
};

struct tdstGameOptions_ {
    char szDefaultFileName[256];
    char szCurrentFileName[256];
    struct tdstSaveGameSlot_ a_stSaveGameSlots[1];
    unsigned int ulNbOfSlots;
    unsigned int ulCurrentSlot;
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

void fn_vValidateAllOption(void);

#endif
