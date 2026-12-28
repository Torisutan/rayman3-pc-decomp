#ifndef _D3D8_H_
#define _D3D8_H_

#include <windows.h>
#include <objbase.h>
#include <limits.h>

typedef enum _D3DFORMAT
{
    D3DFMT_UNKNOWN  = 0,
    D3DFMT_R8G8B8   = 20,
    D3DFMT_A8R8G8B8 = 21,
    D3DFMT_X8R8G8B8 = 22,
    D3DFMT_R5G6B5   = 23,
    D3DFMT_X1R5G5B5 = 24,
    D3DFMT_A1R5G5B5 = 25,
    D3DFMT_A4R4G4B4 = 26,
    D3DFMT_P8       = 41,
    D3DFMT_D32      = 71,
    D3DFMT_D24S8    = 75,
    D3DFMT_D16      = 80,
    D3DFMT_INDEX16  = 101,
    D3DFMT_DXT1     = 0x31545844,
    D3DFMT_DXT3     = 0x33545844,
    D3DFMT_FORCE_DWORD = 0x7fffffff
} D3DFORMAT;

#define D3DCOLOR_ARGB(a,r,g,b) \
    ((D3DCOLOR)((((a)&0xff)<<24)|(((r)&0xff)<<16)|(((g)&0xff)<<8)|((b)&0xff)))
#define D3DDEVTYPE_HAL          1
#define D3D_SDK_VERSION         220
#define D3DADAPTER_DEFAULT      0
#define D3DRTYPE_SURFACE        1
#define D3DPTEXTURECAPS_PERSPECTIVE 0x00000001L
#define D3DRTYPE_TEXTURE        3
#define D3DPOOL_DEFAULT         0
#define D3DPOOL_MANAGED         1
#define D3DPOOL_SYSTEMMEM       2
#define D3DSWAPEFFECT_FLIP      2
#define D3DSWAPEFFECT_COPY_VSYNC 4
#define D3DPRESENTFLAG_LOCKABLE_BACKBUFFER 0x00000001
#define D3DPRESENT_INTERVAL_DEFAULT 0x00000000L
#define D3DPRESENT_INTERVAL_ONE 0x00000001L
#define D3DCREATE_MULTITHREADED 0x00000004L
#define D3DCREATE_SOFTWARE_VERTEXPROCESSING 0x00000020L
#define D3DCREATE_HARDWARE_VERTEXPROCESSING 0x00000040L
#define D3DUSAGE_RENDERTARGET   0x00000001L
#define D3DUSAGE_DEPTHSTENCIL   0x00000002L
#define D3DUSAGE_WRITEONLY      0x00000008L
#define D3DUSAGE_SOFTWAREPROCESSING 0x00000010L
#define D3DUSAGE_DYNAMIC        0x00000200L
#define D3DLOCK_READONLY        0x00000010L
#define D3DLOCK_NOOVERWRITE     0x00001000L
#define D3DLOCK_DISCARD         0x00002000L
#define D3DFVF_POSITION_MASK    0x00E
#define D3DFVF_XYZ              0x002
#define D3DFVF_XYZRHW           0x004
#define D3DFVF_XYZB1            0x006
#define D3DFVF_XYZB2            0x008
#define D3DFVF_XYZB3            0x00a
#define D3DFVF_XYZB4            0x00c
#define D3DFVF_XYZB5            0x00e
#define D3DFVF_NORMAL           0x010
#define D3DFVF_PSIZE            0x020
#define D3DFVF_DIFFUSE          0x040
#define D3DFVF_SPECULAR         0x080
#define D3DFVF_TEXCOUNT_MASK    0xf00
#define D3DFVF_TEX0             0x000
#define D3DFVF_TEX1             0x100
#define D3DFVF_TEX2             0x200
#define D3DFVF_TEX3             0x300
#define D3DFVF_TEX4             0x400
#define D3DFVF_TEX5             0x500

#define D3DVSD_TOKEN_STREAM         1
#define D3DVSD_TOKEN_STREAMDATA     2
#define D3DVSD_TOKENTYPESHIFT       29
#define D3DVSD_TOKENTYPEMASK        (7 << D3DVSD_TOKENTYPESHIFT)
#define D3DVSD_DATATYPESHIFT        16
#define D3DVSD_MAKETOKENTYPE(tokenType) ((tokenType << D3DVSD_TOKENTYPESHIFT) & D3DVSD_TOKENTYPEMASK)
#define D3DVSD_STREAM(_StreamNumber) (D3DVSD_MAKETOKENTYPE(D3DVSD_TOKEN_STREAM) | (_StreamNumber))
#define D3DVSD_REG(_VertexRegister, _Type) \
    (D3DVSD_MAKETOKENTYPE(D3DVSD_TOKEN_STREAMDATA) | ((_Type) << D3DVSD_DATATYPESHIFT) | (_VertexRegister))
#define D3DVSD_END()                0xFFFFFFFF
#define D3DVSDT_D3DCOLOR            0x04
#define D3DVSDE_DIFFUSE             5
#define D3DLOCK_NOSYSLOCK       0x00000800L
#define D3DLOCK_NO_DIRTY_UPDATE 0x00008000L
#define D3DX_DEFAULT            ULONG_MAX
#define D3DX_FILTER_POINT       2
#define D3DX_FILTER_LINEAR      3

