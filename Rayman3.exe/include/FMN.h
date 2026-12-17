#ifndef __FMN_H__
#define __FMN_H__

#include "FMN/cdread.h"
#include "FMN/filemng.h"
#include "FMN/sceecd.h"

extern int g_bUsingCache;
extern unsigned char BitCount;
extern unsigned int BitLong;
extern unsigned int BitLongArray[16384];
extern unsigned int BitLongCount;
extern int FMN_ax_lFileIsOpened[8];
extern struct {
    char ax_cPhysicBuffer[2080];
    int p_cBuffer;
    int lBufferLength;
    int lBufferStartPosition;
    int lBufferIndex;
    int pstHandle;
    int lFilePosition;
    int lFileSize;
    int p_lEntries;
} FMN_ax_stFiles[8];
extern char g_cCDResetEnable;
extern unsigned char g_ucFMNModuleId;

#endif
