#ifndef __VID_SPECIF_VIBUF_H__
#define __VID_SPECIF_VIBUF_H__

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

extern int CreateSema(struct SemaParam* param);
char* index(const char* s, int c);

#endif
