#ifndef __RND_RND_STR_H__
#define __RND_RND_STR_H__

struct RND_tdstRandom_ {
    unsigned int ulSizeOfTable;
    unsigned int a_ulIndex[50];
    unsigned int hLastUsedIndex;
    unsigned int ulMaxValueInTable;
    float xInverseMaxValueInTable;
    int p_ulTable;
};

extern struct RND_tdstRandom_ RND_g_stRandomStructure;

#endif
