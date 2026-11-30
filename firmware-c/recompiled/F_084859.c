// F_084859 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FF71();
u32 F_091EFB();
u16 F_084859(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t1, t5, t6, t7;
    s32 _rv;
    t1 = g_4382;
    s_2 = g_4383;
    s_3 = t1;
    s_4 = 0;
    s_5 = 0x7FCF;
    _rv = F_091EFB(s_5, s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0;
    s_3 = 0x7FED;
    s_4 = (u16)(R2 + (u16)((((s32)(R1) + (s32)(3)) >> 16) & 1));
    s_5 = (u16)(R1 + 3);
    _rv = F_08FF71(s_5, s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4382 = R1;
    g_4383 = R2;
    t5 = g_4382;
    t6 = g_4383;
    t7 = arg_0;
    s_2 = 0;
    s_3 = t7;
    s_4 = t6;
    s_5 = t5;
    _rv = F_08FF71(s_5, s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    R1 = s_1;
    return R1;
}
