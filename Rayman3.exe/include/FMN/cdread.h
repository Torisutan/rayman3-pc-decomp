#ifndef __FMN_CDREAD_H__
#define __FMN_CDREAD_H__

extern int CD_ProgressCallBack;

extern int toupper(int);
extern char* Strcat(char*, const char*);
void CD_Close(int FileHandle);
void CD_Init(void);
unsigned int CD_Length(int FileHandle);
int CD_OpenFile(char* FileName);
int CD_OpenFileWithNameConversion(char* RawFileName);
int CD_Read(int FileHandle, char* Buffer, int Size);
unsigned int CD_Seek(int FileHandle, int Position, int WhereFrom);
char* FMN_SCE_ConvertPathDos2Unix(char* buffer);
int PS2_fn_iGetCDMediaMode(void);
void SCT_vClearCop0Register24Sched(void);
extern int sceCdDiskReady(int mode);
extern int sceCdInit(int mode);
extern int sceCdMmode(int media);
extern int sceSifInitRpc(void* pRpc);
extern char* strupr(char* s);
extern int tolower(int c);

#endif