#define D3DTEXOPCAPS_DISABLE    0x00000001L
#define D3DTEXOPCAPS_ADDSIGNED  0x00000080L
#define D3DTEXOPCAPS_SUBTRACT   0x00000200L

typedef struct _D3DCAPS8
{
    DWORD DeviceType;
    DWORD AdapterOrdinal;
    DWORD Caps;
    DWORD Caps2;
    DWORD Caps3;
    DWORD PresentationIntervals;
    DWORD CursorCaps;
    DWORD DevCaps;
    DWORD PrimitiveMiscCaps;
    DWORD RasterCaps;
    DWORD ZCmpCaps;
    DWORD SrcBlendCaps;
    DWORD DestBlendCaps;
    DWORD AlphaCmpCaps;
    DWORD ShadeCaps;
    DWORD TextureCaps;
    DWORD TextureFilterCaps;
    DWORD CubeTextureFilterCaps;
    DWORD VolumeTextureFilterCaps;
    DWORD TextureAddressCaps;
    DWORD VolumeTextureAddressCaps;
    DWORD LineCaps;
    DWORD MaxTextureWidth;
    DWORD MaxTextureHeight;
    DWORD MaxVolumeExtent;
    DWORD MaxTextureRepeat;
    DWORD MaxTextureAspectRatio;
    DWORD MaxAnisotropy;
    float MaxVertexW;
    float GuardBandLeft;
    float GuardBandTop;
    float GuardBandRight;
    float GuardBandBottom;
    float ExtentsAdjust;
    DWORD StencilCaps;
    DWORD FVFCaps;
    DWORD TextureOpCaps;
    DWORD MaxTextureBlendStages;
    DWORD MaxSimultaneousTextures;
    DWORD VertexProcessingCaps;
    DWORD MaxActiveLights;
    DWORD MaxUserClipPlanes;
    DWORD MaxVertexBlendMatrices;
    DWORD MaxVertexBlendMatrixIndex;
    float MaxPointSize;
    DWORD MaxPrimitiveCount;
    DWORD MaxVertexIndex;
    DWORD MaxStreams;
    DWORD MaxStreamStride;
    DWORD VertexShaderVersion;
    DWORD MaxVertexShaderConst;
    DWORD PixelShaderVersion;
    float MaxPixelShaderValue;
} D3DCAPS8;

typedef struct _D3DSURFACE_DESC
{
    D3DFORMAT Format;
    DWORD     Type;
    DWORD     Usage;
    DWORD     Pool;
    UINT      Size;
    DWORD     MultiSampleType;
    UINT      Width;
    UINT      Height;
} D3DSURFACE_DESC;

typedef struct _D3DLOCKED_RECT
{
    INT   Pitch;
    void *pBits;
} D3DLOCKED_RECT;

typedef DWORD D3DCOLOR;

typedef struct _D3DRECT
{
    LONG x1;
    LONG y1;
    LONG x2;
    LONG y2;
} D3DRECT;

typedef struct _D3DMATRIX
{
    float m[4][4];
} D3DMATRIX;

typedef struct _D3DVIEWPORT8
{
    DWORD X;
    DWORD Y;
    DWORD Width;
    DWORD Height;
    float MinZ;
    float MaxZ;
} D3DVIEWPORT8;

