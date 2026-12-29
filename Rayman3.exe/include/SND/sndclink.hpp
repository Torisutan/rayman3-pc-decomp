#ifndef SND_SNDCLINK_HPP
#define SND_SNDCLINK_HPP

#include <math.h>
#include "SND/sndtype.h"

#include "SND/slist.hpp"
#include "SND/sstring.hpp"
#include "SND/sndvar.hpp"
#include "SND/sndrestype.hpp"
#include "SND/sndcboolrefparam.hpp"
#include "SND/sndcrolloffparam.hpp"
#include "SND/sndcactormodifiers.hpp"
#include "SND/sndcactorprogramcontext.hpp"
#include "SND/sndcwavresdata.hpp"

using namespace usnd;

extern "C" long __stdcall SND_fn_s32GetSoundHandleState(long s32_ObjectId, long s32_TypeId, long s32_HandleId);

struct stMiniStackDesc
{
    int  iType;
    int *piValue;
};

class CLinkTypeActor;

namespace usnd
{
struct V3Ds
{
    V3Ds(void) : fX(0.0f), fY(0.0f), fZ(0.0f) {}
    V3Ds(float f_X, float f_Y, float f_Z) : fX(f_X), fY(f_Y), fZ(f_Z) {}
    V3Ds(const V3Ds &ro_V) : fX(ro_V.fX), fY(ro_V.fY), fZ(ro_V.fZ) {}

    float f_fNorm(void) const { return sqrt(fX * fX + fY * fY + fZ * fZ); }
    float f_fDot(const V3Ds &ro_V) const { return fX * ro_V.fX + fY * ro_V.fY + fZ * ro_V.fZ; }
    V3Ds &operator=(const V3Ds &ro_V) { fX = ro_V.fX; fY = ro_V.fY; fZ = ro_V.fZ; return *this; }
    V3Ds &operator-=(const V3Ds &ro_V) { fX -= ro_V.fX; fY -= ro_V.fY; fZ -= ro_V.fZ; return *this; }
    V3Ds operator-(const V3Ds &ro_V) const { V3Ds o_V = *this; o_V -= ro_V; return o_V; }
    float f_fDistance(const V3Ds &ro_V) const { V3Ds o_Dir = *this; o_Dir -= ro_V; float f = o_Dir.f_fNorm(); return f; }
    V3Ds f_oCross(const V3Ds &ro_V) const { return V3Ds(fY * ro_V.fZ - fZ * ro_V.fY, fZ * ro_V.fX - fX * ro_V.fZ, fX * ro_V.fY - fY * ro_V.fX); }
    void f_vSet(float f_X, float f_Y, float f_Z)
    {
        fX = f_X;
        fY = f_Y;
        fZ = f_Z;
    }
    float fX;
    float fY;
    float fZ;
};

struct C3DDirection
{
    C3DDirection(void) : m_oFront(0.0f, 0.0f, 1.0f), m_oTop(0.0f, 1.0f, 0.0f) {}
    C3DDirection(const V3Ds &ro_Front, const V3Ds &ro_Top) : m_oFront(ro_Front), m_oTop(ro_Top) {}
    void operator=(const C3DDirection &ro_Dir);
    V3Ds m_oFront;
    V3Ds m_oTop;
};

struct C3DParam
{
    C3DParam(void) : m_oPos(0.0f, 0.0f, 0.0f), m_oSpeed(0.0f, 0.0f, 0.0f) {}
    void f_vSetDir(const V3Ds &ro_Front, const V3Ds &ro_Top) { m_oDir = C3DDirection(ro_Front, ro_Top); }
    float f_fGetObjectPan(const V3Ds &ro_Pos) const;
    float f_fGetObjectSpace(const V3Ds &ro_Pos) const;
    static float ms_fPanWidth;
    V3Ds         m_oPos;
    V3Ds         m_oSpeed;
    C3DDirection m_oDir;
};
}

