#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "FMN.h"
#include "GAM.h"
#include "HMU.h"
#include "MNC.h"
#include "ago.h"
#include "LDR/Specif/u_string.h"

#include "ERM.h"

extern long DAT_007d9cc4;
int FUN_00445880(void);
char *FUN_004464b0(void);
void FUN_004fefa0(char *szName);
extern char g_szCDRomPath[];

struct anon_0 {
    unsigned int u32AreaId;
    unsigned int u32Offset;
};

struct _tdstLink {
    unsigned int u32AreaOffset;
    unsigned int u32AreaId;
    unsigned int u32CMBOffset;
    unsigned int u32CMBAreaId;
};

struct anon_1 {
    int pPtrAddress;
    int pPtrOldValue;
};

static unsigned int g_ulAreaChecksum;

struct {
    struct anon_1* pstOldLinks;
    unsigned int u32NbLinks;
} g_a_stOldLinkPointers[250];

void (*g_MNC_fn_vDefaultDeallocator)(void*);

long DAT_005c4f04 = 62100495;
long DAT_00754f2c = 0;
FILE *DAT_00754f34 = NULL;
char DAT_0083bf20[256];
char* g_a_pcAreaBasePointers[250];
char* g_a_pcEndOfArea[250];

__inline unsigned int MNC_fn_ulComputeChecksum(char* _pcBuffer, unsigned int _u32Size)
{
    unsigned int u32Checksum;
    unsigned int* pu32Buffer;
    unsigned int i;

    u32Checksum = 0;
    pu32Buffer = (unsigned int*)_pcBuffer;
    for (i = 0; i < (_u32Size >> 2); i++)
        u32Checksum += *pu32Buffer++;
    for (i = 0; i < (_u32Size & 3); i++)
        u32Checksum += ((unsigned char*)pu32Buffer)[i];
    return u32Checksum;
}

#pragma optimize("", off)
void FUN_004fe910(char* _pcBuffer, unsigned int _u32Size)
{
    g_ulAreaChecksum = MNC_fn_ulComputeChecksum(_pcBuffer, _u32Size);
}

void* MNC_fn_pvDefaultAllocator(unsigned int u32Size)
{
    return HMU_fn_p_vMalloc(u32Size, 0);
}
#pragma optimize("", on)

#pragma optimize("", off)
void MNC_fn_vDefaultDeallocator(void* pvPointer)
{
    HMU_fn_vFree(&pvPointer, 0);
}
#pragma optimize("", on)

