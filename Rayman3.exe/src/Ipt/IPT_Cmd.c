#include "INO.h"
#include "IPT.h"
#include <stddef.h>
#include <string.h>

#define IPT_C_lCommandLineHistoric    10
#define IPT_C_lCommandLineLength      78
static char *IPT_gs_szEmptyCommandLine = "";

struct IPT_tdstLineCommand_ {
    char szAction[78];
    char szAllParameters[78];
    char szParameters[10][78];
    unsigned char ucNumberOfParameters;
};

struct IPT_tdstLineCommand_ IPT_g_hLineCommand;

void IPT_fn_vDecomposeCommandLine(void);
void IPT_fn_vCleanString(char *szString);
char IPT_fn_cSearchCommandInCommandList(void);
void IPT_fn_vSearchValidCommandByLetters(void);
void IPT_fn_vAddCommandLineInHistoric(char *szCommand);
char *IPT_fn_szFindPreviousCommandInHistoric(void);
char *IPT_fn_szFindNextCommandInHistoric(void);

char IPT_fn_cReadCommand(void)
{
    struct stDevice*         hDevice = IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;
    struct INO_tdstKeyboardState_ *p_stState;
    char                  cReturn = 0;
    char                  cKey;
    unsigned long         i;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice && INO_M_wReadDevice(hDevice))
    {
        for (i = 0; i < IPT_g_hInputStructure.ulNumberOfCommandElement; i++)
            IPT_g_hInputStructure.d_stCommandElementArray[i].ucState = 0;

        if (IPT_g_hInputStructure.hSwapCommandMode != NULL && (unsigned char)IPT_fn_bIsEntryActionValid(IPT_g_hInputStructure.hSwapCommandMode) == IPT_C_TRUE)
            cReturn = 2;
        else if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hDevice), 28) || INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hDevice), 156))
        {
            strcpy(IPT_g_hInputStructure.szLineCommand, IPT_g_hInputStructure.szInternLineCommand);
            IPT_g_hInputStructure.szInternLineCommand[0] = 0;
            IPT_g_hInputStructure.szSearchedLineCommand[0] = -1;
            IPT_g_hInputStructure.hSearchedCommand = NULL;
            IPT_fn_vAddCommandLineInHistoric(IPT_g_hInputStructure.szLineCommand);
            IPT_fn_vDecomposeCommandLine();
            cReturn = IPT_fn_cSearchCommandInCommandList();
        }
        else if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hDevice), 200))
            strcpy(IPT_g_hInputStructure.szInternLineCommand, IPT_fn_szFindPreviousCommandInHistoric());
        else if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hDevice), 208))
            strcpy(IPT_g_hInputStructure.szInternLineCommand, IPT_fn_szFindNextCommandInHistoric());
        else if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hDevice), 15))
        {
            if (IPT_g_hInputStructure.szSearchedLineCommand[0] == -1)
                strcpy(IPT_g_hInputStructure.szSearchedLineCommand, IPT_g_hInputStructure.szInternLineCommand);
            IPT_fn_vSearchValidCommandByLetters();
        }
        else if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hDevice), 14))
        {
            IPT_g_hInputStructure.szSearchedLineCommand[0] = -1;
            IPT_g_hInputStructure.hSearchedCommand = NULL;
            if (strlen(IPT_g_hInputStructure.szInternLineCommand))
                IPT_g_hInputStructure.szInternLineCommand[strlen(IPT_g_hInputStructure.szInternLineCommand) - 1] = 0;
        }
        else
        {
            cKey = IPT_fn_cGetValidAsciiKey(" ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz1234567890-+*/.=$^%!:_[]{}()");
            if (cKey)
            {
                IPT_g_hInputStructure.szSearchedLineCommand[0] = -1;
                IPT_g_hInputStructure.hSearchedCommand = NULL;
                i = strlen(IPT_g_hInputStructure.szInternLineCommand);
                if (i < IPT_C_lCommandLineLength - 1)
                {
                    IPT_g_hInputStructure.szInternLineCommand[i] = cKey;
                    IPT_g_hInputStructure.szInternLineCommand[i + 1] = 0;
                    _strupr(IPT_g_hInputStructure.szInternLineCommand);
                }
            }
        }
    }
    return cReturn;
}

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

void IPT_fn_vClearCommandLines(void)
{
    unsigned long i;

    for (i = 0; i < IPT_C_lCommandLineHistoric; i++)
        IPT_g_hInputStructure.szLastLineCommand[i][0] = 0;
}

void IPT_fn_vInitCommandClearLines(struct IPT_tdstEntryElement_ *hClearCommandMode)
{
    IPT_g_hInputStructure.hClearCommandMode = hClearCommandMode;
}