#define D3DCLEAR_TARGET         0x00000001L
#define D3DCLEAR_ZBUFFER        0x00000002L
#define D3DCLEAR_STENCIL        0x00000004L
#define D3DRS_ZENABLE           7
#define D3DRS_SHADEMODE         9
#define D3DRS_ZWRITEENABLE      14
#define D3DRS_ALPHATESTENABLE   15
#define D3DRS_SRCBLEND          19
#define D3DRS_DESTBLEND         20
#define D3DRS_CULLMODE          22
#define D3DRS_ZFUNC             23
#define D3DRS_ALPHAREF          24
#define D3DRS_ALPHAFUNC         25
#define D3DRS_DITHERENABLE      26
#define D3DRS_ALPHABLENDENABLE  27
#define D3DRS_FOGENABLE         28
#define D3DRS_SPECULARENABLE    29
#define D3DRS_FOGCOLOR          34
#define D3DRS_FOGSTART          36
#define D3DRS_FOGEND            37
#define D3DRS_STENCILENABLE     52
#define D3DRS_STENCILFAIL       53
#define D3DRS_STENCILZFAIL      54
#define D3DRS_STENCILPASS       55
#define D3DRS_STENCILFUNC       56
#define D3DRS_STENCILREF        57
#define D3DRS_STENCILMASK       58
#define D3DRS_STENCILWRITEMASK  59
#define D3DRS_CLIPPING          136
#define D3DRS_LIGHTING          137
#define D3DRS_FOGVERTEXMODE     140
#define D3DRS_NORMALIZENORMALS  143
#define D3DRS_COLORWRITEENABLE  168
#define D3DRS_BLENDOP           171
#define D3DBLENDOP_ADD          1
#define D3DBLENDOP_REVSUBTRACT  3
#define D3DFOG_LINEAR           3
#define D3DCOLORWRITEENABLE_RED   (1L<<0)
#define D3DCOLORWRITEENABLE_GREEN (1L<<1)
#define D3DCOLORWRITEENABLE_BLUE  (1L<<2)
#define D3DCOLORWRITEENABLE_ALPHA (1L<<3)
#define D3DSHADE_FLAT           1
#define D3DSHADE_GOURAUD        2
#define D3DBLEND_ZERO           1
#define D3DBLEND_ONE            2
#define D3DBLEND_SRCCOLOR       3
#define D3DBLEND_SRCALPHA       5
#define D3DBLEND_INVSRCALPHA    6
#define D3DBLEND_DESTALPHA      7
#define D3DBLEND_DESTCOLOR      9
#define D3DCULL_NONE            1
#define D3DCULL_CW              2
#define D3DCULL_CCW             3
#define D3DCMP_EQUAL            3
#define D3DCMP_LESSEQUAL        4
#define D3DCMP_GREATEREQUAL     7
#define D3DCMP_ALWAYS           8
#define D3DSTENCILOP_KEEP       1
#define D3DSTENCILOP_REPLACE    3
#define D3DSTENCILOP_INCR       7
#define D3DSTENCILOP_DECR       8
#define D3DTS_VIEW              2
#define D3DTS_PROJECTION        3
#define D3DTS_TEXTURE0          16
#define D3DTS_TEXTURE1          17
#define D3DTS_TEXTURE2          18
#define D3DTS_TEXTURE3          19
#define D3DTS_WORLD             256
#define D3DPT_TRIANGLELIST      4
#define D3DPT_TRIANGLESTRIP     5
#define D3DPT_TRIANGLEFAN       6
#define D3DBACKBUFFER_TYPE_MONO 0
#define D3D_OK                  S_OK
#define D3DTTFF_DISABLE         0
#define D3DTTFF_COUNT2          2
#define D3DTSS_COLOROP          1
#define D3DTSS_COLORARG1        2
#define D3DTSS_COLORARG2        3
#define D3DTSS_ALPHAOP          4
#define D3DTSS_ALPHAARG1        5
#define D3DTSS_ALPHAARG2        6
#define D3DTSS_TEXCOORDINDEX    11
#define D3DTSS_ADDRESSU         13
#define D3DTSS_ADDRESSV         14
#define D3DTSS_TCI_CAMERASPACENORMAL 0x00010000
#define D3DTADDRESS_WRAP        1
#define D3DTADDRESS_CLAMP       3
#define D3DTOP_DISABLE          1
#define D3DTOP_SELECTARG1       2
#define D3DTOP_SELECTARG2       3
#define D3DTOP_MODULATE         4
#define D3DTOP_MODULATE2X       5
#define D3DTOP_ADD              7
#define D3DTOP_BLENDCURRENTALPHA 16
#define D3DTA_DIFFUSE           0
#define D3DTA_CURRENT           1
#define D3DTA_TEXTURE           2
#define D3DTSS_TEXTURETRANSFORMFLAGS 24
#define D3DTSS_MAGFILTER        16
#define D3DTSS_MINFILTER        17
#define D3DTSS_MIPFILTER        18
#define D3DTEXF_NONE            0
#define D3DTEXF_POINT           1
#define D3DTEXF_LINEAR          2

typedef struct IDirect3DVertexBuffer8 IDirect3DVertexBuffer8;
typedef struct IDirect3DIndexBuffer8  IDirect3DIndexBuffer8;
typedef struct IDirect3D8        IDirect3D8;
typedef struct IDirect3DDevice8  IDirect3DDevice8;
typedef struct IDirect3DSurface8 IDirect3DSurface8;
typedef struct IDirect3DTexture8 IDirect3DTexture8;

typedef DWORD D3DBACKBUFFER_TYPE;
typedef DWORD D3DDEVTYPE;
typedef DWORD D3DRESOURCETYPE;
typedef DWORD D3DMULTISAMPLE_TYPE;
typedef DWORD D3DPOOL;
typedef DWORD D3DPRIMITIVETYPE;
typedef DWORD D3DRENDERSTATETYPE;
typedef DWORD D3DSTATEBLOCKTYPE;
typedef DWORD D3DSWAPEFFECT;
typedef DWORD D3DTEXTURESTAGESTATETYPE;
typedef DWORD D3DTRANSFORMSTATETYPE;

typedef struct _D3DADAPTER_IDENTIFIER8 D3DADAPTER_IDENTIFIER8;
typedef struct _D3DCLIPSTATUS8 D3DCLIPSTATUS8;
typedef struct _D3DVERTEXBUFFER_DESC
{
    D3DFORMAT Format;
    D3DRESOURCETYPE Type;
    DWORD     Usage;
    D3DPOOL   Pool;
    UINT      Size;
    DWORD     FVF;
} D3DVERTEXBUFFER_DESC;

typedef struct _D3DINDEXBUFFER_DESC
{
    D3DFORMAT Format;
    D3DRESOURCETYPE Type;
    DWORD     Usage;
    D3DPOOL   Pool;
    UINT      Size;
} D3DINDEXBUFFER_DESC;

typedef struct _D3DVOLUME_DESC
{
    D3DFORMAT Format;
    D3DRESOURCETYPE Type;
    DWORD     Usage;
    D3DPOOL   Pool;
    UINT      Size;
    UINT      Width;
    UINT      Height;
    UINT      Depth;
} D3DVOLUME_DESC;

typedef struct _D3DLOCKED_BOX
{
    INT   RowPitch;
    INT   SlicePitch;
    void *pBits;
} D3DLOCKED_BOX;

typedef struct _D3DRANGE
{
    UINT Offset;
    UINT Size;
} D3DRANGE;

