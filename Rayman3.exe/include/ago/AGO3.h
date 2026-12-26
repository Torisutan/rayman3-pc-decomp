#ifndef __AGO3_H__
#define __AGO3_H__

#include "ago/C_Vector.h"

struct AGO3_Part {
    ~AGO3_Part(void) {}
    float m_fCreationTime;
    C_Vector m_Position;
    GLI_tdstMaterial_* m_pMat1;
    unsigned char m_Finished;
    virtual void DesInit(void) {}
    virtual int Kill_Enabled(void) { return 1; }
    virtual void Process(void);
    virtual void Display(GLD_tdstViewportAttributes_* hVp);
};

struct AGO3_Chain : AGO3_Part {
    MTH3D_tdstVector_ m_stPos;
    MTH3D_tdstVector_ m_stVector;
    MTH3D_tdstVector_ m_stIntermediateVector;
    MTH3D_tdstVector_ m_stDirection;
    MTH3D_tdstVector_ m_stIntermediateDirection;
    float m_fSize;
    float m_fIntermediateSize;
    float m_fLinkType;
    float m_fMainSize;
    static MTH3D_tdstVector_ m_stLastPosition;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Init(MTH3D_tdstVector_* p_stStartingPosition, MTH3D_tdstVector_* p_stEndingPosition, GLI_tdstMaterial_* pMat1, float fLinkType);
    void Process(void);
};

struct AGO3_SR_SpriteData {
    MTH3D_tdstVector_ P3;
    MTH3D_tdstVector_ P4;
    MTH3D_tdstVector_ P5;
    MTH3D_tdstVector_ P6;
};

struct AGO3_LE_SpriteData {
    float fSize;
    float fTransparency;
    float fAngle;
    MTH3D_tdstVector_ stPosition;
    MTH3D_tdstVector_ stDirection;
};

struct AGO3_LightExplosion : AGO3_Part {
    int m_pLightMat;
    MTH3D_tdstVector_ m_stDirection;
    float m_fSize;
    float m_fDuration;
    int m_bInit;
    unsigned int m_ulCloudID;
    AGO3_LE_SpriteData m_a_stCloud[12];
    AGO3_LE_SpriteData m_a_stParticle[20];
    unsigned int m_a_ulParticleID[20];
    static float m_a_fCloudExpansionTrajectory1[];
    static float m_a_fCloudExpansionTrajectory2[];
    static float m_a_fAnimatedCloud[][4];
    static float m_a_fParticleID[][4];
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* p_stPosition, MTH3D_tdstVector_* p_stDirection, GLI_tdstMaterial_* pMat1, float fSize);
    void DesInit(void);
    AGO3_LightExplosion(void);
};

struct AGO3_SBS_tdstSnowPart_ {
    MTH3D_tdstVector_ stPartPos;
    MTH3D_tdstVector_ stPartDir;
    float fSize;
    float fAngle;
    float fAlpha;
};

struct AGO3_SimpleSparks : AGO3_Part {
    unsigned int m_hArray;
    float m_fTransparency;
    unsigned int m_NbParticles;
    float m_fSize;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void DesInit(void);
    void Init(MTH3D_tdstVector_* pPosition, GLI_tdstMaterial_* pMat1, MTH3D_tdstVector_* pParam, float fParameter);
};

struct AGO3_CR_SpriteData {
    float fSize;
    float fTransparency;
    float fPosition;
    unsigned int ulType;
};

struct AGO3_CanRipple : AGO3_Part {
    float m_fMainSize;
    float m_fTime;
    float m_fTime2;
    AGO3_CR_SpriteData m_a_stSprite[4];
    unsigned int m_ulDirection;
    unsigned int m_ulFirstSprite;
    MTH3D_tdstVector_ m_stInitialPosition;
    MTH3D_tdstVector_ m_stAdditionnalVector;
    int m_bRegeneration;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* p_stStartingPosition, MTH3D_tdstVector_* p_stDirection, GLI_tdstMaterial_* pMat1, float fStartStop);
    AGO3_CanRipple(void);
};

struct AGO3_WEF_SpriteData {
    float fSize;
    float fTransparency;
    MTH3D_tdstVector_ stPosition;
    MTH3D_tdstVector_ stInitialPosition;
    MTH3D_tdstVector_ stAdditionnalVector;
    unsigned int ulNbIntermediates;
    MTH3D_tdstVector_ a_stIntermediatePosition[10];
};

