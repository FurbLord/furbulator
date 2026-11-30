// F_080C80 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_080BC1();
void F_080C2D();
void F_082882();
u32 F_089877();
void F_080C80(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4;
    s32 _rv;
    g_5A78 = 0;
    g_5A76 = 0;
    g_5A77 = 0;
    g_5A74 = 0;
    g_5A75 = 0;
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
    if ((u16)(s_1 & 0x8000) == 0) goto L_080CE3;
    g_5A73 = 1;
    goto L_080CE8;
L_080CE3:
    g_5A73 = 0;
L_080CE8:
    if (g_5A73 != 0) goto L_080CF0;
    goto L_080E17;
L_080CF0:
    s_4 = 4;
    s_3 = 0xF;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 1;
    s_3 = 0xF;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 0;
    s_3 = 0xE;
    s_2 = 2;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 0;
    s_3 = 0xF;
    s_2 = 2;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 4;
    s_3 = 0xC;
    s_2 = 2;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    F_080C2D();
    s_3 = 1;
    s_2 = 0;
    F_082882(s_3, s_2);
    s_4 = 4;
    s_3 = 0xC;
    s_2 = 0;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    R1 = F_080BC1();
    g_5A75 = R1;
    g_5A75 = 1;
    if (g_5A73 != 0) goto L_080D66;
    goto L_080DDD;
L_080D66:
    if (g_5A75 != 0) goto L_080D6E;
    goto L_080DDD;
L_080D6E:
    s_4 = 4;
    s_3 = 0xC;
    s_2 = 2;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 0;
    s_3 = 0xE;
    s_2 = 6;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 0;
    s_3 = 0xF;
    s_2 = 2;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    R1 = F_080BC1();
    g_5A76 = R1;
    s_4 = 0;
    s_3 = 0xE;
    s_2 = 2;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 0;
    s_3 = 0xF;
    s_2 = 6;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    R1 = F_080BC1();
    g_5A77 = R1;
    if (g_5A76 <= 0xFFF) goto L_080DD2;
    if (g_5A77 > 0xFFF) goto L_080DDC;
L_080DD2:
    g_5A76 = 0;
    g_5A77 = 0;
L_080DDC:
    goto L_080DE7;
L_080DDD:
    g_5A76 = 0;
    g_5A77 = 0;
L_080DE7:
    io_7960 = (u16)(io_7960 & 0xBFFF);
    io_7960 = (u16)(io_7960 | 0xC0C0);
    io_7961 = 4;
    io_7963 = 0xC080;
    io_7960 = (u16)(io_7960 | 4);
    R2 = 0x7960;
L_080E17:
    s_4 = 4;
    s_3 = 0xF;
    s_2 = 7;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 1;
    s_3 = 0xF;
    s_2 = 6;
    _rv = F_089877(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return;
}