typedef struct _D3DDEVICE_CREATION_PARAMETERS
{
    UINT       AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    HWND       hFocusWindow;
    DWORD      BehaviorFlags;
} D3DDEVICE_CREATION_PARAMETERS;
typedef struct _D3DDISPLAYMODE
{
    UINT      Width;
    UINT      Height;
    UINT      RefreshRate;
    D3DFORMAT Format;
} D3DDISPLAYMODE;
typedef struct _D3DGAMMARAMP
{
    WORD red[256];
    WORD green[256];
    WORD blue[256];
} D3DGAMMARAMP;
typedef struct _D3DLIGHT8 D3DLIGHT8;
typedef struct _D3DCOLORVALUE
{
    float r;
    float g;
    float b;
    float a;
} D3DCOLORVALUE;
typedef struct _D3DMATERIAL8
{
    D3DCOLORVALUE Diffuse;
    D3DCOLORVALUE Ambient;
    D3DCOLORVALUE Specular;
    D3DCOLORVALUE Emissive;
    float         Power;
} D3DMATERIAL8;
typedef struct _D3DPRESENT_PARAMETERS
{
    UINT                BackBufferWidth;
    UINT                BackBufferHeight;
    D3DFORMAT           BackBufferFormat;
    UINT                BackBufferCount;
    D3DMULTISAMPLE_TYPE MultiSampleType;
    D3DSWAPEFFECT       SwapEffect;
    HWND                hDeviceWindow;
    BOOL                Windowed;
    BOOL                EnableAutoDepthStencil;
    D3DFORMAT           AutoDepthStencilFormat;
    DWORD               Flags;
    UINT                FullScreen_RefreshRateInHz;
    UINT                FullScreen_PresentationInterval;
} D3DPRESENT_PARAMETERS;
typedef struct _D3DRASTER_STATUS D3DRASTER_STATUS;
typedef struct _D3DRECTPATCH_INFO D3DRECTPATCH_INFO;
typedef struct _D3DTRIPATCH_INFO D3DTRIPATCH_INFO;
typedef struct IDirect3DCubeTexture8 IDirect3DCubeTexture8;
typedef struct IDirect3DSwapChain8 IDirect3DSwapChain8;
typedef struct IDirect3DVolumeTexture8 IDirect3DVolumeTexture8;

#define D3D_METHOD(ret, name) ret (STDMETHODCALLTYPE *name)

struct IDirect3D8Vtbl
{
    D3D_METHOD(HRESULT, QueryInterface)(IDirect3D8 *, const void *, void **);
    D3D_METHOD(ULONG, AddRef)(IDirect3D8 *);
    D3D_METHOD(ULONG, Release)(IDirect3D8 *);
    D3D_METHOD(HRESULT, RegisterSoftwareDevice)(IDirect3D8 *, void *);
    D3D_METHOD(UINT, GetAdapterCount)(IDirect3D8 *);
    D3D_METHOD(HRESULT, GetAdapterIdentifier)(IDirect3D8 *, UINT, DWORD, D3DADAPTER_IDENTIFIER8 *);
    D3D_METHOD(UINT, GetAdapterModeCount)(IDirect3D8 *, UINT);
    D3D_METHOD(HRESULT, EnumAdapterModes)(IDirect3D8 *, UINT, UINT, D3DDISPLAYMODE *);
    D3D_METHOD(HRESULT, GetAdapterDisplayMode)(IDirect3D8 *, UINT, D3DDISPLAYMODE *);
    D3D_METHOD(HRESULT, CheckDeviceType)(IDirect3D8 *, UINT, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, BOOL);
    D3D_METHOD(HRESULT, CheckDeviceFormat)(IDirect3D8 *, UINT, D3DDEVTYPE, D3DFORMAT, DWORD, D3DRESOURCETYPE, D3DFORMAT);
    D3D_METHOD(HRESULT, CheckDeviceMultiSampleType)(IDirect3D8 *, UINT, D3DDEVTYPE, D3DFORMAT, BOOL, D3DMULTISAMPLE_TYPE);
    D3D_METHOD(HRESULT, CheckDepthStencilMatch)(IDirect3D8 *, UINT, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, D3DFORMAT);
    D3D_METHOD(HRESULT, GetDeviceCaps)(IDirect3D8 *, UINT, D3DDEVTYPE, D3DCAPS8 *);
    D3D_METHOD(HANDLE, GetAdapterMonitor)(IDirect3D8 *, UINT);
    D3D_METHOD(HRESULT, CreateDevice)(IDirect3D8 *, UINT, D3DDEVTYPE, HWND, DWORD, D3DPRESENT_PARAMETERS *, IDirect3DDevice8 **);
};
struct IDirect3D8 { struct IDirect3D8Vtbl *lpVtbl; };

