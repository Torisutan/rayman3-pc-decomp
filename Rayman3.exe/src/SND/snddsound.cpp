#include "SND/sndcwavresdata.hpp"

using namespace usnd;

static const long gs_a128_lVolume[128] =
{
    -10000, -4216, -3632, -3284, -3035, -2841, -2682, -2547, -2431, -2327, -2235, -2152,
    -2075, -2005, -1940, -1880, -1823, -1770, -1720, -1672, -1627, -1584, -1543, -1504,
    -1467, -1431, -1396, -1363, -1331, -1300, -1271, -1242, -1214, -1187, -1160, -1135,
    -1110, -1086, -1063, -1040, -1017, -996, -974, -954, -934, -914, -894, -875,
    -857, -839, -821, -804, -786, -770, -753, -737, -721, -706, -690, -675,
    -660, -646, -632, -618, -604, -590, -577, -563, -550, -537, -525, -512,
    -500, -488, -476, -464, -452, -441, -429, -418, -407, -396, -385, -375,
    -364, -354, -343, -333, -323, -313, -303, -294, -284, -274, -265, -256,
    -247, -237, -228, -219, -211, -202, -193, -185, -176, -168, -159, -151,
    -143, -135, -127, -119, -111, -103, -95, -87, -80, -72, -65, -57,
    -50, -43, -35, -28, -21, -14, -7, 0
};
static const long gs_a129_lPan[129] =
{
    -9999, -8801, -7414, -6603, -6027, -5580, -5214, -4904, -4636, -4398, -4186, -3993,
    -3817, -3654, -3503, -3362, -3230, -3105, -2987, -2875, -2769, -2667, -2569, -2476,
    -2386, -2299, -2215, -2134, -2056, -1979, -1905, -1833, -1763, -1694, -1627, -1562,
    -1497, -1435, -1373, -1312, -1253, -1194, -1137, -1080, -1024, -968, -914, -860,
    -806, -754, -701, -649, -598, -547, -496, -445, -395, -345, -296, -246,
    -197, -147, -98, -49, 0, 49, 98, 147, 197, 246, 296, 345,
    395, 445, 496, 547, 598, 649, 701, 754, 806, 860, 914, 968,
    1024, 1080, 1137, 1194, 1253, 1312, 1373, 1435, 1497, 1562, 1627, 1694,
    1763, 1833, 1905, 1979, 2056, 2134, 2215, 2299, 2386, 2476, 2569, 2667,
    2769, 2875, 2987, 3105, 3230, 3362, 3503, 3654, 3817, 3993, 4186, 4398,
    4636, 4904, 5214, 5580, 6027, 6603, 7414, 8801, 9999
};

static IDirectSound       *gs_p_stDirectSound = NULL;
static IDirectSoundBuffer *gs_p_stPrimaryBuffer = NULL;
static DSCAPS              gs_stCaps;
unsigned int               g_uiFrequency = 44100;

long usnd::FUN_00424c80(float f_Volume)
{
    return gs_a128_lVolume[-(int)(f_Volume * -127.0f)];
}

long usnd::FUN_00424ca0(float f_Pan)
{
    return gs_a129_lPan[-(int)(f_Pan * -128.0f)];
}

bool usnd::FUN_00424cc0(HWND hWnd, WAVEFORMATEX *p_stFormat)
{
    long lResult;

    if (gs_p_stDirectSound)
    {
        gs_p_stDirectSound->Release();
        gs_p_stDirectSound = NULL;
    }
    lResult = DirectSoundCreate8(NULL, &gs_p_stDirectSound, NULL);
    if (lResult < 0)
    {
        fn_vDSoundError("DirectSoundCreate8", lResult);
        return false;
    }
    lResult = gs_p_stDirectSound->SetCooperativeLevel(hWnd, DSSCL_PRIORITY);
    if (lResult < 0)
    {
        fn_vDSoundError("SetCooperativeLevel", lResult);
        return false;
    }
    if (!gs_p_stPrimaryBuffer)
        gs_p_stPrimaryBuffer = FUN_00424d90(p_stFormat, DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D);
    g_uiFrequency = p_stFormat->nSamplesPerSec;
    gs_stCaps.dwSize = sizeof(gs_stCaps);
    gs_p_stDirectSound->GetCaps(&gs_stCaps);
    return gs_p_stPrimaryBuffer ? true : false;
}

