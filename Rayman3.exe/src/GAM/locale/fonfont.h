#ifndef __GAM_LOCALE_FONFONT_H__
#define __GAM_LOCALE_FONFONT_H__

struct FON_tdstGeneral_ {
    unsigned int ulElapsedTime;
    unsigned int hRandomHandle;
    unsigned short uwNumberOfLanguages;
    struct stLanguage_* d_sLanguageArray;
    struct stLanguage_* p_stCommonLanguage;
};

struct stLanguage_ {
    int d_pTextsArray;
    unsigned short uwMaxNumberOfTexts;
    unsigned short uwNumberOfTexts;
};

extern struct FON_tdstGeneral_ FON_g_stGeneral;

#endif