struct IDirect3DDevice8Vtbl
{
    D3D_METHOD(HRESULT, QueryInterface)(IDirect3DDevice8 *, const void *, void **);
    D3D_METHOD(ULONG, AddRef)(IDirect3DDevice8 *);
    D3D_METHOD(ULONG, Release)(IDirect3DDevice8 *);
    D3D_METHOD(HRESULT, TestCooperativeLevel)(IDirect3DDevice8 *);
    D3D_METHOD(UINT, GetAvailableTextureMem)(IDirect3DDevice8 *);
    D3D_METHOD(HRESULT, ResourceManagerDiscardBytes)(IDirect3DDevice8 *, DWORD);
    D3D_METHOD(HRESULT, GetDirect3D)(IDirect3DDevice8 *, IDirect3D8 **);
    D3D_METHOD(HRESULT, GetDeviceCaps)(IDirect3DDevice8 *, D3DCAPS8 *);
    D3D_METHOD(HRESULT, GetDisplayMode)(IDirect3DDevice8 *, D3DDISPLAYMODE *);
    D3D_METHOD(HRESULT, GetCreationParameters)(IDirect3DDevice8 *, D3DDEVICE_CREATION_PARAMETERS *);
    D3D_METHOD(HRESULT, SetCursorProperties)(IDirect3DDevice8 *, UINT, UINT, IDirect3DSurface8 *);
    D3D_METHOD(void, SetCursorPosition)(IDirect3DDevice8 *, UINT, UINT, DWORD);
    D3D_METHOD(BOOL, ShowCursor)(IDirect3DDevice8 *, BOOL);
    D3D_METHOD(HRESULT, CreateAdditionalSwapChain)(IDirect3DDevice8 *, D3DPRESENT_PARAMETERS *, IDirect3DSwapChain8 **);
    D3D_METHOD(HRESULT, Reset)(IDirect3DDevice8 *, D3DPRESENT_PARAMETERS *);
    D3D_METHOD(HRESULT, Present)(IDirect3DDevice8 *, const RECT *, const RECT *, HWND, const RGNDATA *);
    D3D_METHOD(HRESULT, GetBackBuffer)(IDirect3DDevice8 *, UINT, D3DBACKBUFFER_TYPE, IDirect3DSurface8 **);
    D3D_METHOD(HRESULT, GetRasterStatus)(IDirect3DDevice8 *, D3DRASTER_STATUS *);
    D3D_METHOD(void, SetGammaRamp)(IDirect3DDevice8 *, DWORD, const D3DGAMMARAMP *);
    D3D_METHOD(void, GetGammaRamp)(IDirect3DDevice8 *, D3DGAMMARAMP *);
    D3D_METHOD(HRESULT, CreateTexture)(IDirect3DDevice8 *, UINT, UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, IDirect3DTexture8 **);
    D3D_METHOD(HRESULT, CreateVolumeTexture)(IDirect3DDevice8 *, UINT, UINT, UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, IDirect3DVolumeTexture8 **);
    D3D_METHOD(HRESULT, CreateCubeTexture)(IDirect3DDevice8 *, UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, IDirect3DCubeTexture8 **);
    D3D_METHOD(HRESULT, CreateVertexBuffer)(IDirect3DDevice8 *, UINT, DWORD, DWORD, D3DPOOL, IDirect3DVertexBuffer8 **);
    D3D_METHOD(HRESULT, CreateIndexBuffer)(IDirect3DDevice8 *, UINT, DWORD, D3DFORMAT, D3DPOOL, IDirect3DIndexBuffer8 **);
    D3D_METHOD(HRESULT, CreateRenderTarget)(IDirect3DDevice8 *, UINT, UINT, D3DFORMAT, D3DMULTISAMPLE_TYPE, BOOL, IDirect3DSurface8 **);
    D3D_METHOD(HRESULT, CreateDepthStencilSurface)(IDirect3DDevice8 *, UINT, UINT, D3DFORMAT, D3DMULTISAMPLE_TYPE, IDirect3DSurface8 **);
    D3D_METHOD(HRESULT, CreateImageSurface)(IDirect3DDevice8 *, UINT, UINT, D3DFORMAT, IDirect3DSurface8 **);
    D3D_METHOD(HRESULT, CopyRects)(IDirect3DDevice8 *, IDirect3DSurface8 *, const RECT *, UINT, IDirect3DSurface8 *, const POINT *);
    D3D_METHOD(HRESULT, UpdateTexture)(IDirect3DDevice8 *, IDirect3DTexture8 *, IDirect3DTexture8 *);
    D3D_METHOD(HRESULT, GetFrontBuffer)(IDirect3DDevice8 *, IDirect3DSurface8 *);
    D3D_METHOD(HRESULT, SetRenderTarget)(IDirect3DDevice8 *, IDirect3DSurface8 *, IDirect3DSurface8 *);
    D3D_METHOD(HRESULT, GetRenderTarget)(IDirect3DDevice8 *, IDirect3DSurface8 **);
    D3D_METHOD(HRESULT, GetDepthStencilSurface)(IDirect3DDevice8 *, IDirect3DSurface8 **);
    D3D_METHOD(HRESULT, BeginScene)(IDirect3DDevice8 *);
    D3D_METHOD(HRESULT, EndScene)(IDirect3DDevice8 *);
    D3D_METHOD(HRESULT, Clear)(IDirect3DDevice8 *, DWORD, const D3DRECT *, DWORD, D3DCOLOR, float, DWORD);
    D3D_METHOD(HRESULT, SetTransform)(IDirect3DDevice8 *, D3DTRANSFORMSTATETYPE, const D3DMATRIX *);
    D3D_METHOD(HRESULT, GetTransform)(IDirect3DDevice8 *, D3DTRANSFORMSTATETYPE, D3DMATRIX *);
    D3D_METHOD(HRESULT, MultiplyTransform)(IDirect3DDevice8 *, D3DTRANSFORMSTATETYPE, const D3DMATRIX *);
    D3D_METHOD(HRESULT, SetViewport)(IDirect3DDevice8 *, const D3DVIEWPORT8 *);
    D3D_METHOD(HRESULT, GetViewport)(IDirect3DDevice8 *, D3DVIEWPORT8 *);
    D3D_METHOD(HRESULT, SetMaterial)(IDirect3DDevice8 *, const D3DMATERIAL8 *);
    D3D_METHOD(HRESULT, GetMaterial)(IDirect3DDevice8 *, D3DMATERIAL8 *);
    D3D_METHOD(HRESULT, SetLight)(IDirect3DDevice8 *, DWORD, const D3DLIGHT8 *);
    D3D_METHOD(HRESULT, GetLight)(IDirect3DDevice8 *, DWORD, D3DLIGHT8 *);
    D3D_METHOD(HRESULT, LightEnable)(IDirect3DDevice8 *, DWORD, BOOL);
    D3D_METHOD(HRESULT, GetLightEnable)(IDirect3DDevice8 *, DWORD, BOOL *);
    D3D_METHOD(HRESULT, SetClipPlane)(IDirect3DDevice8 *, DWORD, const float *);
    D3D_METHOD(HRESULT, GetClipPlane)(IDirect3DDevice8 *, DWORD, float *);
    D3D_METHOD(HRESULT, SetRenderState)(IDirect3DDevice8 *, D3DRENDERSTATETYPE, DWORD);
    D3D_METHOD(HRESULT, GetRenderState)(IDirect3DDevice8 *, D3DRENDERSTATETYPE, DWORD *);
    D3D_METHOD(HRESULT, BeginStateBlock)(IDirect3DDevice8 *);
    D3D_METHOD(HRESULT, EndStateBlock)(IDirect3DDevice8 *, DWORD *);
    D3D_METHOD(HRESULT, ApplyStateBlock)(IDirect3DDevice8 *, DWORD);
    D3D_METHOD(HRESULT, CaptureStateBlock)(IDirect3DDevice8 *, DWORD);
    D3D_METHOD(HRESULT, DeleteStateBlock)(IDirect3DDevice8 *, DWORD);
    D3D_METHOD(HRESULT, CreateStateBlock)(IDirect3DDevice8 *, D3DSTATEBLOCKTYPE, DWORD *);
    D3D_METHOD(HRESULT, SetClipStatus)(IDirect3DDevice8 *, const D3DCLIPSTATUS8 *);
    D3D_METHOD(HRESULT, GetClipStatus)(IDirect3DDevice8 *, D3DCLIPSTATUS8 *);
    D3D_METHOD(HRESULT, GetTexture)(IDirect3DDevice8 *, DWORD, IDirect3DTexture8 **);
    D3D_METHOD(HRESULT, SetTexture)(IDirect3DDevice8 *, DWORD, IDirect3DTexture8 *);
    D3D_METHOD(HRESULT, GetTextureStageState)(IDirect3DDevice8 *, DWORD, D3DTEXTURESTAGESTATETYPE, DWORD *);
    D3D_METHOD(HRESULT, SetTextureStageState)(IDirect3DDevice8 *, DWORD, D3DTEXTURESTAGESTATETYPE, DWORD);
    D3D_METHOD(HRESULT, ValidateDevice)(IDirect3DDevice8 *, DWORD *);
    D3D_METHOD(HRESULT, GetInfo)(IDirect3DDevice8 *, DWORD, void *, DWORD);
    D3D_METHOD(HRESULT, SetPaletteEntries)(IDirect3DDevice8 *, UINT, const PALETTEENTRY *);
    D3D_METHOD(HRESULT, GetPaletteEntries)(IDirect3DDevice8 *, UINT, PALETTEENTRY *);
    D3D_METHOD(HRESULT, SetCurrentTexturePalette)(IDirect3DDevice8 *, UINT);
    D3D_METHOD(HRESULT, GetCurrentTexturePalette)(IDirect3DDevice8 *, UINT *);
    D3D_METHOD(HRESULT, DrawPrimitive)(IDirect3DDevice8 *, D3DPRIMITIVETYPE, UINT, UINT);
    D3D_METHOD(HRESULT, DrawIndexedPrimitive)(IDirect3DDevice8 *, D3DPRIMITIVETYPE, UINT, UINT, UINT, UINT);
    D3D_METHOD(HRESULT, DrawPrimitiveUP)(IDirect3DDevice8 *, D3DPRIMITIVETYPE, UINT, const void *, UINT);
    D3D_METHOD(HRESULT, DrawIndexedPrimitiveUP)(IDirect3DDevice8 *, D3DPRIMITIVETYPE, UINT, UINT, UINT, const void *, D3DFORMAT, const void *, UINT);
    D3D_METHOD(HRESULT, ProcessVertices)(IDirect3DDevice8 *, UINT, UINT, UINT, IDirect3DVertexBuffer8 *, DWORD);
    D3D_METHOD(HRESULT, CreateVertexShader)(IDirect3DDevice8 *, const DWORD *, const DWORD *, DWORD *, DWORD);
    D3D_METHOD(HRESULT, SetVertexShader)(IDirect3DDevice8 *, DWORD);
    D3D_METHOD(HRESULT, GetVertexShader)(IDirect3DDevice8 *, DWORD *);
    D3D_METHOD(HRESULT, DeleteVertexShader)(IDirect3DDevice8 *, DWORD);
    D3D_METHOD(HRESULT, SetVertexShaderConstant)(IDirect3DDevice8 *, DWORD, const void *, DWORD);
    D3D_METHOD(HRESULT, GetVertexShaderConstant)(IDirect3DDevice8 *, DWORD, void *, DWORD);
    D3D_METHOD(HRESULT, GetVertexShaderDeclaration)(IDirect3DDevice8 *, DWORD, void *, DWORD *);
    D3D_METHOD(HRESULT, GetVertexShaderFunction)(IDirect3DDevice8 *, DWORD, void *, DWORD *);
    D3D_METHOD(HRESULT, SetStreamSource)(IDirect3DDevice8 *, UINT, IDirect3DVertexBuffer8 *, UINT);
    D3D_METHOD(HRESULT, GetStreamSource)(IDirect3DDevice8 *, UINT, IDirect3DVertexBuffer8 **, UINT *);
    D3D_METHOD(HRESULT, SetIndices)(IDirect3DDevice8 *, IDirect3DIndexBuffer8 *, UINT);
    D3D_METHOD(HRESULT, GetIndices)(IDirect3DDevice8 *, IDirect3DIndexBuffer8 **, UINT *);
    D3D_METHOD(HRESULT, CreatePixelShader)(IDirect3DDevice8 *, const DWORD *, DWORD *);
    D3D_METHOD(HRESULT, SetPixelShader)(IDirect3DDevice8 *, DWORD);
    D3D_METHOD(HRESULT, GetPixelShader)(IDirect3DDevice8 *, DWORD *);
    D3D_METHOD(HRESULT, DeletePixelShader)(IDirect3DDevice8 *, DWORD);
    D3D_METHOD(HRESULT, SetPixelShaderConstant)(IDirect3DDevice8 *, DWORD, const void *, DWORD);
    D3D_METHOD(HRESULT, GetPixelShaderConstant)(IDirect3DDevice8 *, DWORD, void *, DWORD);
    D3D_METHOD(HRESULT, GetPixelShaderFunction)(IDirect3DDevice8 *, DWORD, void *, DWORD *);
    D3D_METHOD(HRESULT, DrawRectPatch)(IDirect3DDevice8 *, UINT, const float *, const D3DRECTPATCH_INFO *);
    D3D_METHOD(HRESULT, DrawTriPatch)(IDirect3DDevice8 *, UINT, const float *, const D3DTRIPATCH_INFO *);
    D3D_METHOD(HRESULT, DeletePatch)(IDirect3DDevice8 *, UINT);
};
struct IDirect3DDevice8 { struct IDirect3DDevice8Vtbl *lpVtbl; };