struct AGO3_WaveEnvelopedFist : AGO3_Part {
    float m_fMainSize;
    MTH3D_tdstVector_ m_a_stPosition[2];
    unsigned int m_a_ulNbAGOs[2];
    unsigned int m_a_ulFirstFree[2];
    unsigned int m_a_ulFirstSet[2];
    unsigned int m_a_ulColor[2];
    AGO3_WEF_SpriteData m_stSprite[2][64];
    static int m_hHandle;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fColor);
    void DesInit(void);
    AGO3_WaveEnvelopedFist(void);
};

struct AGO3_FS_SpriteData {
    float fSize;
    float fTransparency;
    MTH3D_tdstVector_ stPosition;
    MTH3D_tdstVector_ a_stSpritePosition[6][6];
    unsigned int a_ulType[6];
    C_Vector a_stSpriteDirection[2];
    unsigned int ulNbIntermediates;
};

struct AGO3Smoke_InternalData_ {
    C_Vector Position;
    C_Vector Direction;
    float fTransparency;
    float fRotationSpeed;
    float fCurrentAngle;
    float fSize;
    float fAnimationSpeed;
    float fCurrentAnimTime;
};

struct AGO3_Smoke : AGO3_Part {
    AGO3Smoke_InternalData_ m_Sprites[8];
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, GLI_tdstMaterial_* pMat1, float fParameter);
};

struct AGO3_ScoreDisplay : AGO3_Part {
    float m_fMainSize;
    float m_fDisplayDuration;
    float m_fFadeDuration;
    float m_fCurrentTime;
    float m_fTransparency;
    float m_fCurrentFadeTime;
    unsigned int m_dwScoreID;
    static const float m_a_fUV[12][2];
    static const float m_a_fSize[4];
    static int m_a_dwScore[12];
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fScore);
};

struct AGO3_LinkChainComputing : AGO3_Part {
    MTH3D_tdstVector_ m_stInitialFistPosition[2];
    int m_bInitWasDone;
    int m_bCanDisplay;
    int m_bLightning;
    GLI_tdstMaterial_* m_pLightningMat;
    MTH3D_tdstVector_ m_a_stLinkPos[100];
    MTH3D_tdstVector_ m_a_stLLinkPos[50];
    unsigned int m_ulNbLinks;
    unsigned int m_ulNbLightnings;
    float m_fImpulseDuration;
    float m_fImpulseTime;
    int m_bImpulse;
    static int m_hHandle;
    void DesInit(void);
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* p_stStartingPosition, MTH3D_tdstVector_* p_stEndingDirection, GLI_tdstMaterial_* pMat1, float fFist);
    AGO3_LinkChainComputing(void);
};

struct AGO3_TFS_SpriteData {
    float fSize;
    float fTransparency;
    MTH3D_tdstVector_ stPosition;
    MTH3D_tdstVector_ a_stSpritePosition[6][6];
    unsigned int a_ulType[6];
    C_Vector a_stSpriteDirection[2];
    unsigned int ulNbIntermediates;
    MTH3D_tdstVector_ a_stIntermediatePosition[5];
};

struct AGO3_HU_SpriteData {
    float fSize;
    float fTransparency;
    float fPositionZ;
    MTH3D_tdstVector_* pstInitialPosition;
    MTH3D_tdstVector_* pstAdditionnalVector;
};

struct AGO3_HurricaneUpper : AGO3_Part {
    float m_fMainSize;
    float m_fMainRotation;
    AGO3_HU_SpriteData m_a_stSprite[25];
    unsigned int m_ulFirstSprite;
    MTH3D_tdstVector_ m_a_stInitialPosition[25];
    MTH3D_tdstVector_ m_a_stAdditionnalVector[25];
    int m_bAlive;
    int m_bIsActive;
    MTH3D_tdstVector_ m_Position;
    float m_fTime;
    float m_fEndTime;
    AGO3_HurricaneUpper(void);
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter);
    int Kill_Enabled(void);
};

