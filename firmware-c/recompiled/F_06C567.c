// F_06C567 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05744F();
void F_06BB11();
void F_06BD50();
u32 F_091731();
void F_06C567(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t1, t3;
    s32 _rv;
    s_4 = 0;
    s_3 = 0;
    s_2 = 0xB155;
    s_1 = 9;
    _rv = F_091731(s_4, s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t1 = arg_1;
    s_2 = arg_0;
    s_1 = t1;
    F_06BB11(s_2, s_1);
    t3 = arg_1;
    s_2 = arg_0;
    s_1 = t3;
    F_06BD50(s_2, s_1);
    F_05744F();
    g_4371 = g_4372;
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(6)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 6))), 0);
    R2 = 0;
    return;
}