class CActorResObj : public CResObj
{
public:
    CActorResObj(CActorResData &ro_ResData);
    virtual ~CActorResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vSetPos(float f_X, float f_Y, float f_Z);
    virtual void fv_vCallHandler(const char *sz_Name, void *pv_Data);
    virtual void f_vInternalCallHandler(const char *sz_Name, void *pv_Data);
    void f_vExecCmdOnObjs(unsigned int uiCmd, void *pv_Param);
    C3DParam &f_roGet3DParams(void);
    void f_vSetVolume(float fVolume);
    float f_fGetVolume(void);
    void f_vRefresh(void);
    C2DParams &f_roGet2DParams(void);
    void f_vRefreshObjState(CResObjState &ro_State, bool bForce);
    unsigned char f_bExecCmd(int s32_CmdId, void *pv_Param) { fv_vExecCmd(s32_CmdId, pv_Param); return 1; }
    void f_vKill(void);
    C3DParam             m_o3DParams;
    CPitchActorModifier  m_oPitchModifier;
    CRolloffParam        m_oRolloff;
    C2DParams            m_o2DParams;
    bool                 m_b3DParamsChanged;
    bool                 m_b3DRes;
    sstring              m_sName;
    bool                 m_b2DParamsComputed;
    CVolumeActorModifier m_oVolModifier;
    CActorProgramContext m_oProgramContext;
};

struct CExtraEventActor
{

    struct CResObjParams : public usnd::CInterface
    {
        SND_M_UsndNewDelete
        CResObjParams(void);
        virtual void fv_vRelease(void);
        virtual void fv_vAddRef(void);
        void f_vIsolate(void);
        void f_vInsertAfter(CResObjParams *poParams);
        void f_vSet(int s32_Handle, CResData *po_ResData, void (__stdcall *pfn_Proc)(int));
        CResObjParams *m_poNext;
        CResObjParams *m_poPrevious;
        unsigned int   m_uiNbRefs;
        int            m_s32Handle;
        CResData      *m_poResData;
        void (__stdcall *m_pfn_Proc)(int);
    };
    struct CResObjParamsPool
    {
        static CResObjParams ms_oPool;
        static CResObjParams *fs_poGetParams(void);
        static void f_vSalvage(CResObjParams *poParams);
    };
    SND_M_UsndNewDelete
    CExtraEventActor(void);
    CExtraEventActor(int s32_ACPObjectId);
    ~CExtraEventActor();
    unsigned char mfn_bIsValid(void)
    {
        if (ms32ACPObjectId == -1)
            return 1;
        return mstRollOff.rDistBackGround != 0 && mstRollOff.rDistSatur != 0;
    }
    unsigned char mfn_bExecute(int s32_CmdId, const CUUID &roId);
    unsigned char mfn_bPlay(const CEventResData &ro_EventResData, int s32_EventId, void (__stdcall *pfn_Proc)(int));
    unsigned char fn_bIsSoundPlaying(int s32_Handle);
    unsigned char fn_bIsSoundPlaying(CResData *po_ResData);
    unsigned char fn_bIsResourcesAllowed(const CResData &ro_ResData);
    unsigned char mfn_bApplyPositionAndVelocity(void);
    unsigned char mfn_bApplyAllParams(bool bforce);
    unsigned char mfn_bApplyRollOff(void);
    unsigned char mfn_bApplySectorActivation(void);
    unsigned int FUN_0040d270(int s32_Handle, CResObj **ppo_Objs, unsigned int ui_Max);
    void f_vDesInit(void);
    void f_vInit(const CLinkTypeActor &ro_ActorType, int s32_ACPObjectId, int s32_ACPChannelId, const CEventResData *poResData);
    void f_vInitActorObj(int s32_ACPObjectId);
    void f_vInsertAfter(CExtraEventActor *pParam);
    void f_vIsolate(void);
    static int ss32RefreshChannelCount[8];
    static int ss32CurrentRefreshChannel;
    CExtraEventActor *m_poNext;
    CExtraEventActor *m_poPrevious;
    CVar             *m_poIntSwitchVar;
    CActorResObj     *mpoActorObj;
    TTypedVar<float> *mpoVolumeModifier;
    TTypedVar<float> *mpoPitchModifier;
    CLinkTypeActor   *mpoActorType;
    int               ms32ACPObjectId;
    int               ms32ACPChannelId;
    tdeEventType      meExtraCoeff;
    float             mfCoeffA;
    float             mfCoeffB;
    float             mfCoeffC;
    float             mfCoeffD;
    int               ms32RefreshChannel;
    RollOffParam      mstRollOff;
    unsigned char     mbWaitForKill;
    unsigned char     mbAllSoundPaused;
    CResObjParams     m_oResObjParams;
};

