#include "IPT.h"
#include <stddef.h>

#define IPT_C_lCommandLineHistoric    10
#define IPT_C_lCommandLineLength      78
static char          IPT_gs_szCommandLineAllParameters[IPT_C_lCommandLineLength];
static char *IPT_gs_szEmptyCommandLine = "";

void IPT_fn_vInitCommandLines(void)
{
    unsigned long i;

    IPT_g_hInputStructure.szLineCommand[0] = 0;
    IPT_g_hInputStructure.szInternLineCommand[0] = 0;
    IPT_g_hInputStructure.szSearchedLineCommand[0] = -1;
    IPT_g_hInputStructure.hSearchedCommand = NULL;
    IPT_g_hInputStructure.lIndexInHistoricCommand = 0;
    IPT_g_hInputStructure.hSwapCommandMode = NULL;
    IPT_g_hInputStructure.hClearCommandMode = NULL;
    for (i = 0; i < IPT_C_lCommandLineHistoric; i++)
        IPT_g_hInputStructure.szLastLineCommand[i][0] = 0;
}

char *IPT_fn_szCommandLineAllParametersFrom(unsigned long ulParameter)
{
    char         *szParameters = IPT_gs_szCommandLineAllParameters;
    unsigned long i;

    for (i = 0; i < ulParameter; i++)
        szParameters = strchr(szParameters, ' ') + 1;
    return szParameters;
}

void IPT_fn_vCleanString(char *szString)
{
    long i;

    _strupr(szString);
    while (szString[0] == ' ')
        strcpy(szString, szString + 1);
    while (szString[strlen(szString) - 1] == ' ')
        szString[strlen(szString) - 1] = 0;
    for (i = 0; i < (long)strlen(szString) - 1; i++)
        if (szString[i] == ' ' && szString[i + 1] == ' ')
        {
            strcpy(&szString[i], &szString[i + 1]);
            i--;
        }
}

void IPT_fn_vSearchValidCommandByLetters(void)
{
    struct IPT_tdstCommandElement_ *hCommand;
    unsigned char bBegin = 0;
    unsigned char bFound = 0;
    unsigned long i;

    if (IPT_g_hInputStructure.hSearchedCommand == NULL)
    {
        IPT_g_hInputStructure.hSearchedCommand = IPT_g_hInputStructure.d_stCommandElementArray;
        bBegin = 1;
    }
    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfCommandElement; i++)
    {
        hCommand = &IPT_g_hInputStructure.d_stCommandElementArray[i];
        if (bBegin && !bFound && strncmp(IPT_g_hInputStructure.szSearchedLineCommand, hCommand->p_szCommand, strlen(IPT_g_hInputStructure.szSearchedLineCommand)) == 0)
        {
            bFound = 1;
            strcpy(IPT_g_hInputStructure.szInternLineCommand, hCommand->p_szCommand);
            IPT_g_hInputStructure.hSearchedCommand = hCommand;
        }
        if (hCommand == IPT_g_hInputStructure.hSearchedCommand)
            bBegin = 1;
    }
    if (!bFound)
    {
        IPT_g_hInputStructure.hSearchedCommand = NULL;
        strcpy(IPT_g_hInputStructure.szInternLineCommand, IPT_g_hInputStructure.szSearchedLineCommand);
    }
}

void IPT_fn_vAddCommandLineInHistoric(char *szCommand)
{
    unsigned long i;

    IPT_g_hInputStructure.lIndexInHistoricCommand = 0;
    for (i = IPT_C_lCommandLineHistoric - 2; i >= 1; i--)
        strcpy(IPT_g_hInputStructure.szLastLineCommand[i + 1], IPT_g_hInputStructure.szLastLineCommand[i]);
    strcpy(IPT_g_hInputStructure.szLastLineCommand[1], szCommand);
}

char *IPT_fn_szFindPreviousCommandInHistoric(void)
{
    char *szCommand = IPT_gs_szEmptyCommandLine;

    if (IPT_g_hInputStructure.lIndexInHistoricCommand == IPT_C_lCommandLineHistoric)
        IPT_g_hInputStructure.lIndexInHistoricCommand = 0;
    else
        IPT_g_hInputStructure.lIndexInHistoricCommand++;
    if (IPT_g_hInputStructure.szLastLineCommand[IPT_g_hInputStructure.lIndexInHistoricCommand][0] == 0)
        IPT_g_hInputStructure.lIndexInHistoricCommand = 0;
    else
    {
        szCommand = IPT_g_hInputStructure.szLastLineCommand[IPT_g_hInputStructure.lIndexInHistoricCommand];
        if (IPT_g_hInputStructure.lIndexInHistoricCommand == IPT_C_lCommandLineHistoric - 1)
            IPT_g_hInputStructure.lIndexInHistoricCommand = -1;
    }
    return szCommand;
}

char *IPT_fn_szFindNextCommandInHistoric(void)
{
    char *szCommand = IPT_gs_szEmptyCommandLine;

    if (IPT_g_hInputStructure.lIndexInHistoricCommand == -1)
        IPT_g_hInputStructure.lIndexInHistoricCommand = IPT_C_lCommandLineHistoric - 1;
    else
        IPT_g_hInputStructure.lIndexInHistoricCommand--;
    if (IPT_g_hInputStructure.szLastLineCommand[IPT_g_hInputStructure.lIndexInHistoricCommand][0] == 0)
    {
        for (IPT_g_hInputStructure.lIndexInHistoricCommand = IPT_C_lCommandLineHistoric - 1;
             IPT_g_hInputStructure.lIndexInHistoricCommand != 0 && IPT_g_hInputStructure.szLastLineCommand[IPT_g_hInputStructure.lIndexInHistoricCommand][0] == 0;
             IPT_g_hInputStructure.lIndexInHistoricCommand--);
        IPT_g_hInputStructure.lIndexInHistoricCommand++;
    }
    else
    {
        if (IPT_g_hInputStructure.lIndexInHistoricCommand != -1)
            szCommand = IPT_g_hInputStructure.szLastLineCommand[IPT_g_hInputStructure.lIndexInHistoricCommand];
        if (IPT_g_hInputStructure.lIndexInHistoricCommand == 0)
        {
            for (IPT_g_hInputStructure.lIndexInHistoricCommand = IPT_C_lCommandLineHistoric;
                 IPT_g_hInputStructure.lIndexInHistoricCommand != 0 && IPT_g_hInputStructure.szLastLineCommand[IPT_g_hInputStructure.lIndexInHistoricCommand][0] == 0;
                 IPT_g_hInputStructure.lIndexInHistoricCommand--);
            IPT_g_hInputStructure.lIndexInHistoricCommand++;
        }
    }
    return szCommand;
}

void IPT_fn_vGetCommandeSyntaxe(unsigned long ulCommand, char **p_szCommand, long *p_lParamMin, long *p_lParamMax, char **p_szHelpLine)
{
    struct IPT_tdstCommandElement_ *hCommand = &IPT_g_hInputStructure.d_stCommandElementArray[ulCommand];

    *p_szCommand = hCommand->p_szCommand;
    *p_szHelpLine = hCommand->p_szHelpLine;
    *p_lParamMin = hCommand->ucNumberOfParamMin;
    *p_lParamMax = hCommand->ucNumberOfParamMax;
}
