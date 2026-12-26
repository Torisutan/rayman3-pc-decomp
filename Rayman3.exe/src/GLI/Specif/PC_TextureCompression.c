#include "GLI.h"
#include <windows.h>
#include <stddef.h>
#include "ENG.h"
#include "HMU.h"
#include "TEX.h"
#include "GLI/Specif/cache.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GLI/Specif/PC_TextureCompression.h"
#include "GLI/Specif/PC_TextureFormat.h"

unsigned char TEX_ucGetTextureQualityLevel (struct GLI_tdstTexture_ *p_stTexture);

extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[1024];

long FUN_00471880(struct GLI_tdstTexture_ *p_stTexture, long lFormat);

long GLI_lCompressTexturesSizeInX(struct GLI_tdstTexture_ *hTexture, long lFormat)
{
    long lSizeBefore;

    lSizeBefore = FUN_00471880(hTexture, lFormat);
    hTexture->uwWidth >>= 1;
    return lSizeBefore - FUN_00471880(hTexture, lFormat);
}

long GLI_lCompressTexturesSizeInY(struct GLI_tdstTexture_ *hTexture, long lFormat)
{
    long lSizeBefore;

    lSizeBefore = FUN_00471880(hTexture, lFormat);
    hTexture->uwHeight >>= 1;
    return lSizeBefore - FUN_00471880(hTexture, lFormat);
}

long GLI_lCompressTextureSize(struct GLI_tdstTexture_ *hTexture, long lFormat)
{
    long lSize;

    if (hTexture->uwHeight <= 4 || hTexture->uwWidth <= 4)
        return 0;

    lSize = FUN_00471880(hTexture, lFormat);
    hTexture->uwHeight >>= 1;
    hTexture->uwWidth >>= 1;
    return lSize - FUN_00471880(hTexture, lFormat);
}

long TEX_lComputeCompression(unsigned char ucChannel)
{
    long lSize;
    long lLimit;
    long lIdx;
    long lRound;
    long lCredit;
    unsigned long ulMaxSize;

    lSize = GLI_lComputeTexturesSize(ucChannel);
    if (ucChannel == HMU_fn_ucGetLevelNormalMemoryBlock())
        lLimit = GLI_g_stCaps.ulTexturePerChannelMemory[1];
    else if (ucChannel == HMU_fn_ucGetFixNormalMemoryBlock() + 1)
        lLimit = GLI_g_stCaps.ulTexturePerChannelMemory[0];
    else if (ucChannel == HMU_fn_ucGetTransition1NormalMemoryBlock())
        lLimit = GLI_g_stCaps.ulTexturePerChannelMemory[2];
    else
        lLimit = GLI_g_stCaps.ulTexturePerChannelMemory[3];
    if (GLI_g_stCaps.ulDriverCaps & 0x80)
        lLimit -= 0x8000;
    ulMaxSize = GLI_g_stCaps.ulTextureMaxSize;

    if (!(GLI_g_stCaps.ulTextureCaps & 2))
    {
        for (lIdx = 0; lIdx < 1024; lIdx++)
        {
            if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] == ucChannel)
            {
                while (GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->uwWidth > GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->uwHeight)
                    lSize -= GLI_lCompressTexturesSizeInX(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx], GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->bIsAvailable);
                while (GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->uwWidth < GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->uwHeight)
                    lSize -= GLI_lCompressTexturesSizeInY(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx], GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->bIsAvailable);
                while (GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->uwWidth > ulMaxSize)
                {
                    lSize -= GLI_lCompressTexturesSizeInX(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx], GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->bIsAvailable);
                    lSize -= GLI_lCompressTexturesSizeInY(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx], GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->bIsAvailable);
                }
            }
        }
    }
    else
    {
        for (lIdx = 0; lIdx < 1024; lIdx++)
        {
            if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] == ucChannel)
                while (GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->uwWidth > ulMaxSize)
                    lSize -= GLI_lCompressTexturesSizeInX(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx], GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->bIsAvailable);
        }
        for (lIdx = 0; lIdx < 1024; lIdx++)
        {
            if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] == ucChannel)
                while (GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->uwHeight > ulMaxSize)
                    lSize -= GLI_lCompressTexturesSizeInY(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx], GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->bIsAvailable);
        }
    }

    if (lLimit != -1)
    {
        lRound = 10;
        lCredit = 1;
        while (lSize > lLimit && lRound-- > 0)
        {
            if (lCredit)
            {
                lCredit--;
                for (lIdx = 1023; lIdx >= 0 && lSize > lLimit; lIdx--)
                {
                    if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] == ucChannel && TEX_ucGetTextureQualityLevel(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]) == TEX_C_QLOW)
                    {
                        lCredit++;
                        lSize -= GLI_lCompressTextureSize(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx], GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->bIsAvailable);
                        if (lSize >= lLimit)
                            lSize -= GLI_lCompressTextureSize(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx], GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->bIsAvailable);
                    }
                }
            }
            for (lIdx = 0; lIdx < 1024 && lSize > lLimit; lIdx++)
            {
                if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] == ucChannel && TEX_ucGetTextureQualityLevel(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]) != TEX_C_QLOW && TEX_ucGetTextureQualityLevel(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]) != TEX_C_QHIGH)
                    lSize -= GLI_lCompressTextureSize(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx], GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->bIsAvailable);
            }
            for (lIdx = 0; lIdx < 1024 && lSize > lLimit; lIdx++)
            {
                if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] == ucChannel && TEX_ucGetTextureQualityLevel(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]) == TEX_C_QHIGH)
                    lSize -= GLI_lCompressTextureSize(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx], GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->bIsAvailable);
            }
        }
    }
    return 0;
}