struct IDirect3DSurface8Vtbl
{
    D3D_METHOD(HRESULT, QueryInterface)(IDirect3DSurface8 *, const void *, void **);
    D3D_METHOD(ULONG, AddRef)(IDirect3DSurface8 *);
    D3D_METHOD(ULONG, Release)(IDirect3DSurface8 *);
    D3D_METHOD(HRESULT, GetDevice)(IDirect3DSurface8 *, IDirect3DDevice8 **);
    D3D_METHOD(HRESULT, SetPrivateData)(IDirect3DSurface8 *, const void *, const void *, DWORD, DWORD);
    D3D_METHOD(HRESULT, GetPrivateData)(IDirect3DSurface8 *, const void *, void *, DWORD *);
    D3D_METHOD(HRESULT, FreePrivateData)(IDirect3DSurface8 *, const void *);
    D3D_METHOD(HRESULT, GetContainer)(IDirect3DSurface8 *, const void *, void **);
    D3D_METHOD(HRESULT, GetDesc)(IDirect3DSurface8 *, D3DSURFACE_DESC *);
    D3D_METHOD(HRESULT, LockRect)(IDirect3DSurface8 *, D3DLOCKED_RECT *, const RECT *, DWORD);
    D3D_METHOD(HRESULT, UnlockRect)(IDirect3DSurface8 *);
};
struct IDirect3DSurface8 { struct IDirect3DSurface8Vtbl *lpVtbl; };

