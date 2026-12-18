#ifndef __GAM_TEXTFRMT_H__
#define __GAM_TEXTFRMT_H__

#include <stddef.h>

#include "AI/AIBase/AI_Struc.h"
#include "MTH/MTH3d.h"
#include "AI/AIBase/GSParam.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/ActTable.h"
#include "AI/AIGame/EnumVar.h"
#include "MAT/matsp.h"
#include "MAT/matsprot.h"
#include "GAM/Objinit.h"
#include "AI/AIBase/DsgMem.h"
#include "AI/AIGame/EnumAct.h"
#include "AI/AIGame/EnumCond.h"
#include "AI/AIGame/EnumFild.h"
#include "AI/AIGame/EnumFunc.h"
#include "AI/AIGame/EnumKey.h"
#include "AI/AIGame/EnumOper.h"
#include "AI/AIGame/EnumProc.h"
#include "AI/AIBase/StrIntel.h"
#include "AI/AIBase/WParc.h"
#include "AI/AIBase/WPgraphe.h"
#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "GAM/Micros.h"
#include "AI/AIGame/Procedur.h"
#include "COL/CollGO.h"
#include "COL/CollObj.h"
#include "COL/OctreeGO.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/TYPECAM.H"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ChanList.h"
#include "GAM/CineDef.h"
#include "GAM/Family.h"
#include "GAM/GameEng.h"
#include "GAM/GameMenu2D/DisplayMenu2D.h"
#include "GAM/ObjsTbls.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/SOL.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "GAM/STRUCTUR/Specif/Elem_3d.h"
#include "GAM/State.h"
#include "GEO/GEO_Ed/GeoObjEd.h"
#include "GEO/GeoObj.h"
#include "GMT/GmtFunc.h"
#include "IPO/IPO_RLI.h"
#include "IPT/IPT_Str.h"
#include "MEC/DNMCame.h"
#include "MEC/DNMMTH.h"
#include "MEC/MECBase.h"
#include "MOR/specif/morph.h"
#include "PO/Specif/PhObjs.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"
#include "SCT/Sector.h"
#include "SPO/HieDraw.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/cache.h"
#include "MEC/MECTools.h"

struct HIE_tdstSuperObject_;
struct tdstAnim3d_;
struct tdstObjectsTablesList_;
struct tdstState_;

typedef union { struct MTH3D_tdstVector_ v; int i[3]; } tduTfmtV;

struct stInfoTextAffiche_ {
    int bFirstInit;
    unsigned int ulCurrentDelay;
    unsigned int ulTimer;
    unsigned int ulEvent;
    short wCurrentLetterInString;
};

struct stTfmtLineResults_ {
    short wStartChar;
    short wEndChar;
    struct MTH3D_tdstVector_ stLineOrigin;
};

struct stTfmtStatus_ {
    float xScreenWidth;
    float xBaseCharX;
    float xBaseCharZ;
    float xBaseToAddX;
    float xRandomPosRadius;
    float xCharWidth;
    float xLineHeight;
    float xCharZoom;
    float xCurCharZoom;
    float xCurCharWidth;
    struct tdstObjectsTablesList_* hSourceObjectTable;
    char cJustificationMode;
};

extern struct stInfoTextAffiche_ g_stInfoTextAffiche[30];
extern int gp_SuperObjPersoGenerated[30];
extern int OffsetObjectTable;
extern float TFMT_ga_fLetterScale[50];
extern float TFMT_ga_fLetterSpacing[256];
extern unsigned int TFMT_ga_ulNbScale;
extern int g_bFreeTextAfficheBlocs[30];

void TEXT_vComputeLengthOgString(char* p_szString, struct stTfmtStatus_* p_stStatus);
int TFMT_lProcessFormater(struct stTfmtStatus_* p_stStatus, char* szString, unsigned char* p_bLineBreak, unsigned char* p_bStartLine);
char* TFMT_pszReadNextChar(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char* _pszCurrentChar, unsigned char* _p_ucReturnedChar, unsigned char* _p_bLineBreak);
char* TFMT_pszReadNextChar2(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char* _pszCurrentChar, unsigned char* _p_ucReturnedChar, unsigned char* _p_bLineBreak, int bDisplayFullString, short* wCurrentChar, unsigned int* ulEvent, unsigned int** ulDelay, short* wCurrentChar4Channels, unsigned short* p_uwIndexOfChar);
void TFMT_ucClearNumberOfCurrentTextAffiche(struct HIE_tdstSuperObject_* p_SuperObjPersoTreated);
unsigned char TFMT_ucNumberOfCurrentTextAffiche(struct HIE_tdstSuperObject_* p_SuperObjPersoTreated);
unsigned char TFMT_ucSetNumber4CurrentTextAffiche(void);
unsigned short TFMT_uwGetNbCharsFillingALine(struct stTfmtStatus_* p_stStatus, struct HIE_tdstSuperObject_* hSuperObjPerso, char* pszText, float* p_xActualWidth);
void TFMT_vChangeLetter(struct HIE_tdstSuperObject_* hSuperObjPerso, unsigned char ucPosLetter, unsigned char ucLetter);
void TFMT_vInitTextAfficheStructure(void);
void TFMT_vSetDefaultValuesCharacter(float _xCharWidth, float _xLineHeight, float _xCharZoom);
void TFMT_vUpdateScaleTable(char* szText);
void TFMT_vUpdateSpacingTable(char* szText);
short TFMT_wPositionModulesAccordingToText(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char* _pszText, int _lStart, int _lEnd, float _xScreenWidth, struct stTfmtLineResults_* _d_stLineResults, short _wNbLines);
unsigned int TFMT_wPositionModulesAccordingToText2(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char* _pszText, int _lStart, int _lEnd, unsigned char* bFirstTimeZ, short* pwCurrentChar, unsigned int* ulDelay);
struct tdstAnim3d_* fn_p_stGetAnimInState(struct tdstState_* h_State);
void fn_vImplementChannelUpdate(struct HIE_tdstSuperObject_* _hSuperObjPerso, short _wCurrentChar4Channels, short _wSourceObject, float _xBaseCharX, float _xBaseCharZ, float _xCurCharWidth, float _xRandomPosRadius, float _xCurCharZoom);
char* strtok(char* szString, const char* szDelim);

__inline struct HIE_tdstSuperObject_* fn_hGetChannelSuperObject(struct tdst3dData_* h_3dData, unsigned short uwChannel)
{
    struct tdstAChannel_* a_hArrayOfChannels = h_3dData->hArrayOfChannels;
    return a_hArrayOfChannels ? a_hArrayOfChannels[uwChannel].hSupObject : NULL;
}

#endif
