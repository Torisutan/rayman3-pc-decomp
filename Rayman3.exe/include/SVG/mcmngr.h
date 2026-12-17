#ifndef __SVG_MCMNGR_H__
#define __SVG_MCMNGR_H__

extern int bSetMC;
extern int SVG_g_iFreeClustersAfter;
extern int SVG_g_iFreeClustersBefore;
extern int gUpdateFielInfo;
extern int gs_iSceMcOpChanged;
extern int gs_iSceMcOpWarned;

int SVG_fn_SetAsCurrentMemoryCard(int cmc);
int SVG_fn_bGetActiveVms(void);
unsigned char SVG_fn_bIsActivVmsConnected(void);
unsigned char SVG_fn_bIsVmsConnected(int _lVmsNumber);
int SVG_fn_iGetChangeInMC0(void);
int SVG_fn_iGetChangeInMC0AndReset(void);
int SVG_fn_s32CreateIconFilesForSave(int _iPort, int _iSlot, char* _szSonyCompliantDirName, char* _szTitleName);
int SVG_fn_s32DestroySaveGame(int _iPort, int _iSlot, char* _szSonyCompliantDirName);
int SVG_fn_s32Format(int _iPort, int _iSlot);
int SVG_fn_s32GetFileAttributes(int _iPort, int _iSlot, char* _szFileName, int _iUnused);
int SVG_fn_s32GetFileCoherence(int _iPort, int _iSlot, char* _szFileName);
int SVG_fn_s32GetFileCoherence2(int _iPort, int _iSlot, char* _szFileName);
int SVG_fn_s32GetFileSize(int _iPort, int _iSlot, char* _szFileName);
int SVG_fn_s32LoadGameReal(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize);
int SVG_fn_s32MakeDir(int _iPort, int _iSlot, char* _szSonyCompliantDirName);
int SVG_fn_s32Query(int _iPort, int _iSlot, int* _p_iFreeClusters);
int SVG_fn_s32QueryAndCheckSpace(int _iPort, int _iSlot, int* _p_iFreeClusters, int _iUnused1, int _iUnused2);
int SVG_fn_s32ReadFromFile(int _iPort, int _iSlot, char* _szFileName, void* _pData, unsigned int _u32DataSize);
int SVG_fn_s32ReadNextName(int _iPort, int _iSlot, char* _szFileName, int _not_first, char* _pRes);
int SVG_fn_s32ReadUnknownFile(int _iPort, int _iSlot, char* _szFileName, void** _ppData, unsigned int* _pu32DataSize);
int SVG_fn_s32SaveGame(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize);
int SVG_fn_s32SaveGameReal(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize);
int SVG_fn_s32SetFileCoherence(int _iPort, int _iSlot, char* _szFileName);
int SVG_fn_s32SetFileCoherence2(int _iPort, int _iSlot, char* _szFileName);
int SVG_fn_s32WriteToFile(int _iPort, int _iSlot, char* _szFileName, void* _pData, unsigned int _u32DataSize);
void SVG_fn_szAsciiToSJIS(char* _szOutSJIS, unsigned short _u16MaxNbChars, char* _szInASCII, unsigned short* _p_u16OffsLF);
char* SVG_fn_szGetSonyCompliantDirName(char* _szUserName);
void SVG_fn_vCheckStatusChangeInMC0(void);
void SVG_fn_vSetMC0AsChanged(void);
extern int sceMcClose();
extern int sceMcDelete();
extern int sceMcFormat();
extern int sceMcGetDir();
extern int sceMcGetInfo();
extern int sceMcMkdir();
extern int sceMcOpen();
extern int sceMcRead();
extern int sceMcSync();
extern int sceMcWrite();

#endif
