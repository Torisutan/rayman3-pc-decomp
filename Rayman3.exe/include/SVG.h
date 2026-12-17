#ifndef __SVG_H__
#define __SVG_H__

#include "SVG/mc_menu.h"
#include "SVG/mcmngr.h"
#include "SVG/vm_backup.h"

enum {
    MC_SAVE_NOMEMORYCARD = 0,
    MC_SAVE_NOTENOUGHTMEMORY = 1,
    MC_FORMATMEMORYCARD = 2,
    MC_UNFORMATTEDMEMORYCARD = 3,
    MC_FORMATTINGMEMORYCARD = 4,
    MC_FORMATSUCCESFULLY = 5,
    MC_FORMATERROR = 6,
    MC_CANCELFORMAT = 7,
    MC_CHANGEMEMORYCARD = 8,
    MC_SAVING = 9,
    MC_SAVESUCCESFULLY = 10,
    MC_SAVEERROR = 11,
    MC_SAVEOVERWRITE = 12,
    MC_LOAD_NOMEMORYCARD = 13,
    MC_LOADERROR = 14,
    MC_NOSAVEDATAPRESENT = 15,
    MC_LOADSUCCESFULLY = 16,
    MC_LOADING = 17,
    MC_RECONENCTPAD = 18,
    MC_MEMORYCARDCHANGED = 19,
    MC_MEMORYCARDBOOTCHECK = 20,
    MC_SAVE_CANCEL = 21,
    MC_SAVEDATACORRUPTED = 22,
    MC_SETTINGS_OVERWRITE = 23,
    MC_DUMMYSTRING3 = 24,
    MC_DUMMYSTRING4 = 25,
    MC_DUMMYSTRING5 = 26,
    MC_DUMMYSTRING6 = 27,
    MC_DUMMYSTRING7 = 28,
    MC_DUMMYSTRING8 = 29,
    MC_DUMMYSTRING9 = 30,
    MC_DUMMYSTRINGa = 31,
    MC_TOTALNUMBEROFSTRINGS = 32,
} ;

extern int MC_Messages;
extern int MC_OLDBackupStrings[16];
extern int MC_g_GroupSaveGameAndOptions;
extern int MC_g_MemoryNeededIs63K;
extern int MC_g_TotalMemoryNeeded;
extern int bCheckMC;
extern int bOverwriteMC;
extern int g_bSavingGameWithOptionsDontCheckDate;
extern int VMS_g_a8_lDriveNo[8];
extern int VMS_lCurrentDrive;
extern int VMS_lSynchroEnabled;

#endif
