// F_080105 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07976E();
void F_08003F();
void F_080064();
void F_080089();
void F_0803F2();
void F_080105(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t2, t3, t7, t8;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    t2 = (u16)(s_4 - g_50A7);
    t3 = (u16)((u16)(s_3 + (u16)~g_50A8) + (u16)(((((s32)(s_4) + (s32)((u16)~(u16)(g_50A7))) + (s32)(1)) >> 16) & 1));
    s_1 = (u16)((u16)(s_3 + (u16)~g_50A8) + (u16)(((((s32)(s_4) + (s32)((u16)~(u16)(g_50A7))) + (s32)(1)) >> 16) & 1));
    s_2 = t2;
    R2 = 0x50A7;
    if (t3 < 0) goto L_080139;
    if (s_1 != 0) goto L_08011E;
    if (s_2 <= 0xA) goto L_080139;
L_08011E:
    s_5 = 0xFFFF;
    F_080089(s_5);
    s_5 = 0xFFFF;
    F_080064(s_5);
    s_5 = 0xFFFF;
    F_08003F(s_5);
    t7 = s_4;
    t8 = s_3;
    g_50A7 = s_4;
    g_50A8 = t8;
    R2 = t7;
L_080139:
    F_0803F2();
    return;
}
