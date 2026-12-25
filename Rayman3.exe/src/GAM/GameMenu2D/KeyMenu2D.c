#include <string.h>
#include "GAM.h"

int fn_iAppendKey(unsigned char* _LastKey, int _LastKeyLength, unsigned char* _NewValues, int _NewValuesLength)
{
    unsigned char OldKey[256];
    int NewLength;
    int OffsetInInt;
    int Val;

    memcpy(OldKey, _LastKey, _LastKeyLength);
    NewLength = _LastKeyLength + ((_NewValuesLength + 4) / 5);
    Val = 0;
    OffsetInInt = 0;
    while (_NewValuesLength > 8)
    {
        Val |= (*_NewValues) << OffsetInInt;
        OffsetInInt += 8;
        _NewValues++;
        _NewValuesLength -= 8;
        while (OffsetInInt >= 5)
        {
            *_LastKey++ = Val & 0x1F;
            Val >>= 5;
            OffsetInInt -= 5;
        }
    }
    Val |= (*_NewValues) << OffsetInInt;
    OffsetInInt += _NewValuesLength + 4;
    while (OffsetInInt >= 5)
    {
        *_LastKey++ = Val & 0x1F;
        Val >>= 5;
        OffsetInInt -= 5;
    }
    memcpy(_LastKey, OldKey, _LastKeyLength);
    return NewLength;
}

void fn_vXorEncrypt(unsigned char* _LastKey, int length, int direction)
{
    unsigned char* p;
    int i;
    int end;
    int val;
    int last_val;
    int pval;

    if (direction < 0)
    {
        p = _LastKey + length - 1;
        i = length - 1;
        end = -1;
    }
    else
    {
        p = _LastKey;
        i = 0;
        end = length;
    }
    val = 0;
    last_val = 0;
    while (i != end)
    {
        pval = *p;
        *p ^= val ^ last_val;
        last_val = val;
        val = (pval - direction + val + 2) & 0x1F;
        i += direction;
        p += direction;
    }
}

void fn_vEncrypt(unsigned char* _LastKey, int length)
{
    unsigned char* p;
    int i;
    unsigned int val;

    fn_vXorEncrypt(_LastKey, length, -1);
    p = _LastKey;
    for (i = 0; i < length - 1; i += 2)
    {
        val = (p[1] + (p[0] << 5)) * 43981;
        p[1] = (val >> 5) & 0x1F;
        p[0] = val & 0x1F;
        p += 2;
    }
    fn_vXorEncrypt(_LastKey, length, 1);
    p = _LastKey;
    for (i = 0; i < length - 2; i += 3)
    {
        val = (p[0] + (p[1] << 5) + (p[2] << 10)) * 43981;
        p[1] = (val >> 10) & 0x1F;
        p[0] = (val >> 5) & 0x1F;
        p[2] = val & 0x1F;
        p += 3;
    }
    fn_vXorEncrypt(_LastKey, length, -1);
    p = _LastKey;
    for (i = 0; i < length - 3; i += 4)
    {
        val = (p[0] + (p[1] << 5) + (p[2] << 10) + (p[3] << 15)) * 0x1B3C5D7;
        p[1] = (val >> 15) & 0x1F;
        p[3] = (val >> 10) & 0x1F;
        p[0] = (val >> 5) & 0x1F;
        p[2] = val & 0x1F;
        p += 4;
    }
    fn_vXorEncrypt(_LastKey, length, 1);
}

int FUN_0046abc0(unsigned char* _LastKey, int _LastKeyLength, unsigned char* _NewValues, int _NewValuesLength)
{
    int iLength = fn_iAppendKey(_LastKey, _LastKeyLength, _NewValues, _NewValuesLength);

    fn_vEncrypt(_LastKey, iLength);
    return iLength;
}

void FUN_0046abf0(char* szKey, unsigned char* p_ucKey, int length)
{
    int i = 0;
    int j = 0;

    for (; i < length; i++)
    {
        if ((j & 3) == 3)
            szKey[j++] = ' ';
        szKey[j++] = "134M568Q9BC+=DFNG7H-JKPW2RSTLVXZ"[p_ucKey[i]];
    }
    szKey[j] = 0;
}

void fn_vEncodeKey(unsigned char* _Key, unsigned int _Score, unsigned int _Cages, unsigned int _Id)
{
    unsigned int Platform;
    unsigned int Encoded;
    int iLength;
    int i;
    int total;
    unsigned char Value[256];
    unsigned char Key[256];

    if (_Cages > 60)
        _Cages = 60;
    if (_Score > 3500000)
        _Score = 3500000;
    Platform = ((_Id & 0xFFFFF) * 0x1234567) & 0x1FFFFFF;
    Encoded = ((_Score * 61 + _Cages) * 5) ^ Platform;
    Value[1] = (unsigned char)Encoded;
    Value[0] = (unsigned char)(Encoded >> 8);
    Value[2] = (unsigned char)(Encoded >> 16);
    Value[3] = (unsigned char)(Encoded >> 24);
    Value[4] = 0;
    iLength = FUN_0046abc0(Key, 0, Value, 30);
    Value[0] = (unsigned char)Platform;
    Value[1] = (unsigned char)(Platform >> 8);
    Value[2] = (unsigned char)(Platform >> 16);
    Value[3] = (unsigned char)(Platform >> 24);
    iLength = FUN_0046abc0(Key, iLength, Value, 25);
    total = 0;
    for (i = 0; i < iLength; i++)
        total += Key[i];
    Key[iLength++] = total & 0x1F;
    FUN_0046abf0(_Key, Key, iLength);
}
