// F_07C6FA recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05744F();
u32 F_06F9A9();
void F_06FD32();
u32 F_06FD70();
u32 F_07C33E();
void F_07C6FA(void)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    if (g_4380 == 0x4000) goto L_07C706;
    goto L_07C748;
L_07C706:
    _rv = F_06F9A9(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = 0;
    F_06FD32(s_1);
    s_1 = 1;
    _rv = F_06FD70(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4371 = (u16)(g_4371 + 1);
    F_05744F();
    s_2 = 0xAA60;
    s_1 = 9;
    _rv = F_07C33E(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (g_4371 <= 0x68) goto L_07C739;
    g_4371 = 0x6C;
L_07C739:
    g_001C = 0;
    g_001D = 0;
    g_001E = 0;
L_07C748:
    return;
}