struct CExtraEventActorPool
{
    static CExtraEventActor ms_oPosPool;
    static CExtraEventActor ms_oNoPosPool;
    static void f_vSalvageActor(CExtraEventActor *poActor);
    static CExtraEventActor *fs_poGetAnActor(int s32_ObjectId);
};

struct CLinkActor
{
    SND_M_UsndNewDelete
    CLinkActor(void);
    virtual ~CLinkActor();
    unsigned char mfn_bSynchroniseActorInstance(void);
    unsigned char mfn_bExecuteActorInstance(int s32_CmdId, int s32_ChannelId);
    CExtraEventActor *mfn_poAddExtraEventActorInstance(int s32_ChannelId, const CEventResData *poResData);
    CExtraEventActor *mfn_poGetExtraEventActorInstance(int s32_ChannelId, const CEventResData *po_ResData);
    void f_vInsertAfter(CLinkActor *pParam);
    void f_vIsolate(void);
    void f_vDesInit(void);
    void f_vInit(CLinkTypeActor &ro_Type, int s32_ObjectId);
    CLinkTypeActor  *mpoType;
    int              ms32ACPObjectId;
    CExtraEventActor m_oExtraActors;
    CLinkActor      *m_poNext;
    CLinkActor      *m_poPrevious;
};

struct CLinkActorPool
{
    static CLinkActor ms_oPool;
    static void f_vSalvageActor(CLinkActor *poActor);
    static CLinkActor *fs_poGetAnActor(void);
};

class CLinkTypeActor
{
public:
    SND_M_UsndNewDelete
    CLinkTypeActor(TTypedVar<float> &ro_VolumeModifier, int s32_TypeId, int s32_LineId, const tdstAllRetObjectSound *pst_IActor);
    virtual ~CLinkTypeActor();
    unsigned char mfn_bSoundPlaying(void);
    unsigned char mfn_bExecuteActorInTypeActorInstance(int s32_CmdId, int s32_ObjectId);
    void mfn_vSynchronizeActorInTypeActorInstance(void);
    CLinkActor *mfn_poAddActorInTypeActorInstance(int s32_ObjectId, int s32_Unused);
    CLinkActor *mfn_poGetActorFromIdInTypeActorInstance(int s32_ActorId);
    CLinkActor             m_oActors;
    TTypedVar<float>      &mroVolumeModifier;
    int                    ms32TypeId;
    int                    ms32LineId;
    tdstAllRetObjectSound  mstIActor;
};

struct _stVector
{
    float f32x;
    float f32y;
    float f32z;
};