#pragma optimize("", off)
int FUN_004fe990(void)
{
    char szErrorText[256];
    long lCDIndex;
    char szWindowTitle[256];
    char szIniPath[260];
    char szLanguage[256];

    GetWindowsDirectoryA(szIniPath, sizeof(szIniPath));
    strcat(szIniPath, "/UbiSoft/Ubi.ini");
    GetPrivateProfileStringA("Rayman3", "Language", "English", szLanguage, 255, szIniPath);
    if (DAT_007d9cc4)
        lCDIndex = 0;
    else
        lCDIndex = FUN_00445880();
    switch (lCDIndex)
    {
    case 0:
    {
        char *szVolumeName = FUN_004464b0();

        if (!stricmp(szLanguage, "French"))
        {
            sprintf(szErrorText, "Veuillez insérer le CD 2 ou le CD 3 dans votre lecteur CD-ROM.");
            sprintf(szWindowTitle, "Impossible de trouver le CD de %s", "Rayman III");
        }
        else if (!stricmp(szLanguage, "Spanish"))
        {
            sprintf(szErrorText, "Introduce el CD 2 o CD 3 de Rayman 3 en la unidad de CD-ROM.");
            sprintf(szWindowTitle, "CD de %s no válido", "Rayman III");
        }
        else if (!stricmp(szLanguage, "Italian"))
        {
            sprintf(szErrorText, "Inserisci il CD 2 o CD 3 di Rayman 3 nel lettore CD-ROM.");
            sprintf(szWindowTitle, "Impossibile trovare il CD di %s", "Rayman III");
        }
        else if (!stricmp(szLanguage, "German"))
        {
            sprintf(szErrorText, "Bitte legen Sie CD 2 oder CD 3 von Rayman 3 in Ihr CD-ROM Laufwerk ein..");
            sprintf(szWindowTitle, "Die %s CD-ROM kann nicht gelesen werden", "Rayman III");
        }
        else
        {
            sprintf(szErrorText, "Please insert the CD 2 or the CD 3 in the CD-ROM drive.");
            sprintf(szWindowTitle, "%s CD not found", "Rayman III");
        }
        while (stricmp(szVolumeName, "R3_CD2") && stricmp(szVolumeName, "R3_CD3"))
        {
            if (Erm_fn_iMessageBox(szErrorText, szWindowTitle, MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            szVolumeName = FUN_004464b0();
        }
        break;
    }
    case 1:
    {
        char *szVolumeName = FUN_004464b0();

        if (!stricmp(szLanguage, "French"))
        {
            sprintf(szErrorText, "Veuillez insérer le CD 2 dans votre lecteur CD-ROM.");
            sprintf(szWindowTitle, "Impossible de trouver le CD de %s", "Rayman III");
        }
        else if (!stricmp(szLanguage, "Spanish"))
        {
            sprintf(szErrorText, "Introduce el CD 2 de Rayman 3 en la unidad de CD-ROM.");
            sprintf(szWindowTitle, "CD de %s no válido", "Rayman III");
        }
        else if (!stricmp(szLanguage, "Italian"))
        {
            sprintf(szErrorText, "Inserisci il CD 2 di Rayman 3 nel lettore CD-ROM.");
            sprintf(szWindowTitle, "Impossibile trovare il CD di %s", "Rayman III");
        }
        else if (!stricmp(szLanguage, "German"))
        {
            sprintf(szErrorText, "Bitte legen Sie CD 2 von Rayman 3 in Ihr CD-ROM Laufwerk ein.");
            sprintf(szWindowTitle, "Die %s CD-ROM kann nicht gelesen werden", "Rayman III");
        }
        else
        {
            sprintf(szErrorText, "Please insert the CD 2 in the CD-ROM drive.");
            sprintf(szWindowTitle, "%s CD not found", "Rayman III");
        }
        while (stricmp(szVolumeName, "R3_CD2"))
        {
            if (Erm_fn_iMessageBox(szErrorText, szWindowTitle, MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            szVolumeName = FUN_004464b0();
        }
        break;
    }
    case 2:
    {
        char *szVolumeName = FUN_004464b0();

        if (!stricmp(szLanguage, "French"))
        {
            sprintf(szErrorText, "Veuillez insérer le CD 3 dans votre lecteur CD-ROM.");
            sprintf(szWindowTitle, "Impossible de trouver le CD de %s", "Rayman III");
        }
        else if (!stricmp(szLanguage, "Spanish"))
        {
            sprintf(szErrorText, "Introduce el CD 3 de Rayman 3 en la unidad de CD-ROM.");
            sprintf(szWindowTitle, "CD de %s no válido", "Rayman III");
        }
        else if (!stricmp(szLanguage, "Italian"))
        {
            sprintf(szErrorText, "Inserisci il CD 3 di Rayman 3 nel lettore CD-ROM.");
            sprintf(szWindowTitle, "Impossibile trovare il CD di %s", "Rayman III");
        }
        else if (!stricmp(szLanguage, "German"))
        {
            sprintf(szErrorText, "Bitte legen Sie CD 3 von Rayman 3 in Ihr CD-ROM Laufwerk ein.");
            sprintf(szWindowTitle, "Die %s CD-ROM kann nicht gelesen werden", "Rayman III");
        }
        else
        {
            sprintf(szErrorText, "Please insert the CD 3 in the CD-ROM drive.");
            sprintf(szWindowTitle, "%s CD not found", "Rayman III");
        }
        while (stricmp(szVolumeName, "R3_CD3"))
        {
            if (Erm_fn_iMessageBox(szErrorText, szWindowTitle, MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            szVolumeName = FUN_004464b0();
        }
        break;
    }
    default:
        Erm_fn_iMessageBox("Error retrieving map location", "Error", MB_TOPMOST | MB_ICONEXCLAMATION);
        exit(-1);
        break;
    }
    return 0;
}
#pragma optimize("", on)

#pragma optimize("", off)
void FUN_004fefa0(char *szName)
{
    long i;

    i = 0;
    while (szName[i] != 0)
    {
        if (i & 1)
            szName[i] = szName[i] + 1;
        else
            szName[i] = szName[i] - 1;
        i++;
    }
}
#pragma optimize("", on)

#pragma optimize("", off)
int FUN_004ff000(void)
{
    long iRand;
    char *szVolumeName;

    szVolumeName = FUN_004464b0();
    if (!stricmp(szVolumeName, "R3_CD2"))
    {
        iRand = rand() * 4 / RAND_MAX;
        switch (iRand)
        {
        case 0:
            strcpy(DAT_0083bf20, "whedpr]hossn/ajj");
            DAT_00754f2c = 26306400;
            break;
        case 1:
            strcpy(DAT_0083bf20, "whedpr]lfmv01-chl");
            DAT_00754f2c = 17646901;
            break;
        case 2:
            strcpy(DAT_0083bf20, "whedpr]rx`no60/ajj");
            DAT_00754f2c = 18386102;
            break;
        default:
            strcpy(DAT_0083bf20, "h`nde`u`cho[xnske[tnvme[e`u`/gts");
            DAT_00754f2c = 494400828;
            break;
        }
    }
    else if (!stricmp(szVolumeName, "R3_CD3"))
    {
        iRand = rand() * 6 / RAND_MAX;
        switch (iRand)
        {
        case 0:
            strcpy(DAT_0083bf20, "whedpr]ebbu13-chl");
            DAT_00754f2c = 18907800;
            break;
        case 1:
            strcpy(DAT_0083bf20, "whedpr]jo`7//ajj");
            DAT_00754f2c = 21871001;
            break;
        case 2:
            strcpy(DAT_0083bf20, "whedpr]lfmv11-chl");
            DAT_00754f2c = 28943202;
            break;
        case 3:
            strcpy(DAT_0083bf20, "whedpr]lfmv21-chl");
            DAT_00754f2c = 60848303;
            break;
        case 4:
            strcpy(DAT_0083bf20, "whedpr]lptos5w/ajj");
            DAT_00754f2c = -7832396;
            break;
        default:
            strcpy(DAT_0083bf20, "whedpr]nvssn/ajj");
            DAT_00754f2c = 32594205;
            break;
        }
    }
    else
        return 0;
    return 1;
}
#pragma optimize("", on)

#pragma optimize("", off)
void FUN_004ff390(void)
{
    char szName[256];

    FUN_004fefa0(DAT_0083bf20);
    DAT_005c4f04 = rand();
    DAT_00754f34 = fopen(DAT_0083bf20, "rb");
    if (DAT_00754f34 == NULL)
    {
        strcpy(szName, DAT_0083bf20);
        sprintf(DAT_0083bf20, "%s\\%s", g_szCDRomPath, szName);
        DAT_00754f34 = fopen(DAT_0083bf20, "rb");
        memset(szName, 0, 255);
    }
    memset(DAT_0083bf20, 0, 255);
    FUN_004fefa0(DAT_0083bf20);
}
#pragma optimize("", on)

#pragma optimize("", off)
long FUN_004ff4b0(void)
{
    if (DAT_00754f34 != NULL)
    {
        DAT_005c4f04 = rand();
        fseek(DAT_00754f34, 0, SEEK_END);
        DAT_005c4f04 = ftell(DAT_00754f34);
        fclose(DAT_00754f34);
        DAT_00754f34 = NULL;
    }
    return DAT_005c4f04;
}
#pragma optimize("", on)

#include <io.h>
#include <fcntl.h>
#pragma optimize("", off)
char* MNC_fn_pcLoadAreaWithAllocator(char* _szAreaName, unsigned int _u32AreaId, MNC_tfnAllocator_ _pfnAllocator)
{
    char szFilename[256];
    char szName[260];
    unsigned int* pu32Adr;
    int fh;
    unsigned int u32FileSize;
    unsigned int u32Area;
    struct _tdstLink* pstLinksTable;
    unsigned int i;
    unsigned int u32NbPointers;
    char* pcPtrFile;
    unsigned int u32NbLinks;
    struct anon_0* pstPtrTable;
    unsigned int u32DataSize;
    unsigned int u32AreaSize;
    struct anon_1* pstOldLinkPointers;

    FUN_00447860();
    g_a_pcEndOfArea[_u32AreaId] = NULL;
    strcpy(szFilename, _szAreaName);
    strcat(szFilename, ".lvl");
    fh = _open(szFilename, _O_BINARY);
    if (fh == -1)
    {
        strcpy(szName, szFilename);
        sprintf(szFilename, "%s\\%s", g_szCDRomPath, szName);
        fh = _open(szFilename, _O_BINARY);
        while (fh == -1)
            fh = _open(szFilename, _O_BINARY);
    }
    FUN_00447890();

    if (_filelength(fh) <= 4)
    {
        _close(fh);
        return NULL;
    }
    if (_read(fh, &u32NbLinks, 4) != 4)
        return NULL;

    u32FileSize = _filelength(fh) - 4;
    u32DataSize = u32FileSize;
    u32AreaSize = u32FileSize;
    HMU_fn_vSetMemoriesInBinaryMode();
    g_a_pcAreaBasePointers[_u32AreaId] = (char*)_pfnAllocator(u32AreaSize);
    g_a_pcEndOfArea[_u32AreaId] = g_a_pcAreaBasePointers[_u32AreaId] + u32AreaSize;
    if (u32NbLinks == 0)
        g_a_stOldLinkPointers[_u32AreaId].pstOldLinks = NULL;
    else
        g_a_stOldLinkPointers[_u32AreaId].pstOldLinks = (struct anon_1*)_pfnAllocator(u32NbLinks * sizeof(struct anon_1));
    g_a_stOldLinkPointers[_u32AreaId].u32NbLinks = u32NbLinks;

    if (_read(fh, g_a_pcAreaBasePointers[_u32AreaId], u32AreaSize) != (int)u32AreaSize)
        return NULL;
    _close(fh);
    FUN_004fe910(g_a_pcAreaBasePointers[_u32AreaId], u32DataSize);

    strcpy(szFilename, _szAreaName);
    strcat(szFilename, ".ptr");
    FUN_00447860();
    fh = _open(szFilename, _O_BINARY);
    if (fh == -1)
    {
        strcpy(szName, szFilename);
        sprintf(szFilename, "%s\\%s", g_szCDRomPath, szName);
        fh = _open(szFilename, _O_BINARY);
        while (fh == -1)
        {
            if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            fh = _open(szFilename, _O_BINARY);
        }
    }
    FUN_00447890();

    u32FileSize = _filelength(fh);
    u32AreaSize = u32FileSize;
    pcPtrFile = (char*)HMU_fn_p_vMalloc(u32AreaSize, 0);
    if (_read(fh, pcPtrFile, u32AreaSize) != (int)u32AreaSize)
        return NULL;
    _close(fh);

    u32NbPointers = *(unsigned int*)pcPtrFile;
    pstPtrTable = (struct anon_0*)(pcPtrFile + 4);
    pstLinksTable = (struct _tdstLink*)(pcPtrFile + 4 + *(unsigned int*)pcPtrFile * sizeof(struct anon_0));
    pstOldLinkPointers = g_a_stOldLinkPointers[_u32AreaId].pstOldLinks;

    for (i = 0; i < u32NbPointers; i++)
    {
        pu32Adr = (unsigned int*)(g_a_pcAreaBasePointers[_u32AreaId] + pstPtrTable[i].u32Offset);
        if (pstPtrTable[i].u32AreaId == 2 || pstPtrTable[i].u32AreaId == 3)
            u32Area = pstPtrTable[i].u32AreaId + 2 - fn_lGetTransitionBloc();
        else
            u32Area = pstPtrTable[i].u32AreaId;
        *pu32Adr += (unsigned int)g_a_pcAreaBasePointers[u32Area];
    }

    for (i = 0; i < u32NbLinks; i++)
    {
        if (pstLinksTable[i].u32AreaId == 2 || pstLinksTable[i].u32AreaId == 3)
            u32Area = pstLinksTable[i].u32AreaId + 2 - fn_lGetTransitionBloc();
        else
            u32Area = pstLinksTable[i].u32AreaId;
        pu32Adr = (unsigned int*)(g_a_pcAreaBasePointers[u32Area] + pstLinksTable[i].u32AreaOffset);
        pstOldLinkPointers->pPtrAddress = (int)pu32Adr;
        pstOldLinkPointers->pPtrOldValue = *pu32Adr;
        pstOldLinkPointers++;
        if (pstLinksTable[i].u32CMBAreaId == 2 || pstLinksTable[i].u32CMBAreaId == 3)
            u32Area = pstLinksTable[i].u32CMBAreaId + 2 - fn_lGetTransitionBloc();
        else
            u32Area = pstLinksTable[i].u32CMBAreaId;
        *pu32Adr = (unsigned int)(g_a_pcAreaBasePointers[u32Area] + pstLinksTable[i].u32CMBOffset);
    }

    HMU_fn_vFree(&pcPtrFile, 0);
    return g_a_pcAreaBasePointers[_u32AreaId];
}
#pragma optimize("", on)

void MNC_fn_vUnLoadAreaWithDeallocator(unsigned int _u32AreaId, void (*_fn_vDeallocator)(void*))
{
    struct anon_1* pstOldLinkPointers;
    unsigned int u32NbLinks;
    unsigned int i;

    pstOldLinkPointers = g_a_stOldLinkPointers[_u32AreaId].pstOldLinks;
    u32NbLinks = g_a_stOldLinkPointers[_u32AreaId].u32NbLinks;

    if (_u32AreaId == 4 || _u32AreaId == 0 || !fn_bLevelHasTransitionMemory())
    {
        for (i = 0; i < u32NbLinks; i++)
        {
            *(int*)pstOldLinkPointers->pPtrAddress = pstOldLinkPointers->pPtrOldValue;
            pstOldLinkPointers++;
        }
    }
    else
    {
        for (i = 0; i < u32NbLinks; i++)
        {
            if (*(char**)pstOldLinkPointers->pPtrAddress >= g_a_pcAreaBasePointers[_u32AreaId] && *(char**)pstOldLinkPointers->pPtrAddress <= g_a_pcEndOfArea[_u32AreaId])
                *(int*)pstOldLinkPointers->pPtrAddress = pstOldLinkPointers->pPtrOldValue;
            pstOldLinkPointers++;
        }
    }

    _fn_vDeallocator(g_a_pcAreaBasePointers[_u32AreaId]);
    if (g_a_stOldLinkPointers[_u32AreaId].pstOldLinks != NULL)
        _fn_vDeallocator(g_a_stOldLinkPointers[_u32AreaId].pstOldLinks);
    g_a_pcAreaBasePointers[_u32AreaId] = NULL;
    g_a_stOldLinkPointers[_u32AreaId].pstOldLinks = NULL;
}

char* MNC_fn_pcLoadArea(char* _szAreaName, unsigned int _u32AreaId)
{

    HMU_fn_vSetMemoriesInBinaryMode();

    return MNC_fn_pcLoadAreaWithAllocator(_szAreaName, _u32AreaId, MNC_fn_pvDefaultAllocator);
}

void MNC_fn_pcUnLoadArea(unsigned int _u32AreaId)
{
    HMU_fn_vSetMemoriesInBinaryMode();
    MNC_fn_vUnLoadAreaWithDeallocator(_u32AreaId, MNC_fn_vDefaultDeallocator);
}
