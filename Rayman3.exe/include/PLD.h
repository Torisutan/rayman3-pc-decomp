#ifndef __PLD_H__
#define __PLD_H__

#include "PLD/pld_call.h"
#include "PLD/pld_path.h"

#include "GAM/MainChar.h"

enum {
    EVT_INVALID = 0,
    EVT_SON_PLAY = 1,
    EVT_SON_STOP = 2,
    EVT_SON_STOP_ALL = 3,
    EVT_SON_STOP_N_GO = 4,
    EVT_SON_STOP_N_GO_CROSSFADE = 5,
    EVT_SON_PITCH = 6,
    EVT_SON_VOLUME = 7,
    EVT_SON_PAN = 8,
    EVT_SON_EFFET = 9,
    EVT_SON_EXTRA = 10,
    EVT_SON_CHANGE_VOLUME = 11,
    EVT_RESERVED = 12,
    FOR_ALIGNEMENT = 321148536,
} ;

extern char MapInterName[9];
extern unsigned int PLD_g_NextVideoParamSaved;
extern int g_a_u32SoundEventTable;
extern int g_bALoadComplete;
extern struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn g_hMainCharacterList;
extern unsigned int g_u32FixBankId;
extern unsigned int g_ulSoundEventTableIndex;
extern unsigned int g_ulSoundEventTableIndexInFix;
extern char szAsynchronousLoadLevelName[80];

#endif
