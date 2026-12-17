#ifndef __VID_H__
#define __VID_H__

#include "VID/Specif/VID_Specif.h"
#include "VID/Specif/audiodec.h"
#include "VID/Specif/disp.h"
#include "VID/Specif/main.h"
#include "VID/Specif/read.h"
#include "VID/Specif/readbuf.h"
#include "VID/Specif/strfile.h"
#include "VID/Specif/vibuf.h"
#include "VID/Specif/videodec.h"
#include "VID/VID_Pub.h"

enum {
    sceMpegCbError = 0,
    sceMpegCbNodata = 1,
    sceMpegCbStopDMA = 2,
    sceMpegCbRestartDMA = 3,
    sceMpegCbBackground = 4,
    sceMpegCbTimeStamp = 5,
    sceMpegCbStr = 6,
} ;

#define R3_VID_H

extern int frd;
extern int isStrFileInit;
extern unsigned char g_ucVIDModuleId;

int sceCdStInit(unsigned int bufmax, unsigned int bankmax, unsigned int iop_bufaddr);
int sceLseek(int fd, int offset, int where);
int sceOpen(const char* filename, int flag, ...);
void* sceSifAllocIopHeap(unsigned int size);

#endif