struct AGO3_Transition : AGO3_Part {
    float m_fFadeDelay;
    float m_fDelayBeforeMessage;
    float m_fTime;
    float m_fTimeSinceLoadingMessage;
    float m_fMessagePosition[2];
    float m_fThreeDotsPosition[2];
    char m_szLoadingMessage[28];
    char m_szDots[12];
    unsigned int m_dwNbDots;
    unsigned int m_dwNbDisplayedDots;
    void DisplayLoadingMessage(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    static char m_szThreeDots[4];
    static int m_hHandle;
    void DesInit(void);
    void Display(GLD_tdstViewportAttributes_* hVp);
    AGO3_Transition(void);
    void Init(MTH3D_tdstVector_* pPosition);
};

struct AGO3_ShootSmoke : AGO3_Part {
    float m_fLaps1;
    float m_fLaps2;
    unsigned int m_ulNumSprites;
    float m_fTime;
    MTH3D_tdstVector_ m_stInitialPosition;
    MTH3D_tdstVector_ m_stAdditionnalVector;
    MTH3D_tdstMatrix_ m_stAxes;
    float m_fTransparency;
    float m_fScale;
    float m_a_fXYNoise[14][3];
    float m_a_fScale[14];
    float m_a_fTransparency[14];
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter);
};

struct AGO3_SB_SpriteData {
    MTH3D_tdstVector_ stPosition;
    MTH3D_tdstVector_ stDirection;
    float fSize;
    float fDelay;
    float fTimeBeforeDeath;
};

struct AGO3_SwirlingBubbles : AGO3_Part {
    MTH3D_tdstVector_ m_stDirection;
    MTH3D_tdstVector_ m_stLastPos;
    float m_fAngle;
    unsigned int m_ulNbBubbles;
    unsigned int m_ulFirstFree;
    unsigned int m_ulFirstSet;
    int m_bAlive;
    int m_bGenerationInProgress;
    AGO3_SB_SpriteData m_stSprite[512];
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    static int m_hHandle;
    void DesInit(void);
    AGO3_SwirlingBubbles(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter);
};

struct AGO3_DigitalScoreDisplay : AGO3_Part {
    int m_bFirstTime;
    unsigned int m_dwScore;
    float m_fScore;
    int m_a_dwDigitToAdd[5];
    unsigned int m_dwCarryScoreUp;
    unsigned int m_dwCarryScoreDown;
    unsigned int m_dwVibrationType;
    float m_fInvCurrentVibrationFrequency;
    float m_fCurrentHalfFrequency;
    float m_fImpulse;
    unsigned int m_hHandleID;
    static int m_a_hHandle[2];
    static int m_bVisible[2];
    static float m_fSpinningTime[2];
    static float m_fSpinningBaseTime[2];
    static float m_a_fScoreToAdd[2];
    static float m_a_fScoreToAddPerSec[2];
    static float m_fComboTime;
    static unsigned int m_dwComboStatus;
    static float m_a_fComboPositionOnScreen[3][2];
    static float m_a_fScoreOnScreen[4];
    static const float m_a_fScoreContainer[12];
    static float m_fPixelToScreen;
    static float m_fContainerWidthPercentage;
    static const float m_a_fDigitXY[2][5][2];
    static float m_a_fDigitScreenXY[2][5][2];
    static const float m_a_fDigitSizeOnContainer[4];
    static float m_a_fDigitSizeOnScreen[4];
    static float m_a_fGlowingPos[4];
    static float m_a_fGlowing[4];
    static const float m_a_fDigitSize[2];
    static const float m_a_fDigitUV[10][2];
    static float m_a_fDigitValue[2][5];
    static int m_a_dwDigit[2][5];
    static const unsigned int m_a_dwNumDigits[2];
    static float m_a_fVibrationDisplacement[2];
    static float m_fHeightDifference;
    static unsigned int m_dwComboID;
    static int m_bPaused;
    static float m_fComboSpeed;
    static float m_fInvComboSpeed;
    static float m_fComboBlinkTime;
    static float m_fVibrationTime;
    static float m_fGlowingTime;
    static float m_a_fDigitNumTurns[2][5];
    static float m_a_fVibrationDelay[2];
    static const float m_a_fVibrationFrequency[4];
    static float m_a_fVibrationRange[4];
    void DisplayScore(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fScoreToAdd);
    void DesInit(void);
    void SetSizes(float fContainerWidthPercentage);
    void FUN_004ae000(void);
    void FUN_004ae040(void);
    void FUN_004aebc0(GLD_tdstViewportAttributes_* hVp);
    AGO3_DigitalScoreDisplay(void);
    void Display(GLD_tdstViewportAttributes_* hVp);
};