struct IDirect3DTexture8Vtbl
{
    D3D_METHOD(HRESULT, QueryInterface)(IDirect3DTexture8 *, const void *, void **);
    D3D_METHOD(ULONG, AddRef)(IDirect3DTexture8 *);
    D3D_METHOD(ULONG, Release)(IDirect3DTexture8 *);
    D3D_METHOD(HRESULT, GetDevice)(IDirect3DTexture8 *, IDirect3DDevice8 **);
    D3D_METHOD(HRESULT, SetPrivateData)(IDirect3DTexture8 *, const void *, const void *, DWORD, DWORD);
    D3D_METHOD(HRESULT, GetPrivateData)(IDirect3DTexture8 *, const void *, void *, DWORD *);
    D3D_METHOD(HRESULT, FreePrivateData)(IDirect3DTexture8 *, const void *);
    D3D_METHOD(DWORD, SetPriority)(IDirect3DTexture8 *, DWORD);
    D3D_METHOD(DWORD, GetPriority)(IDirect3DTexture8 *);
    D3D_METHOD(void, PreLoad)(IDirect3DTexture8 *);
    D3D_METHOD(D3DRESOURCETYPE, GetType)(IDirect3DTexture8 *);
    D3D_METHOD(DWORD, SetLOD)(IDirect3DTexture8 *, DWORD);
    D3D_METHOD(DWORD, GetLOD)(IDirect3DTexture8 *);
    D3D_METHOD(DWORD, GetLevelCount)(IDirect3DTexture8 *);
    D3D_METHOD(HRESULT, GetLevelDesc)(IDirect3DTexture8 *, UINT, D3DSURFACE_DESC *);
    D3D_METHOD(HRESULT, GetSurfaceLevel)(IDirect3DTexture8 *, UINT, IDirect3DSurface8 **);
    D3D_METHOD(HRESULT, LockRect)(IDirect3DTexture8 *, UINT, D3DLOCKED_RECT *, const RECT *, DWORD);
    D3D_METHOD(HRESULT, UnlockRect)(IDirect3DTexture8 *, UINT);
    D3D_METHOD(HRESULT, AddDirtyRect)(IDirect3DTexture8 *, const RECT *);
};
struct IDirect3DTexture8 { struct IDirect3DTexture8Vtbl *lpVtbl; };