class CLinkTypeActorCont : public usnd::smap<int, CLinkTypeActor *, usnd::less<int> >
{
public:
    CLinkTypeActorCont();
    ~CLinkTypeActorCont();
    static CLinkTypeActorCont &mfn_roGetInstance(void);
    CLinkTypeActor *mfn_poGetActorTypeFromId(int s32_TypeId);
    int mfn_s32AddActorType(int s32_VolId, const tdstAllRetObjectSound *pst_IActor);
    unsigned char mfn_bInitActorResData(void);
    unsigned char mfn_bExecuteActorType(int s32_Cmd, int s32_TypeId);
    void mfn_vSetDefaultRolloff(const RollOffParam *pst_RollOff);
    void mfn_vSynchroActorInstance(void);
    unsigned char FUN_0040a8e0(int s32_Cmd, usnd::slist<int> &ro_Types);
    static RollOffParam moACPRolloff;
    static CRolloffParam moRolloff;
    CActorResData *m_poStandardActorResData;
    CActorResData *m_poMusicActorResData;
    CResData      *m_poMusicProgramResData;
};

class CSoundSemaphoreInfo
{
public:
    SND_M_UsndNewDelete
    CSoundSemaphoreInfo(int s32_ObjectId, int s32_TypeId, int s32_HandleId)
        : ms32ObjectId(s32_ObjectId), ms32TypeId(s32_TypeId), ms32HandleId(s32_HandleId) {}
    int ms32ObjectId;
    int ms32TypeId;
    int ms32HandleId;
};

class CSoundSemaphore : public usnd::smap<int, CSoundSemaphoreInfo *, usnd::less<int> >
{
public:
    SND_M_UsndNewDelete
    CSoundSemaphore(unsigned int u32_ChannelId, unsigned int u32_ChannelSize);
    ~CSoundSemaphore();
    unsigned char mfn_bAddSoundRequest(int s32_ObjectId, int s32_TypeId, int s32_HandleId);
    void f_vSynchro(void);
    unsigned char FUN_00414980(int s32_HandleId);
    unsigned int mu32ChannelId;
    unsigned int mu32ChannelSize;
};

class CSoundSemaphoreCont : public usnd::smap<int, CSoundSemaphore *, usnd::less<int> >
{
public:
    CSoundSemaphoreCont();
    ~CSoundSemaphoreCont();
    CSoundSemaphore *mfn_poAddSoundSemaphore(int s32_ChannelId, int s32_ChannelSize);
    CSoundSemaphore *mfn_poFindSoundSemaphore(int s32_ChannelId);
    unsigned char mfn_bRemoveSoundSemaphore(int s32_ChannelId);
    unsigned char mfn_bSynchroSoundSemaphore(void);
    void mfn_vDelete(void);
    static CSoundSemaphoreCont &mfn_roGetInstance(void);
};

class CLinkCallbackResObj
{
public:
    SND_M_UsndNewDelete
    CLinkCallbackResObj(CActorResObj &ro_ActorObj, CResObj &ro_ResObj, int s32_Param, void (__stdcall *pfn_Proc)(int));
    ~CLinkCallbackResObj();
    unsigned char mfn_bSynchroCallbackResObj(void);
    CActorResObj &mroActorObj;
    CResObj      &mroResObj;
    void        (__stdcall *mpfnProc)(int);
    int           ms32Param;
};

class CLinkCallbackResObjCont : public usnd::slist<CLinkCallbackResObj *>
{
public:
    CLinkCallbackResObjCont(void) {}
    static CLinkCallbackResObjCont &mfn_roGetInstance(void)
    {
        static CLinkCallbackResObjCont o_LinkCallbackResObjCont;
        return o_LinkCallbackResObjCont;
    }
    CLinkCallbackResObj *FUN_0046D910(CActorResObj &ro_ActorObj, CResObj &ro_ResObj, int s32_Param, void (__stdcall *pfn_Proc)(int));
    unsigned char mfn_bSynchroCallbackInstance(void);
};

