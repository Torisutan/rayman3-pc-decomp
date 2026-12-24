#ifndef __FMN_SCEECD_H__
#define __FMN_SCEECD_H__

struct SectorCache_ {
    unsigned long SectorNumber;
    char bValid;
    unsigned long lastaccess;
};

struct stFile_ {
    struct stFile_* pChild;
    unsigned int sector;
    unsigned int length;
    char name[16];
    unsigned int nb_sons;
};

extern char GLOBAL_LoadBuffer[32768];
extern unsigned long GLOBAL_SectorAccess;
extern struct SectorCache_ GLOBAL_SectorCache[16];
extern struct stFile_ ax_FileCache[2048];
extern int g_NbCacheFiles;
extern int g_NbSectRead;
extern unsigned char loadbuf[2048];
extern unsigned char loadbufRootDir[2048];
extern struct stFile_* pRootDirCache;

extern int sceCdGetError(void);
extern int sceCdSync(int mode);
void CD_SetCallBack(void* FunctionPointer);
int ReadDirInCache(struct stFile_* pLevel);
int SearchSectorCache(unsigned long sectornumber, char* pBuffer);

#endif