struct IDirect3DVertexBuffer8Vtbl
{
    D3D_METHOD(HRESULT, QueryInterface)(IDirect3DVertexBuffer8 *, const void *, void **);
    D3D_METHOD(ULONG, AddRef)(IDirect3DVertexBuffer8 *);
    D3D_METHOD(ULONG, Release)(IDirect3DVertexBuffer8 *);
    D3D_METHOD(HRESULT, GetDevice)(IDirect3DVertexBuffer8 *, IDirect3DDevice8 **);
    D3D_METHOD(HRESULT, SetPrivateData)(IDirect3DVertexBuffer8 *, const void *, const void *, DWORD, DWORD);
    D3D_METHOD(HRESULT, GetPrivateData)(IDirect3DVertexBuffer8 *, const void *, void *, DWORD *);
    D3D_METHOD(HRESULT, FreePrivateData)(IDirect3DVertexBuffer8 *, const void *);
    D3D_METHOD(DWORD, SetPriority)(IDirect3DVertexBuffer8 *, DWORD);
    D3D_METHOD(DWORD, GetPriority)(IDirect3DVertexBuffer8 *);
    D3D_METHOD(void, PreLoad)(IDirect3DVertexBuffer8 *);
    D3D_METHOD(D3DRESOURCETYPE, GetType)(IDirect3DVertexBuffer8 *);
    D3D_METHOD(HRESULT, Lock)(IDirect3DVertexBuffer8 *, UINT, UINT, BYTE **, DWORD);
    D3D_METHOD(HRESULT, Unlock)(IDirect3DVertexBuffer8 *);
    D3D_METHOD(HRESULT, GetDesc)(IDirect3DVertexBuffer8 *, D3DVERTEXBUFFER_DESC *);
};
struct IDirect3DVertexBuffer8 { struct IDirect3DVertexBuffer8Vtbl *lpVtbl; };

struct IDirect3DIndexBuffer8Vtbl
{
    D3D_METHOD(HRESULT, QueryInterface)(IDirect3DIndexBuffer8 *, const void *, void **);
    D3D_METHOD(ULONG, AddRef)(IDirect3DIndexBuffer8 *);
    D3D_METHOD(ULONG, Release)(IDirect3DIndexBuffer8 *);
    D3D_METHOD(HRESULT, GetDevice)(IDirect3DIndexBuffer8 *, IDirect3DDevice8 **);
    D3D_METHOD(HRESULT, SetPrivateData)(IDirect3DIndexBuffer8 *, const void *, const void *, DWORD, DWORD);
    D3D_METHOD(HRESULT, GetPrivateData)(IDirect3DIndexBuffer8 *, const void *, void *, DWORD *);
    D3D_METHOD(HRESULT, FreePrivateData)(IDirect3DIndexBuffer8 *, const void *);
    D3D_METHOD(DWORD, SetPriority)(IDirect3DIndexBuffer8 *, DWORD);
    D3D_METHOD(DWORD, GetPriority)(IDirect3DIndexBuffer8 *);
    D3D_METHOD(void, PreLoad)(IDirect3DIndexBuffer8 *);
    D3D_METHOD(D3DRESOURCETYPE, GetType)(IDirect3DIndexBuffer8 *);
    D3D_METHOD(HRESULT, Lock)(IDirect3DIndexBuffer8 *, UINT, UINT, BYTE **, DWORD);
    D3D_METHOD(HRESULT, Unlock)(IDirect3DIndexBuffer8 *);
    D3D_METHOD(HRESULT, GetDesc)(IDirect3DIndexBuffer8 *, D3DINDEXBUFFER_DESC *);
};
struct IDirect3DIndexBuffer8 { struct IDirect3DIndexBuffer8Vtbl *lpVtbl; };

#undef D3D_METHOD

IDirect3D8 * WINAPI Direct3DCreate8(UINT);
HRESULT WINAPI D3DXLoadSurfaceFromMemory(IDirect3DSurface8 *, const PALETTEENTRY *, const RECT *, const void *, D3DFORMAT, UINT,
                                         const PALETTEENTRY *, const RECT *, DWORD, D3DCOLOR);
HRESULT WINAPI D3DXCreateTexture(IDirect3DDevice8 *, UINT, UINT, UINT, DWORD, D3DFORMAT, DWORD, IDirect3DTexture8 **);
HRESULT WINAPI D3DXLoadSurfaceFromSurface(IDirect3DSurface8 *, const PALETTEENTRY *, const RECT *, IDirect3DSurface8 *,
                                          const PALETTEENTRY *, const RECT *, DWORD, DWORD);
HRESULT WINAPI D3DXCreateTextureFromFileA(IDirect3DDevice8 *, LPCSTR, IDirect3DTexture8 **);
HRESULT WINAPI D3DXGetErrorStringA(HRESULT, LPSTR, UINT);

#endif