void IPT_fn_vInitCommandLinesSwapper(struct IPT_tdstEntryElement_ *hSwapCommandMode)
{
    IPT_g_hInputStructure.hSwapCommandMode = hSwapCommandMode;
}

char *IPT_fn_szGetInternalCommandLine(void)
{
    return IPT_g_hInputStructure.szInternLineCommand;
}

char *IPT_fn_szGetCommandLine(void)
{
    return IPT_g_hInputStructure.szLineCommand;
}

void IPT_fn_vDecomposeCommandLine(void)
{
    char *szParameter = IPT_g_hInputStructure.szLineCommand;

    IPT_fn_vCleanString(szParameter);
    strcpy(IPT_g_hLineCommand.szAction, IPT_g_hInputStructure.szLineCommand);
    if (strchr(IPT_g_hLineCommand.szAction, ' ') != NULL)
        *strchr(IPT_g_hLineCommand.szAction, ' ') = 0;
    if (strchr(IPT_g_hInputStructure.szLineCommand, ' ') != NULL)
        strcpy(IPT_g_hLineCommand.szAllParameters, strchr(IPT_g_hInputStructure.szLineCommand, ' ') + 1);
    IPT_g_hLineCommand.ucNumberOfParameters = 0;
    while (IPT_g_hLineCommand.ucNumberOfParameters < 10 && (szParameter = strchr(szParameter, ' ')) != NULL)
    {
        szParameter++;
        strcpy(IPT_g_hLineCommand.szParameters[IPT_g_hLineCommand.ucNumberOfParameters], szParameter);
        if (strchr(IPT_g_hLineCommand.szParameters[IPT_g_hLineCommand.ucNumberOfParameters], ' ') != NULL)
            *strchr(IPT_g_hLineCommand.szParameters[IPT_g_hLineCommand.ucNumberOfParameters], ' ') = 0;
        IPT_g_hLineCommand.ucNumberOfParameters++;
    }
}

unsigned char IPT_fn_bIsCommandValid(struct IPT_tdstCommandElement_ *hCommand)
{
    unsigned char bReturn = 0;

    if (hCommand != NULL && hCommand->ucState)
        bReturn = 1;
    return bReturn;
}

char *IPT_fn_szCommandLineAction(void)
{
    return IPT_g_hLineCommand.szAction;
}

char *IPT_fn_szCommandLineAllParameters(void)
{
    return IPT_g_hLineCommand.szAllParameters;
}

char *IPT_fn_szCommandLineAllParametersFrom(unsigned long ulParameter)
{
    char         *szParameters = IPT_g_hLineCommand.szAllParameters;
    unsigned long i;

    for (i = 0; i < ulParameter; i++)
        szParameters = strchr(szParameters, ' ') + 1;
    return szParameters;
}

char *IPT_fn_szCommandLineParameter(long lParameter)
{
    return IPT_g_hLineCommand.szParameters[lParameter];
}

unsigned char IPT_fn_ucCommandLineNumberOfParameters(void)
{
    return IPT_g_hLineCommand.ucNumberOfParameters;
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

char IPT_fn_cSearchCommandInCommandList(void)
{
    char          cReturn = -1;
    unsigned long i;

    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfCommandElement; i++)
        if (strcmp(IPT_fn_szCommandLineAction(), IPT_g_hInputStructure.d_stCommandElementArray[i].p_szCommand) == 0)
        {
            if (IPT_g_hLineCommand.ucNumberOfParameters >= IPT_g_hInputStructure.d_stCommandElementArray[i].ucNumberOfParamMin
                && IPT_g_hLineCommand.ucNumberOfParameters <= IPT_g_hInputStructure.d_stCommandElementArray[i].ucNumberOfParamMax)
            {
                cReturn = 1;
                IPT_g_hInputStructure.d_stCommandElementArray[i].ucState = 1;
            }
            else
                cReturn = -2;
        }
    return cReturn;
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

unsigned long IPT_fn_ulGetNumberOfCommand(void)
{
    return IPT_g_hInputStructure.ulNumberOfCommandElement;
}

void IPT_fn_vGetCommandeSyntaxe(unsigned long ulCommand, char **p_szCommand, long *p_lParamMin, long *p_lParamMax, char **p_szHelpLine)
{
    struct IPT_tdstCommandElement_ *hCommand = &IPT_g_hInputStructure.d_stCommandElementArray[ulCommand];

    *p_szCommand = hCommand->p_szCommand;
    *p_szHelpLine = hCommand->p_szHelpLine;
    *p_lParamMin = hCommand->ucNumberOfParamMin;
    *p_lParamMax = hCommand->ucNumberOfParamMax;
}
