// F_07C749 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05744F();
u32 F_07C33E();
void F_07C749(void)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    if (g_4380 != 0x4000) goto L_07C785;
    g_4371 = (u16)(g_4371 + 1);
    F_05744F();
    s_2 = 0xAA60;
    s_1 = 9;
    _rv = F_07C33E(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (g_4371 <= 0xCB) goto L_07C776;
    g_4371 = 0xCF;
L_07C776:
    g_001C = 0;
    g_001D = 0;
    g_001E = 0;
L_07C785:
    return;
}
