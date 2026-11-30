// F_078050 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_078009();
u32 F_089877();
void F_078050(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4;
    s32 _rv;
    s_4 = 4;
    s_3 = 0xE;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 4;
    s_3 = 0xF;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 1;
    s_3 = 0xF;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 4;
    s_3 = 0xC;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 0;
    s_3 = 0xE;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 0;
    s_3 = 0xF;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    F_078009();
    s_1 = 0;
L_0780AE:
    if ((s16)s_1 > (s16)0x1F) goto L_0780B7;
    s_1 = (u16)(s_1 + 1);
    goto L_0780AE;
L_0780B7:
    return;
}