struct AGO3_SpriteDurationFade : AGO3_Part {
    float m_fMainSize;
    float m_fDisplayDuration;
    float m_fFadeInDuration;
    float m_fFadeOutDuration;
    float m_fCurrentTime;
    float m_fTransparency;
    float m_fCurrentFadeInTime;
    float m_fCurrentFadeOutTime;
    float m_fInvFadeInDurationAlpha;
    float m_fInvFadeOutDurationAlpha;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fFadeInDuration);
};

struct AGO3_SpriteZoom : AGO3_Part {
    float m_fMainSize;
    float m_fDisplayDuration;
    float m_fZoomPercentage;
    float m_fCurrentTime;
    float m_fCurrentZoom;
    float m_fCurrentSize;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter);
};

struct AGO3_SMUV_Scroll_ {
    float fOriginalValue;
    float fFirstOffset;
    float fFinalOffset;
    float fAcceleration;
    unsigned int ulAcceleratorType;
};

struct AGO3_WaveEnvelopedFist2 : AGO3_Part {
    float m_fMainSize;
    MTH3D_tdstVector_ m_a_stPosition[2];
    unsigned int m_a_ulNbAGOs[2];
    unsigned int m_a_ulFirstFree[2];
    unsigned int m_a_ulFirstSet[2];
    unsigned int m_a_ulColor[2];
    AGO3_WEF_SpriteData m_stSprite[2][64];
    static int m_hHandle;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fColor);
    void DesInit(void);
    AGO3_WaveEnvelopedFist2(void);
};

struct AGO3_GrowingUVAnimatedFireBall : AGO3_Part {
    float m_fSize;
    float m_fCurrentU;
    float m_fCurrentV;
    float m_fAnimationTime;
    float m_fAngleSpeed;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, GLI_tdstMaterial_* pMat1, float fParameter);
};

struct AGO3_OrientedTarget : AGO3_Part {
    MTH3D_tdstVector_ m_stDirection;
    float m_fTiltedAngle;
    float m_fSize;
    float m_a_fSpriteVertex[4][3];
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void DesInit(void);
    AGO3_OrientedTarget(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fSize);
};

struct AGO3_BeamWithUVs : AGO3_Part {
    float m_fSize;
    float m_fRepetition;
    C_Vector m_Direction;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fSize, float fRepetition);
};

struct AGO3_CR2_SpriteData {
    float fSize;
    float fTransparency;
    float fPosition;
    MTH3D_tdstVector_ stPosition;
    unsigned int ulType;
};

struct AGO3_CustomRipple : AGO3_Part {
    float m_fMainSize;
    float m_fTime;
    float m_fTime2;
    float m_fGlobalTime;
    AGO3_CR2_SpriteData m_a_stSprite[64];
    unsigned int m_ulFirstSprite;
    MTH3D_tdstVector_ m_stDirection;
    MTH3D_tdstVector_ m_stInitialPosition;
    MTH3D_tdstVector_ m_stAdditionnalVector;
    int m_bRegeneration;
    unsigned int m_dwNumRipples;
    float m_fRippleLength;
    int m_bFirstTime;
    float m_fSpaceBetweenTwoSprites;
    float m_fMaxSizePercentage;
    float m_fIntermediatePercentage;
    float m_fTimeToReachNextLevel;
    float m_fRippleFadeOutDistance;
    float m_fRippleFadeInDistance;
    float m_fInvRippleFadeInDistance;
    float m_fTotalDuration;
    float m_fStartEndRippleTime;
    unsigned int m_dwAutoStartStop;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* p_stStartingPosition, MTH3D_tdstVector_* p_stDirection, GLI_tdstMaterial_* pMat1, float fStartStop);
    AGO3_CustomRipple(void);
};

struct AGO3_SpriteDurationFade2 : AGO3_Part {
    float m_fMainSize;
    float m_fDisplayDuration;
    float m_fFadeDuration;
    float m_fCurrentTime;
    float m_fTransparency;
    float m_fCurrentFadeTime;
    C_Vector m_BottomPos;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fHeight);
};

struct AGO3_GrowingUVAnimatedFireBallMoving : AGO3_Part {
    float m_fSize;
    float m_fCurrentU;
    float m_fCurrentV;
    float m_fAnimationTime;
    float m_fAngleSpeed;
    C_Vector m_Direction;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter);
};