namespace usnd
{
class CMicrophone;

class CMicrophoneNotifTarget
{
public:
    virtual void fv_vPosChanged(CMicrophone &ro_Microphone) = 0;
    virtual void fv_vSpeedChanged(CMicrophone &ro_Microphone) = 0;
    virtual void fv_vOrientationChanged(CMicrophone &ro_Microphone) = 0;
};

class CMicrophone : public C3DParam
{
public:
    SND_M_UsndNewDelete
    CMicrophone(void);
    virtual ~CMicrophone();
    virtual void fv_vSetPos(float f_X, float f_Y, float f_Z);
    virtual void fv_vSetSpeed(float f_X, float f_Y, float f_Z);
    virtual void fv_vSetOrientation(float f_FrontX, float f_FrontY, float f_FrontZ, float f_TopX, float f_TopY, float f_TopZ);
    sset<CMicrophoneNotifTarget *> m_oNotifTargets;
};

class CMicroFactoryNotifTarget
{
public:
    virtual void fv_vMicrophoneCreated(CMicrophone &ro_Microphone) = 0;
    virtual void fv_vMicrophoneDeleted(CMicrophone &ro_Microphone) = 0;
};

class CMicroFactory
{
public:
    ~CMicroFactory();
    CMicrophone *f_poCreateMicrophone(void);
    bool f_bDeleteMicrophone(CMicrophone *po_Microphone);
    sset<CMicroFactoryNotifTarget *> m_oNotifTargets;
    sset<CMicrophone *>              m_oMicrophones;
};

class CMicroManager
{
public:
    CMicroManager(void);
    ~CMicroManager();
    static CMicroManager &fs_roGetInst(void);
    static void fs_vSetPanOn(bool bOn) { ms_bPanOn = bOn; }
    virtual void fv_vConvertParams3Dto2D(C2DParams &ro_2D, const C3DParam &ro_3D, CRolloffParam &ro_Rolloff);
    virtual unsigned int fv_uiGetNbMicrophones(void);
    void f_vConvertParams3Dto2DFor1Micro(C2DParams &ro_2D, const C3DParam &ro_3D, CRolloffParam &ro_Rolloff, CMicrophone &ro_Micro);
    float FUN_004156f0(const C3DParam *po_Micro, const C3DParam &ro_Object);
    CMicroFactory m_oMicrophones;
    static bool   ms_bPanOn;
    static bool   ms_bDopplerOn;
    static bool   ms_bVolOn;
    static float  ms_fSoundSpeed;
};
}

class CLinkMicro
{
public:
    SND_M_UsndNewDelete
    CLinkMicro(const tdstAllRetMicroSound *pst_IMicro, int s32_MicroId, CMicrophone *po_Micro)
        : mrstIMicro(pst_IMicro), ms32MicroId(s32_MicroId), mroMicro(po_Micro)
    {
        mfn_bApplyPositionAndVelocity();
    }
    unsigned char mfn_bApplyPositionAndVelocity(void);
    const tdstAllRetMicroSound *mrstIMicro;
    int                         ms32MicroId;
    CMicrophone                *mroMicro;
};

class CLinkMicroCont : public usnd::smap<int, CLinkMicro *, usnd::less<int> >
{
public:
    CLinkMicroCont();
    ~CLinkMicroCont();
    static CLinkMicroCont &mfn_roGetInstance(void);
    CLinkMicro *mfn_poGetLinkMicro(int s32_MicroId);
    int mfn_s32AddMicroInstance(void);
    unsigned char mfn_bRemoveMicroInstance(int s32_MicroId);
    unsigned char mfn_bSynchroMicroInstance(void);
    unsigned char mfn_bSetMicroInterface(const tdstAllRetMicroSound *pst_IMicro);
    static tdstAllRetMicroSound mstIMicro;
};

unsigned char fn_bGetVolumeLineModifierString(int s32_LineId, char *sz_Buffer, int s32_Size);
unsigned char fn_bSetVolumeModifier(const char *sz_Name, int s32_Value);
unsigned char fn_bCreateVolumeModifier(const char *sz_Name, float f32x_Volume);
int fn_s32GetVolumeModifier(const char *sz_Name);
unsigned char FUN_00411f50(const char *sz_Name);
unsigned char FUN_0046D310(int s32_Value, usnd::sstring &ro_Name);
float int2dB(int s32_volume);

#endif