void usnd::FUN_00424d70(void)
{
    if (gs_p_stDirectSound)
    {
        gs_p_stDirectSound->Release();
        gs_p_stDirectSound = NULL;
    }
}

IDirectSoundBuffer *usnd::FUN_00424d90(WAVEFORMATEX *p_stFormat, unsigned int uiFlags)
{
    IDirectSoundBuffer *p_stBuffer = NULL;
    tdstBufferDesc st_Desc;
    long lResult;

    memset(&st_Desc, 0, sizeof(st_Desc));
    st_Desc.dwSize = sizeof(st_Desc);
    st_Desc.dwFlags = uiFlags;
    st_Desc.dwBufferBytes = 0;
    st_Desc.dwReserved = 0;
    st_Desc.lpwfxFormat = NULL;
    lResult = gs_p_stDirectSound->CreateSoundBuffer((LPCDSBUFFERDESC)&st_Desc, &p_stBuffer, NULL);
    if (lResult < 0)
    {
        fn_vDSoundError("CreateSoundBuffer", lResult);
        return NULL;
    }
    lResult = p_stBuffer->SetFormat(p_stFormat);
    if (lResult < 0)
    {
        fn_vDSoundError("SetFormat", lResult);
        return NULL;
    }
    return p_stBuffer;
}

IDirectSoundBuffer *usnd::FUN_00424e30(WAVEFORMATEX *p_stFormat, unsigned int uiFlags, unsigned int uiSize)
{
    IDirectSoundBuffer *p_stBuffer = NULL;
    IDirectSoundBuffer *p_stBuffer8 = NULL;
    tdstBufferDesc st_Desc;
    long lResult;

    memset(&st_Desc, 0, sizeof(st_Desc));
    st_Desc.dwSize = sizeof(st_Desc);
    st_Desc.dwFlags = uiFlags;
    st_Desc.dwBufferBytes = uiSize;
    st_Desc.dwReserved = 0;
    st_Desc.lpwfxFormat = p_stFormat;
    if (uiFlags & DSBCAPS_CTRL3D)
        st_Desc.guid3DAlgorithm = DS3DALG_NO_VIRTUALIZATION;
    else
        st_Desc.guid3DAlgorithm = GUID_NULL;
    lResult = gs_p_stDirectSound->CreateSoundBuffer((LPCDSBUFFERDESC)&st_Desc, &p_stBuffer, NULL);
    if (lResult < 0)
    {
        fn_vDSoundError("CreateSoundBuffer", lResult);
        return NULL;
    }
    lResult = p_stBuffer->QueryInterface(IID_IDirectSoundBuffer8, (void **)&p_stBuffer8);
    if (lResult < 0)
        fn_vDSoundError("QueryInterface(IID_IDirectSoundBuffer8,...", lResult);
    if (p_stBuffer)
        p_stBuffer->Release();
    return p_stBuffer8;
}

bool usnd::FUN_00424f40(IDirectSoundBuffer *p_stBuffer, unsigned int uiPos, void *pv_Data, unsigned int uiSize)
{
    if (!uiSize)
        return true;

    void *pv_Part1 = NULL;
    void *pv_Part2 = NULL;
    DWORD ulSize1 = 0;
    DWORD ulSize2 = 0;
    long lResult;

    lResult = p_stBuffer->Lock(uiPos, uiSize, &pv_Part1, &ulSize1, &pv_Part2, &ulSize2, 0);
    if (lResult < 0)
    {
        fn_vDSoundError("Lock", lResult);
        return false;
    }
    if (ulSize1)
        usnd_memcpy(pv_Part1, pv_Data, ulSize1);
    if (ulSize2)
        usnd_memcpy(pv_Part2, (unsigned char *)pv_Data + ulSize1, ulSize2);
    lResult = p_stBuffer->Unlock(pv_Part1, ulSize1, pv_Part2, ulSize2);
    if (lResult < 0)
    {
        fn_vDSoundError("Unlock", lResult);
        return false;
    }
    return true;
}
