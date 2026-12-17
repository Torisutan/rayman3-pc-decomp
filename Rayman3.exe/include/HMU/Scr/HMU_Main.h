#ifndef __HMU_SCR_HMU_MAIN_H__
#define __HMU_SCR_HMU_MAIN_H__

struct sceDmaChan;
struct sceGsStoreImage;

typedef struct {
    unsigned DIR : 1;
    unsigned p0 : 1;
    unsigned MOD : 2;
    unsigned ASP : 2;
    unsigned TTE : 1;
    unsigned TIE : 1;
    unsigned STR : 1;
    unsigned p1 : 7;
    unsigned TAG : 16;
} tD_CHCR;
typedef struct {
    tD_CHCR chcr;
} sceDmaChan;
typedef struct {
    unsigned long data[14];
}  sceGsStoreImage;

int sceGsSyncPath(int mode, unsigned short timeout);
void GLI_vGsStoreFrameBufferInto128x128x16__FPUssiis(unsigned short* _DestinationBuffer, short vram, int WIDTH, int HEIGHT, short CurrentPSM);
void InvalidDCache(void* start, void* end);
struct sceDmaChan* sceDmaGetChan(int id);
int sceGsExecStoreImage(struct sceGsStoreImage* sp, void* dstaddr);
int sceGsSetDefStoreImage(struct sceGsStoreImage* sp, short sbp, short sbw, short spsm, short x, short y, short w, short h);

#endif
