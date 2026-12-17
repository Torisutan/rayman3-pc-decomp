#ifndef __SVG_VM_BACKUP_H__
#define __SVG_VM_BACKUP_H__

#include <stdlib.h>

struct SVG_stMCStatus_ {
    int iPort;
    int iSlot;
    int iStatus;
};

extern struct SVG_stMCStatus_ g_axPadMapping[2];
extern char VMS_ax_cFilenameList[160][33];
extern int VMS_lFilenameListSize;
extern int VMS_lInitOk;

void free(void* ptr);
int BCDToInt100(int val);
int Int100ToBCD(int val);
int VMS_fn_bFclose(struct tdstSaveBuffer_* _p_stBuffer);
int VMS_fn_bFread(void* _p_vData, int _lNumber, int _lSize, struct tdstSaveBuffer_* _p_stBuffer);
struct tdstSaveBuffer_* VMS_fn_p_stFopenR(char* _szFileName);
int VMS_lGetFilenameInList(int lFileIndex, char* pcFilename);
int VMS_lGetVmsCommentFromFile(int drive, char* fileName, char* comment);
int VMS_lInitFilenameList(int drive, int* lListSize);
int VMS_lLoadFileAndExtractUnknowData(int drive, char* fname, void** bufData, int* fileSize);
extern unsigned char fn_bLoadUnknowFileFromSlot();
extern unsigned char fn_bSaveFileInSlot(int drive, int fileName, int vmsComment, int bootRomComment,
    int gameName, int iconPalette, int iconData, unsigned short nbIcon, unsigned short iconSpeed,
    int visualData, unsigned short visualType, int saveBuffer, int saveSize);
int fn_vCheckSum(unsigned char* p_ucBuffer, int lLen);
void fn_vDecryptBuffer(unsigned char* p_ucBuffer, int lLen);
void fn_vEncryptBuffer(unsigned char* p_ucBuffer, int lLen);

#endif
