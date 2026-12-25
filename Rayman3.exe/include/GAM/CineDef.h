#ifndef __GAM_CINEDEF_H__
#define __GAM_CINEDEF_H__

struct CINE_tdstCineActor_;
struct CINE_tdstCine_;
struct MAT_tdstTransformation_;

struct tdstDemoCompressedTransform_ {
    unsigned short uwType;
    short a_sCoef[20];
};

void CINE_CheckEndCineActor(struct CINE_tdstCineActor_* hCineActor);
void CINE_SendRequestsBeginSounds(struct CINE_tdstCineActor_* hElement);
void CINE_SendRequestsEndSounds(struct CINE_tdstCineActor_* hElement);
struct CINE_tdstCine_* CINE_fn_hGetCineAtIndex(int iPos);
struct CINE_tdstCine_* CINE_fn_pFindCine(char* szName);
void CINE_fn_pResetCineList(void);
void SND_fn_vSetPan(int b_pan);
float fn_fUncompressNumber(short n);
void fn_vDecompressTransform(struct MAT_tdstTransformation_* hTransform, struct tdstDemoCompressedTransform_* _p_stCompressedTransform);
void fn_vLaunchEngineCinematics(struct CINE_tdstCine_* hCine);
void fn_vStopEngineCinematics(struct CINE_tdstCine_* hCine);

struct LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt
{
    struct tdstDemoSOList_ *hFirstElementSLk;
    struct tdstDemoSOList_ *hLastElementSLk;
    int lNumberOfElementsSLk;
};
struct tdstDemoSOList_
{
    struct tdstDemoSOList_ *hNextBrotherSLk;
    struct HIE_tdstSuperObject_ *hCharacterSupObject;
    unsigned char ucReInit;
    unsigned char ucDeltaCounter;
    struct MTH3D_tdstVector_ _stTrs;
    struct tdstDemoCompressedTransform_ stCompressedTransform;
    short wStateNumber;
    unsigned short uwCurrentFrame;
    unsigned char ucActivate;
    unsigned char ucTransparence;
};

#endif
