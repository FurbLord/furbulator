// F_06BD50 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05744F();
u32 F_091731();
void F_06BD50(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4;
    s32 _rv;
    s_4 = 0;
    s_3 = 0xE;
    s_2 = 0xB065;
    s_1 = 9;
    _rv = F_091731(s_4, s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = 0;
    s_3 = 0xF;
    s_2 = 0xB076;
    s_1 = 9;
    _rv = F_091731(s_4, s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (g_437E == 0) goto L_06BD8E;
    F_05744F();
    g_4371 = g_4372;
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(6)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 6))), 0);
    R2 = 0;
L_06BD8E:
    return;
}
