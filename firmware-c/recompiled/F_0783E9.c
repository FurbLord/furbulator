// F_0783E9 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07833F();
void F_082882();
u16 F_086983();
u32 F_089877();
u16 F_0783E9(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7;
    s32 _rv;
    s_4 = 4;
    s_3 = 0xE;
    s_2 = 6;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 1;
    s_3 = 0xF;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 4;
    s_3 = 0xF;
    s_2 = 0;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = 1;
    s_2 = 0;
    F_082882(s_3, s_2);
    s_1 = io_7880;
    if ((u16)(s_1 & 0x8000) == 0) goto L_078433;
    g_5A73 = 1;
    goto L_078438;
L_078433:
    g_5A73 = 0;
L_078438:
    s_4 = 4;
    s_3 = 0xE;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 1;
    s_3 = 0xF;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 4;
    s_3 = 0xF;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = 1;
    s_2 = 0;
    F_082882(s_3, s_2);
    if (g_5A73 == 0) goto L_07849B;
    s_7 = 0;
    s_6 = 0;
    s_5 = 0x10;
    s_4 = 0;
    s_3 = 0;
    s_2 = 0x14;
    F_07833F(s_7, s_6, s_5, s_4, s_3, s_2);
    s_3 = 0;
    s_2 = 0x14;
    R1 = F_086983(s_3, s_2);
    if (R1 == 0) goto L_078497;
    R1 = 1;
    return R1;
L_078497:
    R1 = 0;
    return R1;
L_07849B:
    R1 = 0;
    return R1;
}