struct AGO3_FistSmoke : AGO3_Part {
    float m_fMainSize;
    unsigned int m_ulFist;
    unsigned int m_a_ulNbAGOs[2];
    unsigned int m_a_ulFirstFree[2];
    unsigned int m_a_ulFirstSet[2];
    AGO3_FS_SpriteData m_stSprite[2][50];
    static int m_hHandle;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fForwardSpeed);
    void DesInit(void);
    AGO3_FistSmoke(void);
};

struct AGO3_SR_Scroll_ {
    float fFirstOffset;
    float fFinalOffset;
    float fAcceleration;
    unsigned int ulAcceleratorType;
};

struct AGO3_SphericalRadiance : AGO3_Part {
    MTH3D_tdstVector_ m_P1;
    MTH3D_tdstVector_ m_P2;
    MTH3D_tdstVector_ m_Dir1;
    MTH3D_tdstVector_ m_Dir2;
    AGO3_SR_SpriteData m_a_stSprite[25];
    AGO3_SR_Scroll_ m_a_stScroll[2];
    float m_fCurrentTime;
    float m_fDuration;
    float m_fInverseOfDuration;
    float m_fFinalValue[2];
    unsigned int m_ulNumRays;
    float m_fInnerRadius;
    float m_fOuterRadius;
    int m_bHalfSphere;
    unsigned int m_hHandleID;
    static int m_a_hHandle[10];
    AGO3_SphericalRadiance(void);
    void DesInit(void);
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter);
};

struct AGO3_TurningFistSmoke : AGO3_Part {
    float m_fMainSize;
    unsigned int m_ulFist;
    unsigned int m_a_ulNbAGOs[2];
    unsigned int m_a_ulFirstFree[2];
    unsigned int m_a_ulFirstSet[2];
    AGO3_TFS_SpriteData m_stSprite[2][50];
    static AGO3_TurningFistSmoke* m_pAGO3_TFS_Object;
    static int m_bInProgress[2];
    static C_Vector m_a_stInitialSpriteDirection[2];
    static C_Vector m_a_stInitialSpritePosition[2];
    AGO3_TurningFistSmoke(void);
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fForwardSpeed);
};

struct AGO3_ScrollMatUV : AGO3_Part {
    float m_fCurrentTime;
    float m_fDuration;
    float m_fInverseOfDuration;
    AGO3_SMUV_Scroll_ m_a_stScroll[2];
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void DesInit(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fDuration);
};

struct AGO3_Target : AGO3_Part {
    float m_fSize;
    float m_fOrientation;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter);
};

struct AGO3_Snowboard_SnowEffect : AGO3_Part {
    float m_fWidth;
    float m_fLength;
    float m_fMaxVerticalAngle;
    GLI_tdstMaterial_* m_pSnowParticleMat;
    MTH3D_tdstVector_ m_stDirection;
    MTH3D_tdstVector_ m_stDistanceVect;
    unsigned int m_dwEffectID;
    float m_fDistanceBelowSurf;
    float m_fVerticalAngle;
    AGO3_SBS_tdstSnowPart_ m_a_stSnowParticle[64];
    unsigned int m_dwNumSnowParts;
    unsigned int m_dwFirstFreePart;
    unsigned int m_dwFirstUsedPart;
    int m_bOnAir;
    float m_fParameter;
    float m_fSide;
    MTH3D_tdstVector_ m_stLastPosition;
    int m_bFirstInit;
    float m_fDistance;
    float m_fVPosition;
    float m_fUPosition;
    void Display(GLD_tdstViewportAttributes_* hVp);
    void Process(void);
    void GeneratePartsOnLanding(void);
    void GeneratePartsOnAir(void);
    void GeneratePartsOnGround(void);
    void Init(MTH3D_tdstVector_* p_stPosition, MTH3D_tdstVector_* p_stDirection, GLI_tdstMaterial_* pMat1, float fParameter);
    static int m_hHandle;
    void DesInit(void);
    AGO3_Snowboard_SnowEffect(void);
};

struct AGO3_GrowingFireBall : AGO3_GrowingUVAnimatedFireBall {
    void Display(GLD_tdstViewportAttributes_* hVp);
};

#endif
